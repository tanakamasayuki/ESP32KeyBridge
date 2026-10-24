// en: Turn a dial into scroll input
// ja: DialをScroll入力へ変換する
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeGpio.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbDevice.h>

EspUsbDevice usbDevice; // PC side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::RotaryEncoderInputAdapter dial(GPIO_NUM_5, GPIO_NUM_6);
esp32keybridge::GpioKeyInputAdapter click; // the encoder's push switch
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

void setup()
{
  // 1) Start the hardware.
  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "ScrollDial";
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbDevice.begin(deviceConfig);

  // 2) Wire the bridge. The dial feeds the wheel axis; the push switch is a
  //    plain GPIO key mapped to the middle mouse button. Both are inputs
  //    merged into the one mouse the PC sees.
  dial.mapToAxis(esp32keybridge::Axis::Wheel);
  click.addKey(GPIO_NUM_7, esp32keybridge::MouseUsage::Middle,
               /*activeLow=*/true, /*pullUp=*/true);
  bridge.addInput(dial);
  bridge.addInput(click);
  bridge.addOutput(pc);

  // 3) Build and apply the configuration. The axis scale sets scroll speed
  //    and direction: one wheel step per detent here; use a negative value
  //    to reverse, or a larger magnitude for faster scrolling.
  esp32keybridge::ESP32KeyBridgeConfig config;
  config.setAxisScale(esp32keybridge::Axis::Wheel, 1);
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  bridge.update();
  delay(1);
}
