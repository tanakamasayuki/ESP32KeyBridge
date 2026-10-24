// en: Observe incoming key events
// ja: 入力されたキーイベントを観察する
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeGpio.h>
#include <ESP32KeyBridgeSerial.h>

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::GpioKeyInputAdapter buttons;
esp32keybridge::LogOutputAdapter monitor(Serial);

void setup()
{
  // 1) Start the hardware.
  Serial.begin(115200);

  // 2) Describe the buttons and wire the bridge.
  buttons.addKey(GPIO_NUM_4, esp32keybridge::KeyboardUsage::A, /*activeLow=*/true, /*pullUp=*/true);
  buttons.addKey(GPIO_NUM_5, esp32keybridge::KeyboardUsage::B, /*activeLow=*/true, /*pullUp=*/true);
  buttons.addKey(GPIO_NUM_6, esp32keybridge::ConsumerUsage::PlayPause, /*activeLow=*/true, /*pullUp=*/true);
  bridge.addInput(buttons);
  bridge.addOutput(monitor);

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
