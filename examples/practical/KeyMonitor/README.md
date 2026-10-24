# KeyMonitor

[日本語](README.ja.md)

A bring-up tool for input hardware that prints what the bridge outputs to the serial console. Once you have wired up a button, watch presses and releases flow by and check your wiring before connecting a real output. Placing it alongside a real output to monitor the traffic flowing through works the same way.

- `LogOutputAdapter` emits a human-readable line whenever the set of pressed keys changes, a character is typed, or a relative axis moves. It is not the source of truth for lock state.
- This example uses no real HID output; it only prints logs to `Serial` (the board's USB-serial).

Example serial output:

```text
KEYS keyboard:04
KEYS keyboard:04 keyboard:05
KEYS (empty)
KEYS consumer:00cd
AXIS wheel +3
```

## Advanced: place it alongside a real output

Just add one monitor to any example and you can monitor in parallel with the real output:

```cpp
esp32keybridge::LogOutputAdapter monitor(Serial1);
bridge.addOutput(pc);       // real output
bridge.addOutput(monitor);  // monitor (to a separate stream)
```

## Hardware setup (ESP32-S3)

- Connect buttons between each pin and GND (in this example: GPIO4/5/6; change to match your wiring).
- Logs come out on `Serial` (the board's USB-serial).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [KeyMonitor.ino](KeyMonitor.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeSerial.h>`

3. Upload and open the Serial monitor at 115200 baud. Check startup messages and input conditions in the source.

## Follow the sketch

Prints what the bridge produces to the serial console — a bring-up tool
for input hardware. Wire your buttons, watch the presses and releases
scroll by, and confirm the wiring before connecting a real output.
Works the same next to a real output: add the monitor alongside it to
see the traffic.

Hardware: one ESP32-S3 with buttons between the pins below and GND. The
log comes out Serial (the board's USB-serial); no USB HID output is
used here.

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
2. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
3. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
4. `bridge.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Observe incoming key events and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
