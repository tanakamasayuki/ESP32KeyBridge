# TouchButtons

[日本語](README.ja.md)

This example shows **how to write your own input adapter**. As a subject it uses the ESP32-S3's built-in capacitive touch: touching a pad sends a media key to the PC. No external library and no extra parts required (a touch GPIO reacts to a short wire, foil, or even just the pin itself).

There are countless things that "can be an input": I2C expanders, all kinds of sensors, network reception, and so on. Instead of bundling them all into this library, we provide this one example so you can **write an adapter yourself**. Touch is merely the subject.

## The adapter contract (this is all)

Subclass `esp32keybridge::InputAdapter` and implement the following.

- **`update()` (required)**: read the hardware and update the internal `KeySet` with `press()` / `release()`. Called once per `bridge.update()`.
- **`keys()` (required)**: return the "set of keys currently pressed". This is the only thing the bridge reads.

Optional overrides:

- `connected()` (default: always connected) — reporting a disconnect removes that adapter's keys from the merge (prevents stuck keys).
- `setLockState(state)` (default: ignored) — when you want to reflect the host's lock state (CapsLock, etc.) on your own device (LEDs, etc.).
- `takeAxisDelta(axis)` (default: 0) — when you want to emit a relative amount such as mouse motion, wheel, or an encoder.

In `update()`, read whatever hardware you like (I2C, sensors, network), reflect presses into the `KeySet`, and return it from `keys()`. The bridge handles the rest — merging, remapping, layers, and output. The `TouchButtons` class in this example is that minimal template.

## Points specific to this subject

- **Lazy initialization**: the no-touch baseline is measured in the first `update()`, not in the constructor (the peripheral is reliably ready by then; the same style as the GPIO / encoder adapters).
- **The ESP32-S3's `touchRead()` value "increases" on touch** (the old ESP32 was the opposite). Chattering is prevented with hysteresis: a press when the value is well above the baseline, a release when it returns near the baseline. Tune the responsiveness with the coefficients (print `value` to see the raw reading).
- **Touch-capable GPIOs**: on the ESP32-S3 these are GPIO1–14. Change them to match your wiring.

## Key assignment (defaults)

| Pin | Key |
|---|---|
| GPIO4 | Volume − |
| GPIO5 | Play/Pause |
| GPIO6 | Volume + |

The `key` in `addPad(pin, key)` can be any kind (keyboard / consumer / mouse button / virtual key). You can also make it a virtual key and put it on a remap or layer on the config side.

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's USB OTG port into the PC (it appears as a composite HID device including media keys).
- Attaching a wire or foil to the touch GPIOs (4/5/6) gives you more touch area.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [TouchButtons.ino](TouchButtons.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

How to write your own input adapter, using the ESP32-S3's built-in
capacitive touch pads as the example hardware. Touch a pad and a media key
is sent to the PC. No external library and no extra parts: a short wire
(or a piece of foil, or just the pin) on each touch GPIO is enough.

The point of this example is the pattern, not the touch sensor. An input
adapter is any class that:
  1) subclasses esp32keybridge::InputAdapter,
  2) reads its hardware in update(), and
  3) returns the currently-pressed keys from keys().
That is the whole required contract. connected() (default: always
present), setLockState() (default: ignore), and takeAxisDelta() (default:
no movement) are optional overrides. Read your I2C expander, a sensor, a
network packet, anything, in update(); press/release keys in an internal
KeySet; hand it back from keys(). The bridge does the rest (merge, remap,
layers, output).

Hardware: one ESP32-S3 (its single USB OTG port is the keyboard device
plugged into the PC). Touch GPIOs 4/5/6 (adjust to your board).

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

Use touch inputs as bridge buttons and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
