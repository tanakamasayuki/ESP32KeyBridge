# ButtonsToClassic

[日本語](README.ja.md)

Turns three GPIO switches into a Bluetooth Classic (BR/EDR) keyboard/media controller for a legacy PC, console, or industrial Host that does not accept BLE HID. Prefer BLE when the Host supports it: BLE works on more ESP32 SoCs and uses less power.

## Hardware

This is for the **original ESP32 only**. ESP32-S3/C3/C6/H2/P4 have no Bluetooth Classic radio. Connect switches between GPIO 25/26/27 and GND (internal pull-ups, active low).

## Composition and pairing

`EspBleClassicHidOutputAdapter` sends the same keyboard 6KRO, one consumer usage, and mouse report as the BLE output, but as a Classic HID Device. Construct it before `bluetooth.begin()`, then pair with `KeyBridge Classic` from the Host's Bluetooth settings.

Classic stores the Report Descriptor and identity strings in one SDP record with a 214-byte limit. The adapter's three profiles fit with the default strings; unusually long strings in `EspBleClassicHidProfileConfig` can make `begin()` fail.

Callbacks are dispatched by `bluetooth.update()`, so call it before `bridge.update()` in the same `loop()`.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [ButtonsToClassic.ino](ButtonsToClassic.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBleClassic.h>`, `<ESP32KeyBridgeGpio.h>`, `<EspBleClassic.h>`

3. Upload and open the Serial monitor at 115200 baud. Check startup messages and input conditions in the source.

## Follow the sketch

Turn three switches into a Bluetooth Classic keyboard/media controller.
Use this only for a legacy Host that accepts BR/EDR HID but not BLE HID.
Bluetooth Classic exists only on the original ESP32 (not S3/C3/C6/P4).

These APIs are listed in their first source order. Registering a callback does not execute its body at that point.

1. `bluetooth.begin(...)` — Initialize this component after its prerequisites; inspect the returned status where provided.
2. `bridge.addInput(...)` — Register a live input adapter with its intended mapping/layout settings.
3. `bridge.addOutput(...)` — Register a live output adapter and initialize its underlying transport.
4. `bridge.applyConfig(...)` — Build/apply the registered routes and transformations after adapters have been registered.
5. `bluetooth.update(...)` — Advance the relevant component regularly from the execution context shown in this sketch.

## API usage and precautions

Initialize the underlying USB/BLE/Classic/UART hardware, register input and output adapters, then apply the configuration and keep bridge.update() running. A bridge does not create missing radio or USB capabilities on the board. Keep adapters, stacks and configuration-owned data alive as required.

Input layout decoding, output layout encoding, usage remapping, text injection and layer selection are different operations; choose them deliberately instead of assuming printed characters and HID usages are equivalent. Press/release state must stay balanced, especially when merging inputs or changing layers. Test output in a harmless text window.

For keyboard-to-text barcode conversion, only a keyboard-mode scanner fits this example; raw bulk/serial scanners require another adapter.

## Verify and troubleshoot

Send button-triggered keys over Classic HID and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
