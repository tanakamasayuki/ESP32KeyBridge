// en: Map gamepad controls to keyboard actions
// ja: Gamepad操作をキー入力へ割り当てる
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspUsbHost.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbHost.h>
#include <EspUsbDevice.h>

EspUsbHost usbHost;     // gamepad side (FS)
EspUsbDevice usbDevice; // PC side (HS)

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspUsbHostGamepadInputAdapter gamepad(usbHost);
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

void setup()
{
  // 1) Start the hardware. The USB Device is fixed to the HS port, so the
  //    host explicitly takes the FS side.
  EspUsbHostConfig hostConfig;
  hostConfig.port = ESP_USB_HOST_PORT_FULL_SPEED;
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbHost.begin(hostConfig);

  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "GamepadToKeys";
  usbDevice.begin(deviceConfig);

  // 2) Map the controls, then wire the bridge. The hat/D-pad is the arrow
  //    keys; the first four buttons are common keys. Button numbers are
  //    1-based as the controller reports them - adjust to your gamepad.
  gamepad.mapHat(esp32keybridge::KeyboardUsage::Up, esp32keybridge::KeyboardUsage::Down,
                 esp32keybridge::KeyboardUsage::Left, esp32keybridge::KeyboardUsage::Right);
  gamepad.mapButton(1, esp32keybridge::KeyboardUsage::Space);
  gamepad.mapButton(2, esp32keybridge::KeyboardUsage::Enter);
  gamepad.mapButton(3, esp32keybridge::KeyboardUsage::Escape);
  gamepad.mapButton(4, esp32keybridge::KeyboardUsage::Backspace);
  bridge.addInput(gamepad);
  bridge.addOutput(pc);

  // 3) No transform needed: the mapped keys pass straight through.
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
