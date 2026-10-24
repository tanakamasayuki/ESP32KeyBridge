// en: Turn rotary input into volume controls
// ja: 回転入力を音量操作へ変換する
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeGpio.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbDevice.h>

EspUsbDevice usbDevice; // PC side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::RotaryEncoderInputAdapter knob(/*pinA=*/GPIO_NUM_5, /*pinB=*/GPIO_NUM_6);
esp32keybridge::GpioKeyInputAdapter button;
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

void setup()
{
  // 1) Start the hardware.
  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "VolumeKnob";
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbDevice.begin(deviceConfig);

  // 2) Describe the knob and wire the bridge. Each detent taps the mapped
  //    key once; the encoder's push switch is a plain GPIO key.
  knob.mapToKeys(/*clockwise=*/esp32keybridge::ConsumerUsage::VolumeIncrement,
                 /*counterClockwise=*/esp32keybridge::ConsumerUsage::VolumeDecrement);
  button.addKey(GPIO_NUM_7, esp32keybridge::ConsumerUsage::Mute,
                /*activeLow=*/true, /*pullUp=*/true);
  bridge.addInput(knob);
  bridge.addInput(button);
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
