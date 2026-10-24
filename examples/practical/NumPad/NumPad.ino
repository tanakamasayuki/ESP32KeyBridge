// en: Build a keypad input and mapping
// ja: Keypadの入力と割り当てを組み立てる
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeGpio.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbDevice.h>

EspUsbDevice usbDevice; // PC side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::GpioMatrixInputAdapter pad;
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

void setup()
{
  // 1) Start the hardware.
  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "NumPad";
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbDevice.begin(deviceConfig);

  // 2) Describe the matrix and wire the bridge. Wiring and keymap are
  //    separate: the pin lists describe the lines (adjusted to your
  //    wiring), and setKeys() assigns the keys in row-major order — the
  //    code layout below IS the physical layout. Unused positions take
  //    esp32keybridge::Key().
  pad.setRowPins({GPIO_NUM_4, GPIO_NUM_5, GPIO_NUM_6, GPIO_NUM_7});
  pad.setColPins({GPIO_NUM_10, GPIO_NUM_11, GPIO_NUM_12});
  // The single-name using declaration (not `using namespace`) keeps the
  // keymap readable as a grid; the clang-format guards keep the grid
  // shape through auto-formatting.
  using esp32keybridge::KeyboardUsage;
  // clang-format off
  pad.setKeys({
      //              GPIO10                  GPIO11                       GPIO12
      /* GPIO4 */     KeyboardUsage::Keypad7, KeyboardUsage::Keypad8,      KeyboardUsage::Keypad9,
      /* GPIO5 */     KeyboardUsage::Keypad4, KeyboardUsage::Keypad5,      KeyboardUsage::Keypad6,
      /* GPIO6 */     KeyboardUsage::Keypad1, KeyboardUsage::Keypad2,      KeyboardUsage::Keypad3,
      /* GPIO7 */     KeyboardUsage::Keypad0, KeyboardUsage::KeypadPeriod, KeyboardUsage::KeypadEnter,
  });
  // clang-format on

  // Diodes are optional. Without them the adapter blocks ghosting, so
  // reliable simultaneous presses are limited to 2 keys (an ambiguous 3rd
  // key that would form a 2x2 rectangle is held back rather than risk
  // emitting a phantom). If every switch has a diode, uncomment this to
  // remove the block and allow unlimited N-key rollover:
  // pad.setHasDiodes(true);

  bridge.addInput(pad);
  bridge.addOutput(pc);

  // 3) Build and apply the configuration (nothing to transform here).
  esp32keybridge::ESP32KeyBridgeConfig config;
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  bridge.update();
  delay(1);
}
