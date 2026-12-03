# Build instructions

These steps rebuild both ATLAS firmware images from the included source tree. They are written for macOS and use PlatformIO's own esptool package; installing `esptool` separately is not needed.

## 1. Install a supported Python and PlatformIO

Use a current Python 3 installation. The builds in this kit were made with PlatformIO Core 6.2.0.

From Terminal, change into the extracted kit's `source` directory, then create an isolated environment:

```sh
cd /path/to/ATLAS-MeshCore-Rebuild-Kit/source
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install platformio==6.2.0
pio --version
```

The last command should report PlatformIO Core 6.2.0. If `python3` points to an old system Python, install a newer Python first and repeat these commands. The earlier ATLAS attempt using Python 3.8 encountered a `cryptography` build failure; this kit was rebuilt with a newer Python environment.

## 2. Build the companion image

From the `source` directory, with the virtual environment activated:

```sh
mkdir -p outputs
MERGED_BIN_PATH="$PWD/outputs/ATLAS-MeshCore-companion-USB-BLE-WiFi-merged.bin" pio run -e ATLAS_companion_radio_ble -t mergebin
```

The environment enables USB serial, BLE (PIN `123456`), Wi-Fi TCP, and GPS. The Wi-Fi interface is compiled in; configure network credentials after connecting. GPS uses ESP TX GPIO43, ESP RX GPIO44, and 9600 baud. The source fixes the ESP32 Arduino `setPins()` argument order, so it receives on GPIO44 and transmits on GPIO43. `gps diag` is available through the companion CLI command path.

## 3. Build the repeater image

```sh
MERGED_BIN_PATH="$PWD/outputs/ATLAS-MeshCore-repeater-merged.bin" pio run -e ATLAS_repeater -t mergebin
```

The repeater uses the same LoRa and GPS GPIO mapping. GPS support is compiled in and the boot-time GPS detection gate is bypassed so GPS controls are exposed; the stored GPS preference may still be off. Use `gps on` followed by `gps diag` in the USB CLI or repeater configuration console. The default repeater administrator password is `password`; change it during setup.

## 4. Confirm the output

PlatformIO reports a successful build and writes merged images to the paths given by `MERGED_BIN_PATH`. The merged image includes the bootloader, partition table, boot app, and application image, and is ready to flash at offset `0x0`.

Compare rebuilt binaries with the supplied firmware using:

```sh
shasum -a 256 outputs/ATLAS-MeshCore-companion-USB-BLE-WiFi-merged.bin
shasum -a 256 outputs/ATLAS-MeshCore-repeater-merged.bin
```

Exact hashes can vary if PlatformIO resolves newer versions for dependencies specified with version ranges. [`RESOLVED-DEPENDENCIES.md`](RESOLVED-DEPENDENCIES.md) records the versions used for the supplied images.

## 5. Flash and configure

The user handles flashing. In the MeshCore flasher, choose **Custom Firmware** and select the merged `.bin` for the desired role. Preserve a full-flash backup. Avoid **Full Erase** if you want to retain the current identity and settings. A role switch changes the firmware role, not the physical wiring.

After flashing the repeater image, connect through USB and use `gps on` then `gps diag`. Set the repeater's advertised location in configuration if it should advertise a fixed site location. A GPS fix does not appear instantly after boot; allow time under open sky.
