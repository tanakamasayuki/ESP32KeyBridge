// en: Bridge a BLE keyboard to USB device output
// ja: BLEキーボードをUSB Device出力へ渡す
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspBle.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspBle.h>
#include <EspUsbDevice.h>

EspBle ble;             // keyboard side
EspUsbDevice usbDevice; // PC side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspBleHidHostKeyboardInputAdapter keyboard(ble);
esp32keybridge::EspBleHidHostMouseInputAdapter mouse(ble);
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

void setup()
{
  Serial.begin(115200);

  // 1) Start the hardware.
  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "BleKeyboardToUsb";
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbDevice.begin(deviceConfig);

  EspBleConfig bleConfig;
  bleConfig.deviceName = "KeyBridge BLE Host";
  // Commercial keyboards refuse to hand out HID reports over an unencrypted
  // link, so security is required rather than optional here.
  bleConfig.security.enabled = true;
  bleConfig.security.bonding = true;
  if (!ble.begin(bleConfig))
  {
    Serial.printf("BLE start failed: %s\n", ble.lastErrorDetail().c_str());
    return;
  }

  // 2) Connect to a BLE keyboard. The adapters only consume HID reports; the
  //    scan / connect / pair / discover sequence stays with the sketch, so
  //    you can filter by name or address instead of "first HID device found".
  ble.scanner().onResult(
      [](const EspBleScanResult &result)
      {
        if (result.connectable && result.advertisesService("1812"))
        {
          ble.scanner().stop();
          ble.connect(result);
        }
      });
  // HID attributes are readable only after encryption, so discovery waits
  // for pairing to finish.
  ble.onSecurityChanged(
      [](const EspBleSecurityChanged &event)
      {
        if (event.success)
        {
          ble.hidHost().discover(event.connection.id);
        }
      });
  // Hands-off reconnection: a bonded keyboard that comes back is reconnected
  // and re-discovered without another scan.
  ble.setAutoReconnect(true);
  ble.hidHost().setAutoRediscover(true);
  // en: Start work using the configured entry point; the context and objects must remain valid while it runs.
  // ja: 設定した入口から処理を開始します。実行中はコンテキストとオブジェクトの寿命を保ちます。
  ble.scanner().start();

  // 3) Wire the bridge: BLE keyboard and mouse in, USB HID out. Lock state
  //    flows the other way - the PC's Caps/Num/Scroll LED report reaches the
  //    BLE keyboard's LEDs through the input adapter.
  bridge.addInput(keyboard);
  bridge.addInput(mouse);
  bridge.addOutput(pc);

  esp32keybridge::ESP32KeyBridgeConfig config;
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
