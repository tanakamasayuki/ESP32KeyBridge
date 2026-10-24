// en: Inject Serial text into keyboard output
// ja: シリアルの文字列をキーボード出力へ注入する
#include <ESP32KeyBridge.h>
#include <ESP32KeyBridgeEspUsbDevice.h>
#include <EspUsbDevice.h>

EspUsbDevice usbDevice; // PC side

esp32keybridge::ESP32KeyBridge bridge;
esp32keybridge::EspUsbDeviceHidOutputAdapter pc(usbDevice);

// Characters are typed as soon as they arrive; only an incomplete UTF-8
// sequence waits for its remaining bytes.
char pending[8];
size_t pendingLength = 0;

size_t utf8SequenceLength(uint8_t lead)
{
  if ((lead & 0xe0) == 0xc0)
  {
    return 2;
  }
  if ((lead & 0xf0) == 0xe0)
  {
    return 3;
  }
  if ((lead & 0xf8) == 0xf0)
  {
    return 4;
  }
  return 1; // ASCII (invalid leads pass through and are dropped + counted)
}

void setup()
{
  Serial.begin(115200);

  // 1) Start the hardware.
  EspUsbDeviceConfig deviceConfig;
  deviceConfig.product = "SerialTextTyper";
  // en: Initialize this component after its prerequisites; inspect the returned status where provided.
  // ja: 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
  usbDevice.begin(deviceConfig);

  // 2) Wire the bridge. Characters are expanded into keystrokes with
  //    config.hostLayout (en_us by default; see README.ja.md to match a
  //    differently configured PC).
  bridge.addOutput(pc);
}

void loop()
{
  // Feed each completed UTF-8 sequence straight into the text stream.
  // Control characters use the standard table ('\n' becomes Enter);
  // characters the host layout cannot type are skipped and counted
  // (textEncodeFailCount()).
  //
  // Backpressure instead of a timeout: typing is much slower than 115200
  // baud, so when the text queue has no room left we stop reading and let
  // the bytes wait in the UART RX buffer. Nothing blocks, nothing is lost.
  while (Serial.available() > 0 && bridge.typeAvailable() > 0)
  {
    pending[pendingLength++] = (char)Serial.read();
    if (pendingLength >= utf8SequenceLength(static_cast<uint8_t>(pending[0])))
    {
      pending[pendingLength] = '\0';
      bridge.typeText(pending);
      pendingLength = 0;
    }
  }

  // The typing engine emits one phase per update, so the loop period sets
  // the typing pace (~1ms per phase here).
  bridge.update();
  delay(1);
}
