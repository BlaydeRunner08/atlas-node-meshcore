# ATLAS port details

## Source provenance and local changes

- Base MeshCore revision: `75b04ef06def54b348400cb1b138afb6749ffd4f`.
- The complete upstream source tree is included under `source/`, with the ATLAS variant and local source changes applied.
- The upstream MeshCore license is included as `source/license.txt`.

Local changes included in this kit:

1. `source/variants/atlas_node/target.h` and `target.cpp` define the ATLAS ESP32-S3 and SX1262 target.
2. `source/variants/atlas_node/platformio.ini` defines the ATLAS base, companion, and repeater environments, including the GPIO map, radio configuration, GPS options, and all companion transports.
3. `source/src/helpers/sensors/EnvironmentSensorManager.cpp` passes GPS pins to Arduino-ESP32 `Serial1.setPins()` in RX-then-TX order. This correction is used by both ATLAS roles.
4. `source/examples/companion_radio/MyMesh.cpp` adds `gps diag` to the companion's own CLI handler. The shared CLI's existing `gps diag` is used by the repeater.

## GPIO map

### LoRa radio (SX1262)

| Signal | ESP32-S3 GPIO |
| --- | ---: |
| NSS / CS | 10 |
| DIO1 | 9 |
| RESET | 7 |
| BUSY | 8 |
| SCK | 12 |
| MISO | 13 |
| MOSI | 11 |
| RXEN | 6 |
| TXEN | 5 |

The build config sets DIO2 RF-switch mode off, DIO3 TCXO voltage to `0.0`, frequency to `910.525 MHz`, bandwidth to `62.5 kHz`, spreading factor `7`, coding rate `5`, and maximum transmit power `17 dBm`.

### GPS (Quectel L76K)

| Direction | ESP32-S3 connection |
| --- | --- |
| GPS TX → ESP RX | GPIO44, board pad labelled RX |
| GPS RX ← ESP TX | GPIO43, board pad labelled TX |
| GPS baud | 9600 |

In firmware, `PIN_GPS_TX=43` and `PIN_GPS_RX=44`. Arduino-ESP32's `setPins()` signature takes RX first, TX second, so the implementation calls `Serial1.setPins(PIN_GPS_RX, PIN_GPS_TX)`.

The build uses `ENV_SKIP_GPS_DETECT=1` so a brief startup sniff cannot hide GPS controls from the app. It does not force a valid GPS fix. The companion's diagnostic output reports UART bytes (`ub`), valid/invalid NMEA sentences (`ok`/`bad`), satellites (`sat`), and fix state (`fix`).

## Build environments

### Companion: `ATLAS_companion_radio_ble`

- BLE with PIN `123456`
- USB serial companion protocol
- Wi-Fi TCP companion interface; credentials are configured on the device
- GPS enabled at compile time, with boot detection bypassed
- `gps diag` supported by the companion CLI
- GPS preference may be off until enabled in the app

### Repeater: `ATLAS_repeater`

- Simple MeshCore repeater role; it is not a BLE companion
- USB serial CLI/configuration
- GPS enabled at compile time, with boot detection bypassed
- `gps on` and `gps diag` available through the shared CLI
- Advertised name `ATLAS_Repeater`
- Default admin password `password`; change during configuration
- Initial advertised coordinates `0.0, 0.0`; configure the intended location

Both environments target ESP32-S3 with a 4 MB flash layout and use the same SX1262 and GPS wiring.
