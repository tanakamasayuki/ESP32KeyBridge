# NaturalScroll

[日本語](README.ja.md)

For when you want to invert the mouse wheel direction without touching the PC's settings. On a locked-down work PC or a shared PC where you cannot change the settings, everything is handled on the mouse side (this bridge), so you get the same feel across operating systems.

- The wheel flows through as a relative axis, and the negative scale in `config.setAxisScale(Axis::Wheel, -1)` inverts it. Buttons and pointer movement pass through untouched.
- The scale doubles as a multiplier: `-2` = inverted + 2x speed, `2` = same direction + 2x speed.
- If you connect multiple mice, the same transform applies to all of them together (the input adapter merges them).

## Advanced: swap the buttons for left-handed use

Mouse buttons are just another kind of key (`MouseUsage::Left` / `Right` / `Middle` / `Back` / `Forward`; unnamed numbered buttons use `mouseButtonKey(n)`), so you can swap them with a remap:

```cpp
config.global.remap(esp32keybridge::MouseUsage::Left, esp32keybridge::MouseUsage::Right);
config.global.remap(esp32keybridge::MouseUsage::Right, esp32keybridge::MouseUsage::Left);
```

Combined with inverting left/right pointer movement (`setAxisScale(Axis::X, -1)`), you can even set it up like a trackball placed in a different orientation.

## Hardware setup (ESP32-P4)

You need an ESP32-P4 because it uses two USB paths (Host + Device).

- **USB Device (PC side) = fixed to HS** (a constraint of arduino-esp32 3.3.10).
- **USB Host (mouse side) = explicitly set to FS**. On boards where the mouse connector is wired to the FS CDC pins (GPIO24/25), uncomment the PHY swap line in the sketch.

For details on the P4's USB ports, the caveat about boards whose labels differ from the actual wiring (the M5Stack Tab5 case), and the constraints when using HS for the Host, see [SwapCtrlCapsLock/README.md](../SwapCtrlCapsLock/README.md).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [NaturalScroll.ino](NaturalScroll.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Inverts the mouse wheel direction in hardware: natural scrolling on any
PC without touching its settings (locked-down office machines, shared
PCs, or one mouse behaving the same across every OS).

Hardware: one ESP32-P4 (two USB roles are needed).
  - USB Device = HS port: plug this into the PC. Enumerates as a
    composite keyboard + consumer + mouse device. Fixed to HS by the
    arduino-esp32 (3.3.10) library.
  - USB Host = FS port: plug the mouse in here. Port details and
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

Invert a mouse scroll direction and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
