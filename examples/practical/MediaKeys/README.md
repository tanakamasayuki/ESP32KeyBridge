# MediaKeys

[日本語](README.ja.md)

For when you have a keyboard without media keys and want to turn unused keys (F13–F15, etc.) into volume and play/pause keys.

- Because a remap can cross key types, you can write keyboard key → consumer key assignments one line at a time (F13 → volume down, F14 → volume up, F15 → play/pause).
- While held, the key is delivered as held down, and the PC interprets things like continuous volume changes.
- The USB Device output (`EspUsbDeviceHidOutputAdapter`) always appears to the PC as a **composite HID device** of keyboard + consumer + mouse. Media keys are sent from the consumer interface; an unused interface (mouse, in this example) simply sends no reports and does no harm. The USB interface layout is fixed at `usbDevice.begin()` time and cannot be added or removed dynamically, by the nature of USB.

## Hardware setup (ESP32-P4)

An ESP32-P4 is required because two USB channels (Host + Device) are used.

- **USB Device (PC side) = fixed HS** (a constraint of arduino-esp32 3.3.10).
- **USB Host (keyboard side) = FS explicitly specified**. On boards where the keyboard connector is wired to the FS CDC pins (GPIO24/25), uncomment the PHY swap line in the sketch.

For details on the P4's USB ports, notes on boards whose markings differ from the actual wiring (the M5Stack Tab5 case), and the constraints of using HS for the Host, see [SwapCtrlCapsLock/README.md](../SwapCtrlCapsLock/README.md).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [MediaKeys.ino](MediaKeys.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Turns unused keys (F13-F15) into volume and play/pause keys, for
keyboards that have no media keys of their own.

Hardware: one ESP32-P4 (two USB roles are needed).
  - USB Device = HS port: plug this into the PC. Enumerates as a
    composite keyboard + consumer device. Fixed to HS by the
    arduino-esp32 (3.3.10) library.
  - USB Host = FS port: plug the keyboard in here. Port details and
    board caveats: see SwapCtrlCapsLock/README.ja.md.

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `usbHost.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
3. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
4. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
5. `bridge.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Map input to media control actions and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
