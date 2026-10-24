# NavLayer

[日本語](README.ja.md)

For when you want to add a "navigation layer that only exists while held down" to any USB keyboard. **While CapsLock is held, H/J/K/L become the arrow keys** (U/O become Home/End). It feels just like a laptop's Fn layer or vim's arrows, and nothing is installed on the PC.

- **How the layer works**: CapsLock is remapped to a virtual key (`VirtualUsage::V1`), and one layer is set up to be enabled by that virtual key. The substitutions in `layer.remap()` only take effect while the layer is active, and keys with no entry pass through as-is, so you can still type normally while holding CapsLock.
- **Decided on press**: a key's identity ("what it becomes") is fixed the instant it is pressed, and held until released. Even if you release CapsLock (the trigger) first, an arrow key you are still holding stays as an arrow (it does not get stuck).
- CapsLock becomes a **dedicated layer (Fn) key** and never reaches the PC (the Caps toggle is gone too). If you want to keep CapsLock, change the trigger key in the sketch to a different key.
- You can register multiple layers (up to `MaxLayers`), and by giving each a different virtual key as its trigger you can stack them.

## Customization

Just follow `config.addLayer(...)` with `nav.remap(source key, replacement)`. The replacement can cross key types (for example, turning the number row into media keys while the layer is active):

```cpp
nav.remap(esp32keybridge::KeyboardUsage::Digit1,
          esp32keybridge::ConsumerUsage::VolumeDecrement);
```

## Hardware setup (ESP32-P4)

You need an ESP32-P4 because it uses two USB paths (Host + Device) (a single-USB chip like the ESP32-S3 will not work on its own).

- **USB Device = HS port**: plug this into the PC.
- **USB Host = FS port**: plug the keyboard in here.

For details on the P4's USB ports (which connector is wired to which pin, when the FS PHY swap is needed, the M5Stack Tab5 case, etc.), [../SwapCtrlCapsLock/README.md](../SwapCtrlCapsLock/README.md) is the reference. This example follows the same wiring.

## Prepare and run

1. Check the [example guide](../../../docs/GUIDE_EXAMPLES.md) for setup and hardware. Use the root README for supported boards and dependencies.
2. Open [NavLayer.ino](NavLayer.ino) and select the actual board/port. Prepare the dependencies used by these includes:

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. After upload, observe the display or other output used by this example. If using Serial, match its initialization in the source.

## Follow the sketch

Give any USB keyboard a "hold to navigate" layer: while CapsLock is held,
H/J/K/L become the arrow keys (and U/O become Home/End), like a laptop Fn
layer or the vim arrows. Nothing is installed on the PC, and CapsLock
itself no longer toggles caps - it becomes the layer (Fn) key.

How the layer works: CapsLock is remapped to a virtual key that triggers
a layer; while that trigger is held, the layer's remaps apply. Resolution
is fixed at press time, so releasing CapsLock first still holds whatever
arrow was already pressed - no stuck keys.

Hardware: one ESP32-P4 (two USB roles are needed, so single-USB chips
like the ESP32-S3 cannot run this sketch alone).
  - USB Device = HS port: plug this into the PC.
  - USB Host = FS port: plug the keyboard in here.
The P4 USB port details (and the optional FS PHY swap) are documented in
the SwapCtrlCapsLock example; this sketch follows the same wiring.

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

Switch to a navigation key layer and verify the result on its output. First use the supplied input, then change one configuration or data source at a time.

| Symptom | First check |
|---|---|
| No output | Board/dependencies, initialization results, output destination and Serial baud |
| Starts but stops making progress | Wait conditions, buffer space, peer/input readiness and service calls |
| Unexpected values | Lengths/units, format, data lifetime, shared state and partial results |

See the [guide](../../../docs/GUIDE_EXAMPLES.md) for shared principles and the [example index](../../README.md) for the next sketch.
