# MergeKeyboards

[日本語](README.ja.md)

For when you want several input devices to appear to the PC as a single keyboard. It combines a USB keyboard with extra GPIO buttons and sends them to the PC as a composite HID device. Keys pressed on either input come out together, so it feels like adding physical keys to your existing keyboard.

## Two kinds of merging

- **The USB Host keyboard adapter automatically merges every keyboard on the stack** (plug multiple keyboards into a USB hub and up to 4 are merged). This is a single `addInput()`.
- **Adding another `addInput()` for a different kind of input** (a GPIO macro pad here) merges across adapters.

Merging is a **union**. A given key stays pressed until every input holding it releases it. Pressing the same key on two devices does not cause it to release the moment one of them is released (no getting stuck).

## Key assignments (GPIO macro pad)

| Pin | Key |
|---|---|
| GPIO4 | Mute |
| GPIO5 | Play/Pause |
| GPIO6 | F13 (for assigning an app shortcut) |

Add buttons by adding more `macroPad.addKey()`. The key type is free (keyboard / consumer / mouse button, etc.).

## Hardware setup (ESP32-P4)

An ESP32-P4 is required because two USB channels (USB keyboard input + USB Device output) are used. **On single-USB chips such as the ESP32-S3, USB keyboard input and USB Device output cannot coexist, so it will not work on its own** (merging GPIO only is still possible on the S3).

- **USB Device = HS port**: plug into the PC.
- **USB Host = FS port**: plug in the keyboard (or a hub with multiple keyboards).
- GPIO macro buttons: a momentary switch between each pin and GND (internal pull-up, closed = pressed).

For details on the P4's USB ports (connector-to-pin mapping, FS PHY swap, the M5Stack Tab5 case), [../SwapCtrlCapsLock/README.md](../SwapCtrlCapsLock/README.md) is the reference.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [MergeKeyboards.ino](MergeKeyboards.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Merge several input devices into one keyboard the PC sees. A USB keyboard
and a few extra GPIO macro buttons are combined and forwarded to the PC as
a single HID device: keys from either source appear together, so you can
bolt extra hardware keys onto an existing keyboard without the PC knowing.

Two kinds of merging happen here:
  - The USB Host keyboard adapter already merges every keyboard on its
    stack (plug a USB hub with several keyboards and they all combine, up
    to 4) - that is one addInput().
  - Adding a second, different input (the GPIO macro pad) with another
    addInput() merges across adapters too.
The merge is a union: a key stays pressed until every source that holds
it releases it, so the same key on two devices never gets stuck.

Hardware: one ESP32-P4 (two USB roles are needed - USB keyboard input and
USB device output - so single-USB chips like the ESP32-S3 cannot run this
sketch alone).
  - USB Device = HS port: plug this into the PC.
  - USB Host = FS port: plug the keyboard (or a hub of keyboards) in here.
The P4 USB port details are documented in the SwapCtrlCapsLock example.
The GPIO macro buttons are momentary switches between the pins below and
GND (internal pull-up, closed = pressed).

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

Merge keyboard inputs into one output and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
