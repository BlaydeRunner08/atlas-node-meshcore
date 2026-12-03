# Converting an ATLAS Node to MeshCore

## Background

This guide describes how to rewire the ATLAS Node's GPS cable and install the ATLAS-specific MeshCore firmware. It is intended for ATLAS Node owners who are comfortable handling small connectors and following firmware flashing instructions.

Based on the public Kickstarter comments and information available to me, the ATLAS project appears to have been left without ongoing developer support. Backers have reported that promised software support, including a working iOS app, did not materialize; comments have also described problems with the Android app's map. I cannot independently verify every report, and I do not know why development stopped. This guide focuses on a community effort to keep the hardware useful by adapting it to MeshCore.

The ATLAS hardware can run MeshCore with custom firmware. During development, I found that the GPS cable needed reconfiguration for the Quectel L76K module to communicate correctly with the ESP32-S3. After correcting the cable and installing the Companion firmware, the node connected to the MeshCore phone app, exchanged messages, and reported GPS data.

> **Before you start:** Disconnect all power from the ATLAS Node before working on the cable.
>
> **Cable orientation:** The modified cable is directional and must not be plugged in backwards. Confirm its orientation against the photos before reconnecting it. Incorrect wiring can damage the GPS module, the ATLAS board, or both.

## What you’ll need

- An ATLAS Node and its Quectel L76K GPS module
- A fine-point tool, such as a dental pick or sewing needle
- Optional: small forceps or needle-nose pliers
- A computer with a USB data cable
- Google Chrome or Microsoft Edge for the web flasher
- The ATLAS MeshCore firmware files from this kit
- A steady hand and a little patience

## 1. Reconfigure the GPS cable

This section changes the GPS cable so the GPS power, ground, transmit, and receive signals reach the intended connections.

![ATLAS Node opened with GPS module connected, before any changes](images/atlas_node_before.png)

1. Unplug the ATLAS Node. For easier access, disconnect the cable from both the ATLAS board and the GPS module. Note which end and orientation connect to each board. After modification, the cable is directional and cannot be reversed.

![Disconnected GPS wiring harness](images/connector_original.png)

2. On the GPS-module end of the cable, gently lift the small retaining tab for the red wire at the far-left position, then withdraw the wire from the connector housing. A dental pick works well; a sewing needle may also work. With the retaining tab lifted, small forceps or needle-nose pliers can help pull the wire terminal out. Grip the terminal gently and avoid pulling on the insulation. Use light pressure so the retaining tab does not break.

![Retaining clip](images/connector_retaining_clip.png)
![Red wire being removed](images/red_wire_removal.png)
![Red wire full removed](images/red_wire_removed.png)

3. Repeat for the black, green, blue, white, orange, and brown wires. Leave the yellow wire in place.

![Seven wires removed](images/wires_removed.png)

4. With the GPS-side connector oriented exactly as shown in the photo, number its positions from left to right, 1 through 8. Move the four active wires to these positions:

   | Connector position | Wire | Signal |
   | --- | --- | --- |
   | 4 | White | GPS TX |
   | 5 | Green | GPS RX |
   | 7 | Red | 3.3 V |
   | 8 | Black | Ground |

![Black wire being inserted](images/wire_insertion.png)

5. Reinsert the unused wire terminals into the remaining connector positions, following the photo. These wires are not connected to active or powered signals on the ATLAS board.

6. Check that the four active wires are fully seated and that their retaining tabs have engaged. Compare the finished connector with the photo. If you have a multimeter, verify continuity from each wire to its intended signal before reconnecting the boards.

![Completed GPS wire harness](images/connector_complete.png)

7. Reconnect the cable to the ATLAS board and GPS module in the documented orientation. Do not force the connector. Because the modified cable is not reversible, check the orientation carefully before applying power.

![ATLAS node re-assembled. Note the wiring harness orientation](images/atlas_node_after.png)

## 2. Install the MeshCore firmware

Choose the firmware role before flashing:

