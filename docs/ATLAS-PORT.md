# ATLAS port details

## Source provenance and local changes

- MeshCore 1.19.0 is pinned to `a2921870ce519bc05db29e1a8aa6d717ba19624c`. The source snapshot includes [upstream AGC fix #3824](../upstream-3824.patch) and the ATLAS changes.
- The shared SX1262 initializer applies the AGC lockup fix on setup, and the shared wrapper reapplies it after an AGC reset. Both ATLAS roles use these paths.
- `variants/atlas_node` selects the ESP32-S3, radio wiring and L76K serial connection. The 1.19 NMEA driver now configures ESP32 UART pins in RX, TX order on startup and reopen.
- Both ATLAS roles use 1.19's shared GPS CLI, including `gps diag`. The older separate Companion diagnostic handler is superseded.
- The initial Companion preference enables local GPS acquisition. Existing GPS and advert preferences still load. The ATLAS CLI rejects TX requests outside the configured range.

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

The build config sets DIO2 RF-switch mode off, DIO3 TCXO voltage to `0.0`, frequency to `910.525 MHz`, bandwidth to `62.5 kHz`, spreading factor `7`, coding rate `5`, default transmit power `17 dBm`, and a firmware ceiling of `22 dBm`.

### TX indicator and power preference

GPIO48 drives the active-high plain red LED. Both roles use the shared ESP32 board transmit hooks to drive it high at the start of LoRa transmission and low at completion or failure. The same pin also reaches the RGB LED data input, which is held at a steady digital level between transitions.

ATLAS keeps the last explicitly selected TX level in the ESP32 NVS namespace `atlas` under `tx_dbm`. The Companion protocol and shared CLI paths write it before acknowledging the change. Both roles load it after reading existing preferences and before applying radio power. If the key is absent, the firmware falls back to existing preferences or the 17 dBm fresh default.

### GPS (Quectel L76K)

| Direction | ESP32-S3 connection |
| --- | --- |
| GPS TX → ESP RX | GPIO44, board pad labelled RX |
| GPS RX ← ESP TX | GPIO43, board pad labelled TX |
| GPS baud | 9600 |

In firmware, `PIN_GPS_TX=43` and `PIN_GPS_RX=44`. Arduino-ESP32's `setPins()` signature takes RX first, TX second, so the implementation calls `Serial1.setPins(PIN_GPS_RX, PIN_GPS_TX)`.

The build uses `ENV_SKIP_GPS_DETECT=1` so a brief startup sniff cannot hide GPS controls from the app. It does not force a valid GPS fix. Use the upstream `gps diag` counters to check serial input and parser activity, and `gps fix` for the last fix.

## Build environments

### Companion: `ATLAS_companion_radio_ble`

- [Companion partition table](../source/variants/atlas_node/companion_partitions.csv) uses one 2 MiB application slot, 1.875 MiB SPIFFS, and retains the NVS and core dump offsets. The second app slot is removed. Use USB for upgrades.
- A blank SPIFFS region is initialized on first boot. A nonblank region that fails to mount is left intact. The USB console reports the failure and startup stops.
- Preferences and contacts are staged and written with short-write checks. The previous file acts as a backup until the staged file is promoted. Deferred contact saves retry after 30 seconds on failure.
- `get storage` reports low space at 70% and critical space at 75% of the filesystem capacity reported by SPIFFS. It shows recent preference save failures and pending contact writes. Companion protocol replies report I/O failures on commands that save preferences.
- BLE requests `ESP_PWR_LVL_P21` for advertising and default connection power. The controller reports enum values. The link requests 30–45 ms connection intervals, zero peripheral latency, and an 8-second supervision timeout. The phone can negotiate a different result.
- Wi-Fi defaults to disabled on a clean install. Saved settings take precedence on updates.

- BLE with PIN `123456`
- USB serial companion protocol
- Wi-Fi TCP companion interface; credentials are configured on the device
- GPS enabled at compile time, with boot detection bypassed
- `gps diag` supported by the companion CLI
- GPS enabled for local fixes on fresh setup. Advert location sharing is opt-in.

### Repeater: `ATLAS_repeater`

- Simple MeshCore repeater role; it is not a BLE companion
- USB serial CLI/configuration
- GPS enabled at compile time, with boot detection bypassed. Fresh setup leaves GPS off.
- `gps on` and `gps diag` available through the shared CLI
- Advertised name `ATLAS_Repeater`
- Default admin password `password`; change during configuration
- Initial advertised coordinates `0.0, 0.0`; configure the intended location

Both environments target ESP32-S3 with a 4 MB flash layout and use the same SX1262 and GPS wiring.
