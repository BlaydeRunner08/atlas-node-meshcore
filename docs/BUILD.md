# Build ATLAS MeshCore 1.19.0

The full source tree in `source/` already includes the ATLAS changes and [SX1262 AGC backport](../upstream-3824.patch).

From the repository root on macOS, using Python 3.14 and PlatformIO Core 6.2.0:

```sh
cd source
python3 -m venv .venv
source .venv/bin/activate
python -m pip install platformio==6.2.0
pio run -e ATLAS_companion_radio_ble -t mergebin
# To rebuild the existing Repeater separately:
pio run -e ATLAS_repeater -t mergebin
```

The two images appear under `.pio/build/<environment>/firmware-merged.bin`. They target a 4 MB ESP32-S3 and flash at offset `0x0`. Build timestamps and dependency resolution can change the rebuilt hashes. See the [resolved dependencies](RESOLVED-DEPENDENCIES.md) for the package versions used for this build.

## First boot checks

- Confirm the firmware reports 1.19.0 and use `get tx` to check the saved power. A fresh setup starts at 17 dBm. Exercise sending and receiving before stepping up the power.
- On both roles, use `gps diag` for serial and parser counters, then `gps fix` outdoors. Enable GPS first if needed. The Repeater provides `gps on` over its CLI.
- For USB, close other serial clients. Connect to the Companion with a USB-capable MeshCore web client. Connect to the Repeater with the MeshCore configurator or a 115200 baud terminal and try `ver`. Compare the time to the first response after a cold boot with the time when reopening the port after startup. The Companion uses framed serial. The Repeater exposes a text console.

To verify this update on hardware, send a LoRa packet and check that the red LED lights during TX and goes dark afterward. Set an allowed TX power different from 17 dBm, confirm with `get tx`, fully power-cycle, then run `get tx` again before changing anything in the app. Repeat with the other role if applicable.

## Companion storage and wireless checks

With the Companion connected in the app, use these CLI commands:

- `get storage` shows capacity, percentage used, and save errors. Check it before and after importing contacts. Reboot to confirm changes persist.
- `get atlas.rf` reports BLE advertising and default controller enums, the negotiated supervision timeout if reported by the phone, and the Wi-Fi cap when available. Enum `15` is the SDK's highest BLE setting (`ESP_PWR_LVL_P21`), which is a request rather than measured RF output.
- `get wifi.enabled` should show `0` after a clean flash. To opt in, configure a network, run `set wifi.enabled 1`, then reboot.

Before publishing, test app export/import, interrupted and low-space saves, and reconnect behavior with the phones you use. The [conversion guide](ATLAS-MESHCORE-CONVERSION-GUIDE.md#back-up-in-the-app-before-upgrading) describes the one-time erase.
