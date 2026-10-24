# BarcodeToText

[日本語](README.ja.md)

For when you want to turn a USB HID barcode reader (the kind that "types" barcodes as key input) into a **text** stream on the serial port. Read it in the PC's serial monitor, pass it to another device, and so on. No keyboard focus or foreground app required.

- The barcode reader is read through the USB Host input adapter (a HID scanner in keyboard mode works as-is).
- **The layout is a setting on the input side.** Give the scanner input `convertLayout(en_us)` (the scanner's engraving) and the bridge decodes each press by its engraving into a character, which then flows into the character stream. `TextOutputAdapter` just writes those characters to a `Print` (here, `Serial`); it holds no layout on the output side.
- Shift is honored too, and the Enter that terminates a scan comes out as a newline (Tab as a tab).
- For a scanner set to JIS, make the input side `convertLayout(esp32keybridge::KeyboardLayout::jaJp())`.

## Advanced: send to another device over UART / stream typed characters too

You can change the destination just by swapping the `Print`. To send to another MCU or terminal instead of the PC, pass `Serial1` (a hardware UART):

```cpp
esp32keybridge::TextOutputAdapter text(Serial1);
```

Characters injected with `typeText()` flow to the same output too (injected text and the characters derived from `convertLayout` input presses flow as the same character stream).

## Hardware setup (ESP32-S3)

- Plug the barcode reader into the ESP32-S3's USB OTG port (it is read as USB Host).
- The decoded characters come out on `Serial` (the board's USB-serial = the PC-side serial port).

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [BarcodeToText.ino](BarcodeToText.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeSerial.h>`, `<EspUsbHost.h>`

3. Upload and open the Serial monitor at 115200 baud. Check startup messages and input conditions in the source.

## Follow the sketch

Turns a USB HID barcode reader (the kind that "types" the barcode as
keystrokes) into a stream of text on the serial port. Read the barcodes
from a PC serial monitor, or feed them to another device — no keyboard
focus or foreground app needed.

Hardware: one ESP32-S3. The barcode reader plugs into the USB OTG port
(read as a USB Host); the decoded text comes out Serial (the board's
USB-serial, i.e. the PC-facing serial port). Any keyboard-mode HID
scanner works.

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

Convert keyboard-mode barcode scans into Serial text and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
