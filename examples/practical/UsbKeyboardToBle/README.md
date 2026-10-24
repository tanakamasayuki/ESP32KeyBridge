# UsbKeyboardToBle

[日本語](README.ja.md)

Make a wired USB keyboard wireless. The keyboard plugs into the ESP32, and the PC / tablet / phone sees a **Bluetooth keyboard**. Keep the keyboard you like on a machine that has no free USB port, or on a tablet that has none at all.

- The keyboard is read through the USB Host input adapter, and the result goes out through the BLE HID output adapter (`EspBleHidOutputAdapter`) as a HID over GATT keyboard + consumer + mouse.
- Everything the bridge can do on the way through still applies: remap, disable, momentary layers, text macros, layout conversion. This sketch adds a hold-CapsLock navigation layer, because a wireless keyboard usually ends up somewhere without a mouse.
- Lock state comes from the Bluetooth host: its LED output report is the authority, and the bridge forwards it back to the USB keyboard's LEDs. Press Caps Lock on the keyboard and the LED follows the host, not a guess.

## Only one USB port is needed

The PC side is Bluetooth, not USB, so only the keyboard side uses USB. That means a single-USB chip is enough — an **ESP32-S3**, not the ESP32-P4 the USB-to-USB examples (`SwapCtrlCapsLock`, `NavLayer`, ...) require.

## Hardware setup (ESP32-S3)

- Plug the keyboard into the ESP32-S3's native USB port (read as USB Host). The board has to supply bus power to the keyboard: use a board with a USB-A host connector, or a USB-OTG cable plus external 5V.
- Power the board from its UART port or a battery. The serial console on UART0 shows the BLE state.

## Pairing

The device advertises as `KeyBridge Keyboard`. Pair with it once from the host's Bluetooth settings; bonding keeps it paired, and the sketch re-advertises after a disconnect so the host can come back on its own.

## ble.update() and bridge.update()

EspBle delivers its callbacks from the context that calls `ble.update()`, so it belongs in the same `loop()` as `bridge.update()` — and before it, so a report that just arrived is part of this cycle:

```cpp
void loop() { ble.update(); bridge.update(); delay(1); }
```

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [UsbKeyboardToBle.ino](UsbKeyboardToBle.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBle.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<EspBle.h>`, `<EspUsbHost.h>`

3. Upload and open the Serial monitor at 115200 baud. Check startup messages and input conditions in the source.

## Follow the sketch

Make a wired USB keyboard wireless: the keyboard plugs into the ESP32, and
the PC / tablet / phone sees a Bluetooth keyboard. Everything the bridge
can do to keys (remap, layers, layout conversion) still applies on the way
through - this sketch keeps it to a straight pass-through plus one extra:
CapsLock is turned into a hold-to-navigate layer, because a wireless
keyboard is usually used somewhere without a mouse.

Only one USB role is needed here (the PC side is Bluetooth, not USB), so a
single-USB chip like the ESP32-S3 is enough - unlike the USB-to-USB
examples, which need an ESP32-P4.

Hardware: one ESP32-S3.
  - USB Host = the native USB port: plug the keyboard in here. The board
    must be able to supply bus power to the keyboard (a board with a USB-A
    host connector, or a USB-OTG cable plus external 5V).
  - Power the board from its UART port or a battery; the serial console on
    UART0 shows the pairing state.

Pairing: the device advertises as "KeyBridge Keyboard". Pair with it from
the PC/phone Bluetooth settings once; bonding keeps it paired afterwards.

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `usbHost.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `ble.advertising().start(...)` — Start work using the configured entry point; the context and objects must remain valid while it runs.
3. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
4. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
5. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
6. `ble.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Bridge a USB keyboard to BLE output and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
