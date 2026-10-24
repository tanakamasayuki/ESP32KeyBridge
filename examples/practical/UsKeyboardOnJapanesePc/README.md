# UsKeyboardOnJapanesePc

[日本語](README.ja.md)

For when you want to type as engraved with a US-layout keyboard or barcode reader, on a PC left on the Japanese (ja_jp) setting. The OS settings are not changed.

- Printable keys are turned back into characters by their engraving (en_us), then re-encoded into keystrokes for the PC-side layout (ja_jp). Any needed Shift is synthesized or suppressed automatically (`'` → Shift+7, etc.).
- What the settings mean: the engraving (`keyboardConfig.convertLayout(enUs)`) is a **per-input-device** attribute, while `config.hostLayout = jaJp()` is a declaration of "**how the PC is already configured**" (nothing on the PC side is changed). Since every output receives the same set of presses, the destination interpretation is held in the bridge in exactly one place.
- Shortcuts involving Ctrl/Alt/GUI are passed through unchanged.
- **The Pause key toggles conversion on/off.** In environments that interpret keys differently from the bridge, such as a BIOS, turn it off to pass the raw keys through.
- Characters that cannot be typed are discarded and counted (`layoutConvertFailCount()`).

## Hardware setup (ESP32-P4)

This uses two USB buses (Host + Device), so an ESP32-P4 is required.

- **USB Device (PC side) = fixed to HS** (a constraint of arduino-esp32 3.3.10).
- **USB Host (keyboard side) = explicitly set to FS**. On boards where the keyboard's connector is wired to the FS CDC pins (GPIO24/25), uncomment the PHY swap line in the sketch.

For details on the P4's USB ports, a note about boards where the label and actual wiring differ (the M5Stack Tab5 case), and the constraints when using HS for Host, see [SwapCtrlCapsLock/README.md](../SwapCtrlCapsLock/README.md).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [UsKeyboardOnJapanesePc.ino](UsKeyboardOnJapanesePc.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Lets a US-engraved keyboard (or barcode reader) type exactly what its
keycaps say on a PC that stays configured for the Japanese (ja_jp)
layout. No settings are changed on the PC.

Hardware: one ESP32-P4 (two USB roles are needed).
  - USB Device = HS port: plug this into the PC. Fixed to HS by the
    arduino-esp32 (3.3.10) library.
  - USB Host = FS port: plug the US keyboard / barcode reader in here.
    Port details and board caveats: see SwapCtrlCapsLock/README.ja.md.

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

Convert a US keyboard for a Japanese-layout host and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
