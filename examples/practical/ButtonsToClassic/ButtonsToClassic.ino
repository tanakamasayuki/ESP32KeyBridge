// en: Send button-triggered keys over Classic HID
// ja: ボタンからClassic HIDのキーを送る
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspBleClassic.h>
#include <ESP32KeyBridgeGpio.h>
#include <EspBleClassic.h>

EspBleClassic bluetooth;

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::GpioKeyInputAdapter buttons;
esp32keybridge::EspBleClassicHidOutputAdapter host(bluetooth);

void setup()
{
  Serial.begin(115200);

  // The output adapter has already composed keyboard + consumer + mouse.
  // Classic publishes that descriptor through SDP when begin() runs.
  EspBleClassicConfig bluetoothConfig;
  bluetoothConfig.deviceName = "KeyBridge Classic";
  bluetoothConfig.classOfDevice.majorDeviceClass = 0x05; // Peripheral
  bluetoothConfig.classOfDevice.minorDeviceClass = 0x10; // Keyboard
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  if (!bluetooth.begin(bluetoothConfig))
  {
    Serial.printf("Classic start failed: %s\n", bluetooth.lastErrorDetail().c_str());
    return;
  }

  // Switches connect these pins to GND. Change the pins for your board.
  buttons.addKey(GPIO_NUM_25, esp32keybridge::KeyboardUsage::PageUp, true, true);
  buttons.addKey(GPIO_NUM_26, esp32keybridge::KeyboardUsage::PageDown, true, true);
  buttons.addKey(GPIO_NUM_27, esp32keybridge::ConsumerUsage::PlayPause, true, true);
  bridge.addInput(buttons);
  bridge.addOutput(host);

  esp32keybridge::ESP32KeyBridgeConfig config;
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  bluetooth.update();
  bridge.update();
  delay(1);
}
