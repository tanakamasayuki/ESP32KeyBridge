// en: Bridge a USB keyboard to BLE output
// ja: USBキーボードをBLE出力へ渡す
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspBle.h>
#include <ESP32KeyBridgeEspUsbHost.h>
#include <EspBle.h>
#include <EspUsbHost.h>

EspUsbHost usbHost; // keyboard side
EspBle ble;         // PC / phone side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspUsbHostKeyboardInputAdapter keyboard(usbHost);
esp32keybridge::EspBleHidOutputAdapter host(ble);

void setup()
{
  Serial.begin(115200);

  // 1) Start the hardware. The output adapter declared its HID profiles when
  //    it was constructed, so ble.begin() below publishes a keyboard +
  //    consumer + mouse HID service.
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbHost.begin();

  EspBleConfig bleConfig;
  bleConfig.deviceName = "KeyBridge Keyboard";
  // HID hosts expect an encrypted, bonded link.
  bleConfig.security.enabled = true;
  bleConfig.security.bonding = true;
  if (!ble.begin(bleConfig))
  {
    Serial.printf("BLE start failed: %s\n", ble.lastErrorDetail().c_str());
    return;
  }
  ble.advertising().setName(bleConfig.deviceName);
  // en: Start work using the configured entry point; the context and objects must remain valid while it runs.
  // ja: 設定した入口から処理を開始します。実行中はコンテキストとオブジェクトの寿命を保ちます。
  ble.advertising().start();
  // Advertise again after the host walks away, so it can come back.
  ble.onDisconnected([](const EspBleConnection &) { ble.advertising().start(); });

  // 2) Wire the bridge: USB keyboard in, BLE HID out.
  bridge.addInput(keyboard);
  bridge.addOutput(host);

  // 3) Hold CapsLock to turn H/J/K/L into the arrow keys (see the NavLayer
  //    example for the full explanation).
  esp32keybridge::ESP32KeyBridgeConfig config;
  esp32keybridge::LayerConfig &nav =
      config.addLayer(esp32keybridge::KeyboardUsage::CapsLock);
  nav.remap(esp32keybridge::KeyboardUsage::H, esp32keybridge::KeyboardUsage::Left);
  nav.remap(esp32keybridge::KeyboardUsage::J, esp32keybridge::KeyboardUsage::Down);
  nav.remap(esp32keybridge::KeyboardUsage::K, esp32keybridge::KeyboardUsage::Up);
  nav.remap(esp32keybridge::KeyboardUsage::L, esp32keybridge::KeyboardUsage::Right);
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  // EspBle delivers its callbacks from this update(), so it has to run in the
  // same context as bridge.update() - and before it, so a report that just
  // arrived is part of this cycle.
  ble.update();
  bridge.update();
  delay(1);
}
