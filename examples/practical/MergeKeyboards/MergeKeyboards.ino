// en: Merge keyboard inputs into one output
// ja: 複数キーボードの入力を1つの出力へまとめる
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspUsbHost.h>
#include <ESP32KeyBridgeGpio.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbHost.h>
#include <EspUsbDevice.h>

EspUsbHost usbHost;     // keyboard side (FS)
EspUsbDevice usbDevice; // PC side (HS)

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspUsbHostKeyboardInputAdapter keyboard(usbHost);
esp32keybridge::GpioKeyInputAdapter macroPad;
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
  deviceConfig.product = "MergeKeyboards";
  usbDevice.begin(deviceConfig);

  // 2) Wire both inputs into the one bridge. The GPIO buttons send keys the
  //    keyboard may not have - here media/navigation extras.
  macroPad.addKey(GPIO_NUM_4, esp32keybridge::ConsumerUsage::Mute,
                  /*activeLow=*/true, /*pullUp=*/true);
  macroPad.addKey(GPIO_NUM_5, esp32keybridge::ConsumerUsage::PlayPause,
                  /*activeLow=*/true, /*pullUp=*/true);
  macroPad.addKey(GPIO_NUM_6, esp32keybridge::KeyboardUsage::F13,
                  /*activeLow=*/true, /*pullUp=*/true);
  bridge.addInput(keyboard);
  bridge.addInput(macroPad);
  bridge.addOutput(pc);

  // 3) No transform needed: the default configuration passes the merged
  //    keys straight through.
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
