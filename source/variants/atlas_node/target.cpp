#include <Arduino.h>
#include <Preferences.h>
#include "target.h"

ESP32Board board;

static SPIClass spi;
RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, spi);
WRAPPER_CLASS radio_driver(radio, board);

ESP32RTCClock fallback_clock;
AutoDiscoverRTCClock rtc_clock(fallback_clock);

#if ENV_INCLUDE_GPS
  #include <helpers/sensors/MicroNMEALocationProvider.h>
  NmeaGpsDriver gps_driver(Serial1);
  MicroNMEALocationProvider nmea(gps_driver, &rtc_clock);
  EnvironmentSensorManager sensors(nmea);
#else
  EnvironmentSensorManager sensors;
#endif

namespace {
constexpr char TX_PREFS_NAMESPACE[] = "atlas";
constexpr char TX_POWER_KEY[] = "tx_dbm";
}

int8_t atlasLoadTxPower(int8_t fallback) {
  Preferences prefs;
  if (!prefs.begin(TX_PREFS_NAMESPACE, true)) return fallback;
  const int8_t power = prefs.getChar(TX_POWER_KEY, fallback);
  return power >= -9 && power <= MAX_LORA_TX_POWER ? power : fallback;
}

bool atlasSaveTxPower(int8_t power) {
  Preferences prefs;
  if (!prefs.begin(TX_PREFS_NAMESPACE)) return false;
  if (prefs.getChar(TX_POWER_KEY, INT8_MIN) == power) return true;
  return prefs.putChar(TX_POWER_KEY, power) == sizeof(power);
}

bool atlasClearTxPower() {
  Preferences prefs;
  if (!prefs.begin(TX_PREFS_NAMESPACE)) return false;
  return !prefs.isKey(TX_POWER_KEY) || prefs.remove(TX_POWER_KEY);
}

bool radio_init() {
  fallback_clock.begin();
  rtc_clock.begin(Wire);
  return radio.std_init(&spi);
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);
}

