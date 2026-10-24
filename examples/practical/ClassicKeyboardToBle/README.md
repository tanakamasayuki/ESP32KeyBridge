# ClassicKeyboardToBle

[日本語](README.ja.md)

Makes an old Bluetooth Classic-only HID keyboard usable by a BLE HID Host. `EspBleClassicHidHost*InputAdapter` reads the Classic keyboard/mouse and the existing `EspBleHidOutputAdapter` publishes the result over BLE.

## Constraints

- **Original ESP32 only**; no other ESP32 SoC has a Classic radio.
- Replace `keyboardAddress`. Classic connects by Bluetooth address instead of scanning a BLE service advertisement. EspBle's `Classic/Inquiry` example can find it.
- Classic HID Host supports one link. Both adapters work when keyboard and mouse reports come from one composite device.
- EspBle 1.3.0 decodes keyboard and mouse reports on the Classic Host side. Consumer/gamepad reports reach the raw callback but are not inputs to these adapters.
- Running BLE and Classic together is experimental dual-host mode in EspBle. Use it only when the conversion genuinely needs both transports.
- Two host stacks consume substantial flash. With arduino-esp32 3.3.11's default partition this example uses about 97% of the app slot. Select a partition scheme with a larger app for product-specific additions.

Classic has no counterpart to BLE's `setAutoReconnect()` / `setAutoRediscover()`. A product must decide when to call `connect(address)` again after a disconnect; this minimal example connects once at startup.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [ClassicKeyboardToBle.ino](ClassicKeyboardToBle.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBle.h>`, `<ESP32KeyBridgeEspBleClassic.h>`, `<EspBle.h>`, `<EspBleClassic.h>`

3. Upload and open the Serial monitor at 115200 baud. Check startup messages and input conditions in the source.

## Follow the sketch

Make a legacy Bluetooth Classic keyboard visible to a BLE-only Host. Both
radios run on one original ESP32. BLE + Classic dual-host mode is useful but
experimental in EspBle; use it only when a single transport cannot work.

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `ble.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `ble.advertising().start(...)` — Start work using the configured entry point; the context and objects must remain valid while it runs.
3. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
4. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
5. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
6. `bluetooth.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Bridge Classic keyboard input to BLE output and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
