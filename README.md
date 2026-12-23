# ATLAS MeshCore firmware rebuild kit

This kit contains the full MeshCore source tree used for the ATLAS port, the ATLAS target files and local source fixes, build instructions, resolved dependency versions, and the two merged ESP32-S3 firmware images.

## Convert an ATLAS Node

Follow the [ATLAS MeshCore conversion guide](docs/ATLAS-MESHCORE-CONVERSION-GUIDE.md) to rewire the GPS cable and install the Companion or Repeater firmware.

## Firmware images

| Image | Role | Enabled connection methods |
| --- | --- | --- |
| `firmware/ATLAS-MeshCore-1.19.0-companion-storage-merged.bin` | Companion radio | USB serial, BLE, Wi-Fi TCP |
| `firmware/ATLAS-MeshCore-1.19.0-repeater-tx-led-merged.bin` | Repeater | USB serial configuration/CLI; no companion BLE service |

Both images use MeshCore 1.19.0 (commit `a2921870ce519bc05db29e1a8aa6d717ba19624c`) with [SX1262 AGC fix #3824](upstream-3824.patch). LoRa TX defaults to **17 dBm** with a **22 dBm** ceiling. Check the current setting with `get tx`. Use `set tx <dBm>` to change it without reflashing. Choose a level appropriate for your radio module, power supply, antenna and local limits.

A fresh Companion enables GPS for local fixes and leaves location sharing in adverts off. A fresh Repeater starts with GPS off. Saved preferences take precedence when updating a node.

## Companion storage and Bluetooth update

This Companion build uses a larger 1.875 MiB SPIFFS partition. It has one application slot and updates over USB. **Moving from the earlier 128 KiB layout requires a one-time flash erase.** Before erasing, [export your configuration in the MeshCore app](docs/ATLAS-MESHCORE-CONVERSION-GUIDE.md#back-up-in-the-app-before-upgrading). After flashing, import the items you want back. Keep your export private.

BLE requests the highest SDK TX setting and an 8-second supervision timeout. Wi-Fi starts disabled on a fresh setup. To check storage use and recent save failures, run `get storage` in the Companion CLI. Use `get atlas.rf` to see the advertising and default BLE power levels and the negotiated timeout when available. The Repeater download is the existing TX LED build.

## ATLAS TX indicator and saved power

The plain red GPIO48 LED is off during normal idle operation and lights during LoRa transmission. The firmware drives the pin as a standard digital output. The blue battery indicator is controlled by the charger.

TX power changes made in the Companion app or using `set tx` on either role are saved in ESP32 nonvolatile storage. The firmware uses previously saved settings when available and starts at 17 dBm on an erased device. The firmware ceiling is 22 dBm. An in-app factory reset or a full flash erase clears the saved TX setting.

## Rebuild and verify

See the [build guide](docs/BUILD.md) for PlatformIO commands, validation steps and optional BLE/Wi-Fi tuning. Hardware details and source changes are in the [ATLAS port notes](docs/ATLAS-PORT.md).

The two provided files are merged images. Follow the [conversion guide](docs/ATLAS-MESHCORE-CONVERSION-GUIDE.md) for installing them. From the repo root, run `shasum -a 256 -c SHA256SUMS.txt` to verify the downloads.

The updated Companion was built successfully. First boot on the new layout, app restore, low-space recovery, and BLE behavior still need ATLAS hardware checks. The Companion CLI command `get atlas.rf` reports BLE power settings and the Wi-Fi power cap. The Companion requests maximum BLE power. Its Wi-Fi power uses the framework default.

## Licensing

ATLAS-specific firmware configuration, board files, and original code changes are licensed under the MIT License; see [LICENSE-MIT](LICENSE-MIT). Project-authored documentation and photographs in the root README and `docs/` are licensed under CC BY 4.0; see [docs/LICENSE-CC-BY-4.0.md](docs/LICENSE-CC-BY-4.0.md). Upstream MeshCore source and other third-party components retain their own licenses and notices, including `source/license.txt`. The firmware binaries combine these components and are subject to all applicable license terms.

## AI Assistance

An AI coding assistant helped analyze the upstream source, as well as develop ATLAS-specific firmware changes. AI-generated suggestions can be incomplete or incorrect. The firmware was built and key GPS functions were tested on ATLAS units, but users should verify the wiring, firmware behavior, and local radio requirements for their own setup before use.
