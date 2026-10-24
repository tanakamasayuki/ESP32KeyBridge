// en: Map a foot switch to a key action
// ja: Foot Switchをキー操作へ割り当てる
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeGpio.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbDevice.h>

EspUsbDevice usbDevice; // PC side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::GpioKeyInputAdapter pedals;
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

// Virtual keys exist only inside the bridge (never sent to the PC) and
// carry no meaning of their own: alias a predefined slot (VirtualUsage::V1
// .. V16, or virtualKey(n) for any number) with a name. Here it links the
// first pedal to the text macro below.
const esp32keybridge::Key kEmailPedal = esp32keybridge::VirtualUsage::V1;

void setup()
{
  // 1) Start the hardware.
  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "FootSwitch";
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbDevice.begin(deviceConfig);

  // 2) Describe the switches and wire the bridge: addKey(pin, key,
  //    activeLow, pullUp), pins adjusted to your wiring. A pedal can press
  //    any key kind directly - a consumer key makes it a media pedal.
  pedals.addKey(GPIO_NUM_4, kEmailPedal, /*activeLow=*/true, /*pullUp=*/true);
  pedals.addKey(GPIO_NUM_5, esp32keybridge::ConsumerUsage::PlayPause,
                /*activeLow=*/true, /*pullUp=*/true);
  pedals.addKey(GPIO_NUM_6, esp32keybridge::KeyboardUsage::PageDown,
                /*activeLow=*/true, /*pullUp=*/true);
  bridge.addInput(pedals);
  bridge.addOutput(pc);

  // 3) Build and apply the configuration. Stepping on the first pedal
  //    types this text (the virtual key is consumed as the trigger).
  //    Characters are expanded into keystrokes with config.hostLayout
  //    (en_us by default); set it to match the PC's layout setting.
  esp32keybridge::ESP32KeyBridgeConfig config;
  config.textMacro(kEmailPedal, "user@example.com");
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  bridge.update();
  delay(1);
}
