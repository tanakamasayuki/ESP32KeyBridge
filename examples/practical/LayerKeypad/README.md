# LayerKeypad

[日本語](README.ja.md)

For when you want a small homemade keypad to have "two functions per key". Four keys act as **document/slide controls by default** (Page Up/Down, Home, End), and become **media keys (volume, track skip) only while you hold the Fn key**. One physical pad, two faces of functionality — the same idea as a laptop's Fn layer, built out of plain buttons.

- **How the layer works**: the Fn key is a virtual key (`VirtualUsage::V1`) used only to trigger the layer (it never reaches the PC). The `layer.remap()` substitutions apply only while Fn is held; release Fn and each key returns to its base function.
- **Crossing key types**: a layer remap can cross key types. In this example keyboard keys (PageUp, etc.) are swapped for consumer keys (volume, etc.).
- **Resolved on press**: a key's function is decided the moment it is pressed and held until release. Even if you release Fn while a key is still held, that key keeps the function it had when pressed (it does not get stuck).

## Key assignments

| Pin | Base | While holding Fn |
|---|---|---|
| GPIO4 | **Fn** (layer key) | — |
| GPIO5 | Page Up | Volume + |
| GPIO6 | Page Down | Volume − |
| GPIO7 | Home | Previous track |
| GPIO8 | End | Next track |

To add keys or change assignments, just add more `addKey()` and `fn.remap()` calls. To stack more layers, make Fn a different virtual key and add one more `addLayer()` (up to `MaxLayers`).

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's USB OTG port into the PC (it appears as a composite HID device that includes a keyboard).
- Connect a momentary switch between each pin and GND (internal pull-up, closed = pressed). Change the pin numbers to match your wiring.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [LayerKeypad.ino](LayerKeypad.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

A small GPIO keypad with two functions per key: normally the four keys
are document/slide navigation (Page Up/Down, Home, End); while the Fn key
is held they become media keys (volume and track skip). One physical
pad, two banks - the classic Fn layer, built from plain buttons.

How the layer works: the Fn key is a virtual key that triggers a layer.
While it is held, the layer's remaps apply (here the navigation keys turn
into consumer/media usages - a layer can remap across key kinds); with Fn
released, every key passes through as its base function. Resolution is
fixed at press time, so a key held across an Fn release keeps the value it
was pressed as (no stuck keys).

Hardware: one ESP32-S3 (its single USB OTG port is the keyboard device
plugged into the PC) and momentary switches between the pins below and
GND. The pins use the internal pull-up; closed = pressed.

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `usbDevice.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
3. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
4. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
5. `bridge.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

Review these application constants before adapting the sketch: `kFn`. Match pins, channels and capacities to your application.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Select alternate keypad mappings through layers and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