- **Companion:** A portable node that connects to the MeshCore phone app. This is the best choice for most users.
- **Repeater:** A usually stationary node that relays traffic between other MeshCore nodes. The ATLAS Repeater firmware is configured and managed over USB; it does not provide the Companion BLE service.

For a general explanation of MeshCore roles, see [MeshCore roles explained](https://hexaspot.com/blogs/news/meshcore-roles-explained-companion-repeater-and-room-server).

![MeshCore roles](images/meshcore_roles.png)

1. Back up the device before changing firmware. Connect the ATLAS Node to your computer with a USB data cable.
2. In Google Chrome or Microsoft Edge, open the [MeshCore Flasher](https://meshcore.io/flasher).
3. Choose **Custom Firmware**, then select the matching merged `.bin` file from this kit:
   - Companion: `firmware/ATLAS-MeshCore-companion-USB-BLE-WiFi-merged.bin`
   - Repeater: `firmware/ATLAS-MeshCore-repeater-merged.bin`
4. Click **Flash!**, then select the ATLAS Node’s USB serial port.

![Custom firmware option](images/custom_firmware.png)
![Flash firmware](images/flash_firmware.png)
![USB serial selection](images/usb_serial.png)

5. Wait for flashing to finish and for the flasher to report that the device has reset.

![Flash progress](images/flashing_progress.png)

6. If you installed the Companion firmware, continue to “Set up the Companion.” If you installed the Repeater firmware, leave it powered for a few minutes, then use the [MeshCore configuration site](https://config.meshcore.io) to connect and configure it. Repeater setup is outside the scope of this guide; follow current MeshCore documentation for the configuration steps. Change the default repeater administrator password during setup.

## 3. Set up the Companion

1. Install the MeshCore app from [meshcore.io](https://meshcore.io).
2. In the app, choose **Connect** and select Bluetooth. Look for a device named `MeshCore-` followed by a short identifier. Select it and enter PIN `123456` when prompted.

![Device list](images/device_list.png)
![Device list](images/device_pin.png)
   **[PHOTOS: Bluetooth device list and PIN prompt]**

   If the node does not appear, wait about a minute for it to start, then refresh the device list. You can also close and reopen the app or power-cycle the node and try again.

3. If the app appears to time out after PIN entry, close and reopen it, then try connecting again. In testing, a second connection attempt continued to setup without asking for the PIN again.
4. Follow the Device Setup wizard. Choose a unique node name and the appropriate radio settings for your location and local network.

![Companion name choice](images/name_choice.png)

5. In **Settings → Position Settings**, enable GPS. GPS is disabled by default in these firmware builds.

![Enabling GPS](images/gps_enable.png)

6. To check GPS communication, open the command line in Settings and run `gps diag`. Check `sat` for the number of satellites being tracked and `fix` for the fix state. A `fix` value of `1` indicates that the module has a position fix. It may take time to acquire a fix, especially indoors or with a limited view of the sky.

![GPS diag output](images/gps_diag.png)
   **[PHOTO: `gps diag` output showing satellite and fix values]**

## Build the firmware yourself

The kit includes the full source tree, the ATLAS board configuration, dependency notes, and build commands. See [`BUILD.md`](BUILD.md) to rebuild the Companion and Repeater images. The GPS wiring and pin mapping are documented in [`ATLAS-PORT.md`](ATLAS-PORT.md).

## Technical details

The ATLAS firmware targets the ESP32-S3 and SX1262 radio. Both builds use the corrected GPS UART mapping: ESP32-S3 TX on GPIO43 and RX on GPIO44, at 9600 baud. The Companion firmware supports USB, BLE, and Wi-Fi; the Repeater firmware uses USB for its command-line configuration.

Use radio settings and frequencies permitted in your region. Verify your wiring and local radio requirements before use.

I am not affiliated with the original developer or the ATLAS Kickstarter project. This guide and firmware are provided as-is and used at your own risk. To the extent permitted by applicable law, I accept no responsibility for damage to your ATLAS Node, GPS module, computer, or other property resulting from following this guide.
