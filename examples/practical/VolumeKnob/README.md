# VolumeKnob

[日本語](README.ja.md)

For when you want a physical volume knob on your desk. Turning the rotary encoder raises and lowers the PC's volume, and pressing it mutes. Since it works as a USB media key, no PC-side settings or resident software are required.

- The encoder is counted in hardware by the PCNT peripheral (no interrupts). Even if the loop blocks for a long time, rotation accumulates in the counter, so nothing is dropped (it is only reflected late). One notch (detent) = one tap, assigned via `mapToKeys(clockwise key, counter-clockwise key)`.
- The encoder's push switch is just a GPIO key, so use `GpioKeyInputAdapter` alongside it (you can add as many adapters as you like).
- Internally it is a full x4 quadrature decode of both the A and B phases on both edges, so one quadrature period yields 4 counts. That is divided by `setPulsesPerDetent` (default 4 = one notch of an EC11 = a full period) to normalize to "one notch = one tap / ±1" (the remainder is carried over, so there is no drift). For a type that emits 2 per notch or only half, match it with `knob.setPulsesPerDetent(n)`. For details, see "Rotary encoder: quadrature decode and detents" in [../../../docs/ADAPTERS.ja.md](../../../docs/ADAPTERS.ja.md).
- To add more encoders, add one adapter each (up to the number of PCNT units; the ESP32-S3 has 4 units).

## Advanced: turning it into a scroll dial or jog

Instead of taps, feed a relative axis to use it as a wheel or pointer:

```cpp
knob.mapToAxis(esp32keybridge::Axis::Wheel);
```

The direction and speed can be changed on the config side (`config.setAxisScale(Axis::Wheel, -2)` = invert + 2x. See the NaturalScroll example). It can be used the same way for a video-editing jog (`Axis::X`).

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's USB OTG port into the PC (it appears as a composite HID device including a keyboard).
- EC11-type encoder: A phase = GPIO5, B phase = GPIO6, common = GND, push switch = GPIO7 and GND (change to match your wiring).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [VolumeKnob.ino](VolumeKnob.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

A USB volume knob: turning a rotary encoder adjusts the PC volume,
pressing it toggles mute.

Hardware: one ESP32-S3 (its single USB OTG port is the device plugged
into the PC) and an EC11-style rotary encoder: the A/B phases on the
pins below with the common pin to GND, the push switch to GND. The
encoder is counted by the PCNT peripheral (hardware counting, no
interrupts).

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

Turn rotary input into volume controls and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
