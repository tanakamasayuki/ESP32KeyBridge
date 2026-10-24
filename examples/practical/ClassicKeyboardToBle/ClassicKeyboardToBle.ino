// en: Bridge Classic keyboard input to BLE output
// ja: Classicキーボードの入力をBLE出力へ渡す
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspBle.h>
#include <ESP32KeyBridgeEspBleClassic.h>
#include <EspBle.h>
#include <EspBleClassic.h>

EspBle ble;                    // destination Host side
EspBleClassic bluetooth;      // legacy keyboard side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspBleClassicHidHostKeyboardInputAdapter keyboard(bluetooth);
esp32keybridge::EspBleClassicHidHostMouseInputAdapter mouse(bluetooth);
esp32keybridge::EspBleHidOutputAdapter host(ble);

// Obtain this with EspBle's Classic/Inquiry example. Classic HID connects by
// address; there is no BLE-style service advertisement to filter.
const char *keyboardAddress = "00:00:00:00:00:00";

void setup()
{
  Serial.begin(115200);

  EspBleConfig bleConfig;
  bleConfig.deviceName = "KeyBridge BLE";
  bleConfig.security.enabled = true;
  bleConfig.security.bonding = true;
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  if (!ble.begin(bleConfig))
  {
    Serial.printf("BLE start failed: %s\n", ble.lastErrorDetail().c_str());
    return;
  }
  ble.advertising().setName(bleConfig.deviceName);
  // en: Start work using the configured entry point; the context and objects must remain valid while it runs.
  // ja: 設定した入口から処理を開始します。実行中はコンテキストとオブジェクトの寿命を保ちます。
  ble.advertising().start();
  ble.onDisconnected([](const EspBleConnection &) { ble.advertising().start(); });

  EspBleClassicConfig classicConfig;
  classicConfig.deviceName = "KeyBridge Classic Host";
  if (!bluetooth.begin(classicConfig) || !bluetooth.hidHost().begin())
  {
    Serial.printf("Classic start failed: %s\n", bluetooth.lastErrorDetail().c_str());
    return;
  }
  bluetooth.hidHost().connect(keyboardAddress);

  bridge.addInput(keyboard);
  bridge.addInput(mouse);
  bridge.addOutput(host);

  esp32keybridge::ESP32KeyBridgeConfig config;
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  bluetooth.update();
  ble.update();
  bridge.update();
  delay(1);
}
