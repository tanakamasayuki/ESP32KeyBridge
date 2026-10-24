# GamepadToKeys

[日本語](README.ja.md)

For when you want to operate a PC as a keyboard with a USB gamepad. **The D-pad becomes the arrow keys, and the face buttons become Space / Enter / Escape / Backspace**, and the PC sees an ordinary keyboard. Good for kiosk terminals, a living-room media PC, retro emulators that only accept a keyboard, accessibility use, and so on.

- The gamepad adapter maps each control to a Key (any kind you like), and from there the bridge handles it as ordinary keyboard input. You can layer remaps and layers on top too. **Only the controls you assign** do anything.
- Supported: buttons (HID Button page) and the hat/D-pad (HID Hat switch, 8 directions; diagonals press the two adjacent keys together). Analog sticks/triggers are not supported in this version.

## How to find button numbers

**Button numbers differ per controller.** If a button other than the one you intended fires, adjust the numbers in `mapButton()` against the real device. An example procedure:

- Assign buttons 1-8 to distinct keys (e.g. 1-8), flash it, and press each button to identify which number it is.
- Or read the raw button numbers and usages with EspUsbHost's gamepad sample.

## Key assignments (defaults)

| Control | Key |
|---|---|
| D-pad | arrows (up/down/left/right) |
| Button 1 | Space |
| Button 2 | Enter |
| Button 3 | Escape |
| Button 4 | Backspace |

## Hardware setup (ESP32-P4)

Because two USB lines (Host + Device) are used, an ESP32-P4 is required (it will not work on a single-USB chip like the ESP32-S3 alone).

- **USB Device = HS port**: plug into the PC.
- **USB Host = FS port**: plug in the gamepad.

For the details of the P4's USB ports, [../SwapCtrlCapsLock/README.md](../SwapCtrlCapsLock/README.md) is the reference.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [GamepadToKeys.ino](GamepadToKeys.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Use a USB gamepad to control the PC as a keyboard: the D-pad becomes the
arrow keys and the face buttons become Space/Enter/Escape. Handy for
kiosks, a media PC on the couch, retro emulators that only take a
keyboard, or as an accessible input. The PC sees an ordinary keyboard,
so nothing is installed.

The gamepad adapter maps controls to keys (any key kind); the bridge then
forwards them like any other keyboard input, so you can also remap or add
layers on top. Only mapped controls do anything.

Button numbers differ between controllers. If a button does the wrong
thing, press each button and adjust the mapButton() numbers below (or read
the raw numbers with EspUsbHost's gamepad example).

Hardware: one ESP32-P4 (two USB roles are needed, so single-USB chips like
the ESP32-S3 cannot run this sketch alone).
  - USB Device = HS port: plug this into the PC.
  - USB Host = FS port: plug the gamepad in here.
The P4 USB port details are documented in the SwapCtrlCapsLock example.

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

Map gamepad controls to keyboard actions and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
