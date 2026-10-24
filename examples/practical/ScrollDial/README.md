# ScrollDial

[日本語](README.ja.md)

For when you want a physical scroll dial on your desk. Turning the rotary encoder scrolls the mouse wheel, and pushing the axis in gives a middle click. The PC sees an ordinary USB mouse (wheel + buttons), so no drivers or settings are needed.

- Where VolumeKnob uses `mapToKeys()` (tapping media keys), this is the `mapToAxis()` version that **feeds one detent into a relative axis**. The encoder uses hardware counting (PCNT), so even if `loop` gets stalled it will not drop any rotation (it just reflects it late).
- The push switch is just a plain GPIO key, so it is used together with `GpioKeyInputAdapter` and assigned to the mouse's middle button. The dial and the switch are merged as two inputs into one mouse.
- The **speed and direction** of scrolling are set with `config.setAxisScale(Axis::Wheel, n)`. A negative value inverts it (equivalent to macOS "natural" scrolling), and a larger absolute value makes it faster.

## Advanced: make it a jog dial

If you feed `Axis::X` instead of `Axis::Wheel`, you can use it for a video-editing jog (scrub) or horizontal scrolling:

```cpp
dial.mapToAxis(esp32keybridge::Axis::X);
```

For the number of pulses per detent (default 4 = EC11) and the details of x4 quadrature decoding, see "Rotary encoder: quadrature decoding and detents" in [../../../docs/ADAPTERS.ja.md](../../../docs/ADAPTERS.ja.md).

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's USB OTG port into the PC (it appears as a composite HID device that includes a mouse).
- An EC11-type encoder: phase A = GPIO5, phase B = GPIO6, common = GND, push switch = GPIO7 and GND (change these to match your wiring).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [ScrollDial.ino](ScrollDial.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

A desktop scroll dial: turning a rotary encoder scrolls the mouse wheel,
and pressing the encoder's shaft is a middle click. The PC sees an
ordinary USB mouse (wheel + buttons), so it works everywhere with no
driver or setting.

This is the mapToAxis() counterpart of VolumeKnob (which uses mapToKeys()
for media keys): here each detent feeds a relative axis instead of tapping
a key. Point it at Axis::X instead of Axis::Wheel and it becomes a jog
dial for video scrubbing; config.setAxisScale() shapes speed and
direction (negative reverses, like macOS "natural" scrolling).

Hardware: one ESP32-S3 (its single USB OTG port is the mouse device
plugged into the PC). An EC11-style rotary encoder with a push switch:
A phase = GPIO5, B phase = GPIO6, common = GND, push switch = GPIO7 and
GND (adjust to your wiring).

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

Turn a dial into scroll input and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
