# NumPad

[日本語](README.ja.md)

For when you want to build your own numeric keypad, macro pad, or custom keyboard. Wire the switches as a matrix (each switch sits at the intersection of a row line and a column line), connect them directly to the GPIOs, and connect it to the PC as a USB keyboard. This example is a 4x3 = 12-key numeric keypad.

- The wiring and the keymap are kept separate. `setRowPins()` / `setColPins()` define the wiring (rows = scan outputs, columns = internal pull-up inputs), and `setKeys()` is the keymap, where the **row-major order = the physical layout** (the way the code looks is the key layout itself; the same convention as QMK keymaps). No coordinates or indices appear.
- Put the invalid key `esp32keybridge::Key()` at positions you do not use. If the element count does not match rows x columns, `setKeys()` returns false.
- Scanning and debounce (`setDebounceMillis()`) run in a dedicated task inside the adapter (1kHz), so even if `loop` blocks for a long time, you will not drop a short tap.
- **Diodes are optional.** Without them, the adapter blocks the ghosting that occurs when three or more keys are pressed at once (the phenomenon where a key you are not pressing appears to be pressed), so reliable simultaneous presses are limited to 2 keys — an ambiguous 3rd key that would complete a 2x2 rectangle is held back rather than risk emitting a phantom. If you add a diode to every switch, `pad.setHasDiodes(true)` removes the block (unlimited N-key rollover).
- The keypad's number keys switch between digits and cursor movement based on the **PC's NumLock state** (just like a real numeric keypad). The PC is the source of truth for the lock state.

## Advanced: make it a macro pad

There are two ways, and the criterion for choosing between them is "**does that key need to be seen by the PC?**"

- **Assign a shortcut on the app side**: the app watches for the key and interprets it, so you need a real key that reaches the PC. `KeyboardUsage::F13` through `F24` (extended function keys that hardly exist on any physical keyboard) will not collide with existing keys.
- **Type canned text**: the expansion into characters happens **inside the bridge**, so the trigger key itself does not need to be seen by the PC. Use a virtual key (`VirtualUsage::V1`, etc.; it does not reach the PC) + `config.textMacro(...)` (the same pattern as the FootSwitch example).

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's USB OTG port into the PC (it appears as a composite HID device that includes a keyboard).
- The switches connect at the intersections of the row and column lines. The wiring in this example: rows = GPIO4/5/6/7, columns = GPIO10/11/12 (change these to match your wiring).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [NumPad.ino](NumPad.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

A homemade numeric keypad: 12 switches in a 4x3 matrix wired straight
to GPIO pins, showing up as a USB keyboard. The same recipe scales to
macro pads and full custom keyboards.

Hardware: one ESP32-S3 (its single USB OTG port is the keyboard device
plugged into the PC) and a switch matrix: each switch sits between one
row line and one column line. Diodes are optional — without them, ghost
blocking limits reliable chords to two keys.

  Layout            rows (scan outputs)   columns (inputs, pull-up)
  7 8 9             GPIO4  GPIO5          GPIO10  GPIO11  GPIO12
  4 5 6             GPIO6  GPIO7
  1 2 3
  0 . Enter

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `usbDevice.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
3. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
4. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
5. `bridge.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Build a keypad input and mapping and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
