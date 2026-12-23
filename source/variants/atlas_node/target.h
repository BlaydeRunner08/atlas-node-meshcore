#pragma once

#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <helpers/ESP32Board.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/sensors/EnvironmentSensorManager.h>

extern ESP32Board board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
extern EnvironmentSensorManager sensors;

int8_t atlasLoadTxPower(int8_t fallback);
bool atlasSaveTxPower(int8_t power);
bool atlasClearTxPower();

bool radio_init();
mesh::LocalIdentity radio_new_identity();

