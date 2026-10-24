// en: Convert keyboard-mode barcode scans into Serial text
// ja: キーボード形式のバーコードをシリアル文字列へ変換する
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspUsbHost.h>
#include <ESP32KeyBridgeSerial.h>
#include <EspUsbHost.h>

EspUsbHost usbHost; // barcode reader side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspUsbHostKeyboardInputAdapter scanner(usbHost);
esp32keybridge::TextOutputAdapter text(Serial);

void setup()
{
  // 1) Start the hardware.
  Serial.begin(115200);
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbHost.begin();

  // 2) Wire the bridge. The layout lives with the input: the scanner is
  //    engraved as en_us (what most scanners send), and convertLayout
  //    decodes its keystrokes to characters. The decoded text — including
  //    the scan-terminating Enter as a newline — flows to the text
  //    output. Set convertLayout(KeyboardLayout::jaJp()) if the scanner is
  //    configured for JIS.
  esp32keybridge::ESP32KeyBridgeConfig config;
  esp32keybridge::InputConfig &scannerConfig = config.addInputConfig();
  scannerConfig.convertLayout(esp32keybridge::KeyboardLayout::enUs());
  bridge.addInput(scanner, scannerConfig);
  bridge.addOutput(text);

  // 3) Build and apply the configuration.
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  bridge.update();
  delay(1);
}
