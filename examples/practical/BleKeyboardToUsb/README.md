# BleKeyboardToUsb

[日本語](README.ja.md)

The other direction: use a **Bluetooth keyboard on a machine that will not pair with one**. A BIOS/UEFI screen, a KVM switch, an instrument, a game console, an old PC. The ESP32 connects to the BLE keyboard as a Bluetooth host and appears to the PC as an ordinary wired USB keyboard — no drivers, no pairing on the PC side.

- The keyboard is read through `EspBleHidHostKeyboardInputAdapter` (HID over GATT central) and forwarded to the PC through the USB Device HID output adapter.
- A BLE mouse is picked up as well by `EspBleHidHostMouseInputAdapter`: buttons become mouse buttons, movement and wheel become relative axes, and the PC gets a plain USB mouse too. A combo keyboard+mouse device works through one connection.
- Lock state flows the other way: the PC's Caps/Num/Scroll LED report is the authority and reaches the BLE keyboard's LEDs through the input adapter. Unlike the USB Host side, the BLE path also carries the JIS Kana LED.

## Only one USB port is needed

The keyboard side is Bluetooth, not USB, so only the PC side uses USB — a single-USB **ESP32-S3** is enough.

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's native USB port into the PC (it enumerates as the USB HID device).
- The serial console on UART0 shows the connection state.

## Pairing

Put the keyboard in pairing mode and reset the board. The sketch connects to the first connectable device advertising the HID service (`0x1812`), pairs, and bonds. After that `setAutoReconnect(true)` + `setAutoRediscover(true)` bring it back on their own.

Connection setup stays in the sketch on purpose — the adapters only consume HID reports. Filter `onResult` by name or address instead of "first HID device found" when more than one keyboard is in range.

## ble.update() and bridge.update()

EspBle delivers its callbacks from the context that calls `ble.update()`, so it belongs in the same `loop()` as `bridge.update()` — and before it, so a report that just arrived is part of this cycle:

```cpp
void loop() { ble.update(); bridge.update(); delay(1); }
```

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [BleKeyboardToUsb.ino](BleKeyboardToUsb.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBle.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspBle.h>`, `<EspUsbDevice.h>`

3. Upload and open the Serial monitor at 115200 baud. Check startup messages and input conditions in the source.

## Follow the sketch

Use a Bluetooth keyboard on a machine that will not pair with one: a BIOS
screen, a KVM, an instrument, a game console, an old PC. The ESP32 connects
to the BLE keyboard as a Bluetooth host and appears to the PC as an
ordinary wired USB keyboard - no drivers, no pairing on the PC side.

A BLE mouse is picked up too (the same connection carries both when the
device is a combo, and a separate mouse can be connected as well), so the
PC also gets a plain USB mouse.

Only one USB role is needed here (the keyboard side is Bluetooth, not USB),
so a single-USB chip like the ESP32-S3 is enough.

Hardware: one ESP32-S3.
  - USB Device = the native USB port: plug this into the PC.
  - The serial console on UART0 shows the connection state.

Pairing: put the keyboard in pairing mode and reset the board. The sketch
connects to the first connectable device advertising the HID service
(0x1812), pairs, and bonds; after that it reconnects on its own.

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `usbDevice.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `ble.scanner().start(...)` — Start work using the configured entry point; the context and objects must remain valid while it runs.
3. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
4. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
5. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
6. `ble.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Bridge a BLE keyboard to USB device output and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
