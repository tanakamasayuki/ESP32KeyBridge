// en: Swap Ctrl and Caps Lock usages
// ja: CtrlとCaps LockのUsageを交換する
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspUsbHost.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbHost.h>
#include <EspUsbDevice.h>

// Used only by the commented-out FS PHY swap below.
#include "hal/usb_wrap_ll.h"
#include "soc/usb_wrap_struct.h"

EspUsbHost usbHost;     // real keyboard side (FS)
EspUsbDevice usbDevice; // PC side (HS)

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspUsbHostKeyboardInputAdapter keyboard(usbHost);
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

void setup()
{
  // If your board has no FS OTG port (GPIO26/27) and the keyboard must go
  // into the CDC-side port (GPIO24/25), uncomment the next line. It swaps
  // the CDC/OTG mapping of the FS PHY and must run before any USB
  // initialization. Example: on the M5Stack Tab5 the Type-C port is
  // labeled OTG but is actually FS CDC, so it needs this swap. Check the
  // actual wiring of your board, not just the labels.
  // usb_wrap_ll_phy_select(&USB_WRAP, 0);

  // 1) Start the hardware. The USB Device is fixed to the HS port, so the
  //    host explicitly takes the FS side.
  EspUsbHostConfig hostConfig;
  hostConfig.port = ESP_USB_HOST_PORT_FULL_SPEED;
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbHost.begin(hostConfig);

  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "SwapCtrlCapsLock";
  usbDevice.begin(deviceConfig);

  // 2) Wire the bridge.
  bridge.addInput(keyboard);
  bridge.addOutput(pc);

  // 3) Build and apply the configuration. A single-step remap never
  //    chains, so two entries swap the keys.
  esp32keybridge::ESP32KeyBridgeConfig config;
  config.global.remap(esp32keybridge::KeyboardUsage::CapsLock,
                      esp32keybridge::KeyboardUsage::LeftCtrl);
  config.global.remap(esp32keybridge::KeyboardUsage::LeftCtrl,
                      esp32keybridge::KeyboardUsage::CapsLock);
  // en: Build/apply the registered routes and transformations after adapters have been registered.
  // ja: Adapterを登録してから、ルートと変換の設定を構築・適用します。
  bridge.applyConfig(config);
}

void loop()
{
  bridge.update();
  delay(1);
}
