# Resolved build versions

Versions below were reported by PlatformIO for the supplied builds. The upstream PlatformIO configuration loads the ATLAS target from `source/variants/atlas_node`; several upstream dependencies use compatible version ranges, so first-time rebuilds may resolve newer compatible versions.

## Toolchain

| Package | Resolved version |
| --- | --- |
| Python | 3.14 |
| PlatformIO Core | 6.2.0 |
| Espressif 32 platform | 6.11.0 |
| Arduino-ESP32 framework | 3.20017.241212+sha.dcc1105b |
| esptool | 4.5.1 (`tool-esptoolpy` 1.40501.0) |
| Xtensa ESP32-S3 toolchain | 8.4.0+2021r2-patch5 |
| RISC-V toolchain package | 8.4.0+2021r2-patch5 |

## Libraries

| Library | Resolved version |
| --- | --- |
| Preferences (Arduino-ESP32) | 2.0.0 |
| RadioLib | 7.8.1 |
| Crypto | 0.4.0 |
| RTClib | 2.1.4 |
| Melopero RV3028 | 1.2.0 |
| CayenneLPP | 1.6.1 |
| MicroNMEA | 2.0.6 |
| base64 (companion) | 1.4.0 |
| ESPAsyncWebServer (repeater) | 3.10.3 |
| AsyncTCP (repeater) | 3.6.1 |
| AsyncElegantOTA (repeater, local package) | 2.2.8 |
| CRC32 (repeater) | 2.0.1 |

The ESP32 board platform supplies the framework and compiler packages. `pio pkg list -e ATLAS_companion_radio_ble` and `pio pkg list -e ATLAS_repeater` show the resolved package set after installation.
