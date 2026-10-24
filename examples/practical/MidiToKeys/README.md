# MidiToKeys

[日本語](README.ja.md)

For when you want to turn a USB MIDI controller's pads or keys into keyboard shortcuts. Hitting a pad presses a key on the PC. The defaults map to **F13–F16** (function keys that apps assign to macros easily and that don't collide with anything else) and **two media keys**. The PC sees an ordinary keyboard, so no driver or MIDI software is needed.

- **Note On (velocity > 0) = press, Note Off = release**. Hold a pad down and the key stays held. Only mapped notes do anything, and the Key type is free (keyboard / consumer / mouse button / virtual key). You can also stack remaps and layers.
- This version uses **Note On/Off only** (control change, pitch bend, etc. are ignored). Velocity is used only to decide press vs. release.
- `midi.setChannel(n)` (0–15) narrows it to a single channel. The default is all channels.

## How to find note numbers

**Note numbers differ per controller** (drum pads often start at 36 = C1). If a different pad than intended fires, adjust the numbers in `mapNote()`. You can check a pad's note number in your DAW or MIDI monitor.

## Assignments (defaults)

| Note | Key |
|---|---|
| 36 | F13 |
| 37 | F14 |
| 38 | F15 |
| 39 | F16 |
| 40 | Play/Pause |
| 41 | Mute |

## Hardware setup (ESP32-P4)

An ESP32-P4 is required because two USB channels (Host + Device) are used (single-USB chips such as the ESP32-S3 will not work on their own).

- **USB Device = HS port**: plug into the PC.
- **USB Host = FS port**: plug in the MIDI controller.

For details on the P4's USB ports, [../SwapCtrlCapsLock/README.md](../SwapCtrlCapsLock/README.md) is the reference.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [MidiToKeys.ino](MidiToKeys.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Turn a USB MIDI controller's pads/keys into keyboard shortcuts: hitting a
pad presses a key on the PC. Mapped here to F13-F16 (function keys that
apps let you bind to macros without clashing with anything), plus two
media keys. The PC sees an ordinary keyboard, so no driver or MIDI
software is needed.

A MIDI Note On (velocity > 0) presses the mapped key and Note Off releases
it, so a held pad holds the key. Only mapped notes do anything; any key
kind is allowed, and you can remap or layer on top like any input.

Note numbers differ between controllers (drum pads often start at note 36
= C1). If a pad does the wrong thing, adjust the mapNote() numbers below.

Hardware: one ESP32-P4 (two USB roles are needed, so single-USB chips like
the ESP32-S3 cannot run this sketch alone).
  - USB Device = HS port: plug this into the PC.
  - USB Host = FS port: plug the MIDI controller in here.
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

Map MIDI messages into key actions and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
