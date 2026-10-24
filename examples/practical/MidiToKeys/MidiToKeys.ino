// en: Map MIDI messages into key actions
// ja: MIDIメッセージをキー操作へ変換する
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspUsbHost.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbHost.h>
#include <EspUsbDevice.h>

EspUsbHost usbHost;     // MIDI controller side (FS)
EspUsbDevice usbDevice; // PC side (HS)

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspUsbHostMidiInputAdapter midi(usbHost);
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
  deviceConfig.product = "MidiToKeys";
  usbDevice.begin(deviceConfig);

  // 2) Map notes to keys, then wire the bridge. Four pads (notes 36-39) send
  //    F13-F16 for app macros; two more send media keys. Adjust the note
  //    numbers to your controller. setChannel(n) would narrow to one MIDI
  //    channel; the default listens to all.
  midi.mapNote(36, esp32keybridge::KeyboardUsage::F13);
  midi.mapNote(37, esp32keybridge::KeyboardUsage::F14);
  midi.mapNote(38, esp32keybridge::KeyboardUsage::F15);
  midi.mapNote(39, esp32keybridge::KeyboardUsage::F16);
  midi.mapNote(40, esp32keybridge::ConsumerUsage::PlayPause);
  midi.mapNote(41, esp32keybridge::ConsumerUsage::Mute);
  bridge.addInput(midi);
  bridge.addOutput(pc);

  // 3) No transform needed: the mapped keys pass straight through.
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
