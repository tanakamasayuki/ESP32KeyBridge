# SerialTextTyper

[日本語](README.ja.md)

For when you want to type text received over serial into the PC as keystrokes. Useful for test automation, initial setup of kiosks, and feeding text into "a machine you can only touch as a keyboard".

- There is no input adapter. A character stream (`typeText()` / `typeChar()`) is a first-class input to the bridge.
- Characters are **typed the moment they arrive** (no line buffering). Only for multi-byte UTF-8 characters does it wait until the continuation bytes arrive. A newline (CR / LF / CRLF) becomes a single Enter via the control-character table.
- Characters are expanded into keystrokes using `config.hostLayout` (en_us by default). If the layout setting on the PC differs, match it:

```cpp
esp32keybridge::ESP32KeyBridgeConfig config;
config.hostLayout = esp32keybridge::KeyboardLayout::jaJp();
bridge.applyConfig(config);
```
- `typeText()` accepts UTF-8. What can be turned into keystrokes are "printable characters present in the host layout table" (en_us = ASCII printable characters / ja_jp = ASCII printable characters + `¥`) and 5 kinds of control character (TAB / LF / CR / BS / ESC); anything else (kana, kanji, emoji, etc.) is discarded and counted (`textEncodeFailCount()`). For details, see "Character streams" in [DATA_MODEL.ja.md](../../../docs/DATA_MODEL.ja.md).
- Keystrokes advance one phase per update. The loop period is exactly the typing pace (about 1ms/phase in this example).
- Because reception is much faster than typing (115200bps ≒ 10,000 chars/sec vs about 333 chars/sec), it is regulated by **backpressure**: it reads from Serial only while there is room in the text queue (`bridge.typeAvailable()`), and while it is full the bytes stay in the UART RX buffer. No timeout, no blocking, and no characters are lost.

## Hardware setup (ESP32-S3)

- Plug the ESP32-S3's USB OTG port into the PC (it appears as a composite HID device including a keyboard).
- Text is received over UART serial (pins, or the board's USB-to-serial converter chip). Since the OTG port is used for HID, serial is on the UART side.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [SerialTextTyper.ino](SerialTextTyper.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. Upload and open the Serial monitor at 115200 baud. Check startup messages and input conditions in the source.

## Follow the sketch

Types text received over the serial port into the PC as keystrokes.
Useful for test automation, kiosk provisioning, or sending clipboard
text to a machine you can only reach as a keyboard.

Hardware: one ESP32-S3. Its USB OTG port is the keyboard device plugged
into the PC, so the text arrives on the UART serial (pins or the
board's USB-serial converter), line by line.

There is no input adapter here: the text stream is a first-class input
of the bridge (typeText / typeChar).

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `usbDevice.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
3. `bridge.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Inject Serial text into keyboard output and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
