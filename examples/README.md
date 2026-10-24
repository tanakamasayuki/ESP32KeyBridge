# Examples

[日本語](README.ja.md)

Every example is a **practical** one: a sketch for a real hardware setup, ready to flash as-is. They all share the same structure: 1) start the hardware, 2) wire the bridge, 3) build and apply the configuration.

## Practical Examples

- `BarcodeToText`: turn a USB HID barcode reader into a stream of text on the serial port. ESP32-S3 + USB Host.
- `BleKeyboardToUsb`: use a Bluetooth keyboard (and mouse) on a machine that will not pair with one — BIOS, KVM, console. ESP32-S3 + BLE HID Host/USB Device.
- `ButtonsToClassic`: control a legacy non-BLE HID Host from GPIO buttons. Original ESP32 + Bluetooth Classic HID Device.
- `ClassicKeyboardToBle`: expose an old Classic-only HID keyboard to a BLE HID Host. Original ESP32, experimental Classic/BLE dual-host mode.
- `FootSwitch`: type canned text, control media, or turn pages with foot switches or homemade buttons. ESP32-S3 + GPIO.
- `GamepadToKeys`: control the PC as a keyboard with a USB gamepad (D-pad = arrows, buttons = Space/Enter/...). ESP32-P4 + USB Host/Device.
- `KeyMonitor`: print the bridge output to the serial console to bring up or monitor input hardware. ESP32-S3 + GPIO.
- `LayerKeypad`: build a keypad where every key has two functions — hold Fn to switch the pad from navigation to media keys. ESP32-S3 + GPIO.
- `MediaKeys`: turn unused keys (F13...) into volume and play/pause keys. ESP32-P4.
- `MergeKeyboards`: combine several inputs (a USB keyboard plus extra GPIO buttons) into one keyboard the PC sees. ESP32-P4 + USB Host/Device + GPIO.
- `MidiToKeys`: turn a USB MIDI controller's pads/keys into keyboard shortcuts. ESP32-P4 + USB Host/Device.
- `NavLayer`: give any USB keyboard a hold-to-navigate (Fn) layer — hold CapsLock and H/J/K/L become the arrow keys. ESP32-P4 + USB Host/Device.
- `NumPad`: build a numeric keypad, macro pad, or custom keyboard from a GPIO-wired switch matrix. ESP32-S3 + GPIO.
- `NaturalScroll`: invert the mouse wheel direction without touching the PC's settings (swapping buttons for left-handed use, too). ESP32-P4.
- `ScrollDial`: a physical scroll dial on your desk (turn to scroll the wheel, press for a middle click; also works as a jog dial). ESP32-S3 + GPIO (rotary encoder).
- `SerialTextTyper`: type text received over serial into the PC (test automation, kiosks). ESP32-S3.
- `SwapCtrlCapsLock`: sit between a keyboard and a PC and swap CapsLock and Ctrl without changing either. ESP32-P4. **The P4 USB port details live in this example's README.**
- `TouchButtons`: learn how to write your own input adapter (worked example: the ESP32-S3's built-in capacitive touch pads as buttons). ESP32-S3.
- `UsKeyboardOnJapanesePc`: type as engraved on a US keyboard or barcode reader connected to a PC that stays on the ja_jp layout. ESP32-P4.
- `UsbKeyboardToBle`: make a wired USB keyboard wireless — the PC / tablet / phone sees a Bluetooth keyboard. ESP32-S3 + USB Host/BLE HID.
- `VolumeKnob`: a physical volume knob on your desk (rotary encoder; works as a scroll dial too). ESP32-S3 + GPIO.

## Connecting your own inputs and outputs

Start here:

- **A worked custom input adapter: `TouchButtons`** (subclass `InputAdapter`, read hardware in `update()`, return the pressed keys from `keys()` — the minimal template; an I2C expander, a sensor, or a network source follows the same shape).
- Minimal reference implementations: `ManualInputAdapter` / `ManualOutputAdapter` (press()/release() calls become an input; writes and text are recorded).
- Adapter responsibilities and API: the header comments of `InputAdapter` / `OutputAdapter` and the adapter headers (`ESP32KeyBridgeEspUsbHost.h`, ...).
- Report packing: the `buildHidKeyboardReport()` family of builders.

## Candidates

- BLE gamepad to keys: `EspBleHidHostGamepadInputAdapter` exists (same mapping as `GamepadToKeys`), but has no example of its own yet.

## Workflow and individual READMEs

Start with the [example workflow](../docs/GUIDE_EXAMPLES.md), then choose the relevant sketch.

A useful starting point is [practical/KeyMonitor](practical/KeyMonitor/README.md). Check its required hardware and choose another entry below if it does not match your setup.

| Example | Learn |
|---|---|
| [practical/BarcodeToText](practical/BarcodeToText/README.md) | Convert keyboard-mode barcode scans into Serial text |
| [practical/BleKeyboardToUsb](practical/BleKeyboardToUsb/README.md) | Bridge a BLE keyboard to USB device output |
| [practical/ButtonsToClassic](practical/ButtonsToClassic/README.md) | Send button-triggered keys over Classic HID |
| [practical/ClassicKeyboardToBle](practical/ClassicKeyboardToBle/README.md) | Bridge Classic keyboard input to BLE output |
| [practical/FootSwitch](practical/FootSwitch/README.md) | Map a foot switch to a key action |
| [practical/GamepadToKeys](practical/GamepadToKeys/README.md) | Map gamepad controls to keyboard actions |
| [practical/KeyMonitor](practical/KeyMonitor/README.md) | Observe incoming key events |
| [practical/LayerKeypad](practical/LayerKeypad/README.md) | Select alternate keypad mappings through layers |
| [practical/MediaKeys](practical/MediaKeys/README.md) | Map input to media control actions |
| [practical/MergeKeyboards](practical/MergeKeyboards/README.md) | Merge keyboard inputs into one output |
| [practical/MidiToKeys](practical/MidiToKeys/README.md) | Map MIDI messages into key actions |
| [practical/NaturalScroll](practical/NaturalScroll/README.md) | Invert a mouse scroll direction |
| [practical/NavLayer](practical/NavLayer/README.md) | Switch to a navigation key layer |
| [practical/NumPad](practical/NumPad/README.md) | Build a keypad input and mapping |
| [practical/ScrollDial](practical/ScrollDial/README.md) | Turn a dial into scroll input |
| [practical/SerialTextTyper](practical/SerialTextTyper/README.md) | Inject Serial text into keyboard output |
| [practical/SwapCtrlCapsLock](practical/SwapCtrlCapsLock/README.md) | Swap Ctrl and Caps Lock usages |
| [practical/TouchButtons](practical/TouchButtons/README.md) | Use touch inputs as bridge buttons |
| [practical/UsKeyboardOnJapanesePc](practical/UsKeyboardOnJapanesePc/README.md) | Convert a US keyboard for a Japanese-layout host |
| [practical/UsbKeyboardToBle](practical/UsbKeyboardToBle/README.md) | Bridge a USB keyboard to BLE output |
| [practical/VolumeKnob](practical/VolumeKnob/README.md) | Turn rotary input into volume controls |
