# FootSwitch

[日本語](README.ja.md)

For when you want to connect foot switches or homemade buttons to a PC as a keyboard. Use them for one-action input when your hands are full.

This example is a 3-switch setup:

| Pin | Key | Purpose |
|---|---|---|
| GPIO4 | virtual key (-> text macro) | type canned text (an email address, etc.) |
| GPIO5 | Consumer PlayPause | media pedal (play/pause) |
| GPIO6 | PageDown | turn pages in a presentation |

- Switches are registered with `addKey(pin, key, activeLow, pullUp)` (polarity and pull-up are specified per pin). The limit is simply the chip's GPIO count (`SOC_GPIO_PIN_COUNT`). Debounce is done inside the adapter.
- GPIO keys are sampled inside `update()` (= the loop rate). In a sketch that blocks the loop for a long time, presses shorter than the block are dropped — a deliberate trade-off aimed at long-press inputs like pedals and buttons (for a matrix where you must reliably catch short taps, use the dedicated-task `GpioMatrixInputAdapter`; see the list: [ADAPTERS.ja.md](../../../docs/ADAPTERS.ja.md)).
- A pedal can directly press any kind of key. Assign a consumer key and it becomes a media pedal as-is.
- Virtual keys are internal to the bridge and never reach the PC. Use the predefined slots `VirtualUsage::V1` through `V16` (if that is not enough, `virtualKey(n)` for any number 1-65535), naming them in the sketch (in this example, `kEmailPedal = VirtualUsage::V1`).
- Text is expanded into keystrokes using `config.hostLayout` (default en_us). Match it to the PC's layout setting.

## Advanced: add a momentary layer pedal

When used together with a keyboard input adapter, making a pedal the trigger for a "layer that is active only while held down" lets you, for example, turn J/K into Down/Up (layers work across inputs). Add one pedal and assign it a dedicated virtual key:

```cpp
const esp32keybridge::Key kNavPedal = esp32keybridge::VirtualUsage::V2;

pedals.addKey(GPIO_NUM_7, kNavPedal, /*activeLow=*/true, /*pullUp=*/true);

esp32keybridge::LayerConfig &nav = config.addLayer(kNavPedal);
nav.remap(esp32keybridge::KeyboardUsage::J, esp32keybridge::KeyboardUsage::Down);
nav.remap(esp32keybridge::KeyboardUsage::K, esp32keybridge::KeyboardUsage::Up);
```

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's USB OTG port into the PC (it appears as a composite HID device including a keyboard).
- Connect each switch between its pin and GND (pressed = closed). Change the pins to match your wiring.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [FootSwitch.ino](FootSwitch.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Foot switches (or homemade buttons) that work as a keyboard: one pedal
types a canned text, one is a play/pause media key, one turns the page
for presentations. Anything hands-free.

Hardware: one ESP32-S3 (its single USB OTG port is the keyboard device
plugged into the PC) and switches between the pins below and GND. The
pins use the internal pull-up; closed = pressed.

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `usbDevice.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
3. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
4. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
5. `bridge.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

Review these application constants before adapting the sketch: `kEmailPedal`. Match pins, channels and capacities to your application.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Map a foot switch to a key action and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
