# ATLAS MeshCore firmware rebuild kit

This kit contains the full MeshCore source tree used for the ATLAS port, the ATLAS target files and local source fixes, build instructions, resolved dependency versions, and the two merged ESP32-S3 firmware images.

## Convert an ATLAS Node

Follow the [ATLAS MeshCore conversion guide](docs/ATLAS-MESHCORE-CONVERSION-GUIDE.md) to rewire the GPS cable and install the Companion or Repeater firmware.

## Firmware images

| Image | Role | Enabled connection methods |
| --- | --- | --- |
| `firmware/ATLAS-MeshCore-companion-USB-BLE-WiFi-merged.bin` | Companion radio | USB serial, BLE, Wi-Fi TCP |
| `firmware/ATLAS-MeshCore-repeater-merged.bin` | Repeater | USB serial configuration/CLI; no companion BLE service |

Both images include GPS support on the corrected GPIO43/44 UART mapping. The companion exposes GPS settings without relying on the short boot-time auto-detection and includes `gps diag`. The repeater uses the shared GPS CLI, including `gps diag`.

## Rebuild

Read [`docs/BUILD.md`](docs/BUILD.md) for the complete setup and commands. In short, install PlatformIO Core 6.2.0, enter `source/`, then run:

```sh
MERGED_BIN_PATH="$PWD/outputs/ATLAS-MeshCore-companion-USB-BLE-WiFi-merged.bin" pio run -e ATLAS_companion_radio_ble -t mergebin
MERGED_BIN_PATH="$PWD/outputs/ATLAS-MeshCore-repeater-merged.bin" pio run -e ATLAS_repeater -t mergebin
```

PlatformIO downloads the ESP32 platform, toolchain, framework, and libraries on the first build. The source is based on MeshCore commit `75b04ef06def54b348400cb1b138afb6749ffd4f`; local ATLAS changes are described in [`docs/ATLAS-PORT.md`](docs/ATLAS-PORT.md).

## Flashing

These are merged ESP32 `.bin` images. In the MeshCore web flasher, select **Custom Firmware** and choose the image for the role you want. Back up the device before changing firmware. Avoid **Full Erase** when you want to preserve the device identity and saved settings.

The repeater image has the default administrator password `password`; change it during repeater setup. GPS is initially off unless saved device preferences say otherwise. Enable it with `gps on`, then inspect it with `gps diag`.

## Validation

Both builds completed successfully on December 2, 2026. The companion GPS UART fix was then exercised on the user’s device; the reported diagnostic included `ub:54961`, `ok:1166`, `bad:3`, `sat:4`, and `fix:1`.

SHA-256 checksums for the supplied images are in [`SHA256SUMS.txt`](SHA256SUMS.txt). Source license information is retained in `source/license.txt`.

## Licensing

ATLAS-specific firmware configuration, board files, and original code changes are licensed under the MIT License; see [LICENSE-MIT](LICENSE-MIT). Project-authored documentation and photographs in the root README and `docs/` are licensed under CC BY 4.0; see [docs/LICENSE-CC-BY-4.0.md](docs/LICENSE-CC-BY-4.0.md). Upstream MeshCore source and other third-party components retain their own licenses and notices, including `source/license.txt`. The firmware binaries combine these components and are subject to all applicable license terms.

## AI Assistance

An AI coding assistant helped analyze the upstream source, as well as develop ATLAS-specific firmware changes. AI-generated suggestions can be incomplete or incorrect. The firmware was built and key GPS functions were tested on ATLAS units, but users should verify the wiring, firmware behavior, and local radio requirements for their own setup before use.
