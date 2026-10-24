# BleKeyboardToUsb

[English](README.md)

逆方向です。**Bluetooth キーボードとペアリングできない機器で Bluetooth キーボードを使う**ためのもの。BIOS/UEFI 画面、KVM 切替器、計測器、ゲーム機、古い PC など。ESP32 が Bluetooth ホストとして BLE キーボードに接続し、PC からは普通の有線 USB キーボードに見えます。ドライバ不要、PC 側のペアリングも不要です。

- キーボードは `EspBleHidHostKeyboardInputAdapter`(HID over GATT central)で読み、USB Device HID 出力アダプタから PC へ流します。
- BLE マウスも `EspBleHidHostMouseInputAdapter` で拾えます。ボタンはマウスボタン、移動とホイールは相対軸になり、PC には普通の USB マウスとしても見えます。キーボード + マウス一体型なら 1 接続で両方流れます。
- lock 状態は逆向きに流れます。PC の Caps/Num/Scroll LED report が正本で、入力アダプタ経由で BLE キーボードの LED まで届きます。USB Host 側と違い、BLE 経路では JIS かな LED も転送できます。

## USB ポートは 1 つで足りる

キーボード側が USB ではなく Bluetooth なので、USB を使うのは PC 側だけです。USB が 1 つの **ESP32-S3** で足ります。

## ハードウェア構成(ESP32-S3)

- ESP32-S3 のネイティブ USB ポートを PC に挿します(USB HID デバイスとして列挙されます)。
- UART0 のシリアルコンソールに接続状態が出ます。

## ペアリング

キーボードをペアリングモードにしてボードをリセットします。HID サービス(`0x1812`)をアドバタイズする最初の接続可能デバイスへ接続し、ペアリングとボンディングを行います。以後は `setAutoReconnect(true)` と `setAutoRediscover(true)` が自動で復帰させます。

接続の手順はあえてスケッチ側に残しています(アダプタは HID report を消費するだけ)。近くに複数のキーボードがある場合は、`onResult` を「最初に見つかった HID デバイス」ではなく名前やアドレスで絞り込んでください。

## ble.update() と bridge.update()

EspBle は `ble.update()` を呼んだコンテキストからコールバックを配送します。したがって `bridge.update()` と同じ `loop()` に置き、届いたばかりの report を同じサイクルに含めるために **先に** 呼びます:

```cpp
void loop() { ble.update(); bridge.update(); delay(1); }
```

## 準備と実行

1. [サンプル入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)で導入条件と必要な機器を確認します。対応するボード・外部ライブラリはルートREADMEを参照します。
2. [BleKeyboardToUsb.ino](BleKeyboardToUsb.ino)を開き、実際のボードとポートを選びます。次のincludeで使う依存機能も準備してください。

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBle.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspBle.h>`, `<EspUsbDevice.h>`

3. 書き込んだらシリアルモニタを115200 baudへ合わせます。起動ログとソースの操作条件を確認します。

## 動作の流れ

BLEキーボードをUSB Device出力へ渡す例です。詳細なAPIとデータの扱いは次の項目で確認します。

以下はソース内で最初に現れるAPIの順です。コールバック登録の位置は、実際の呼び出し順序とは異なります。

1. `usbDevice.begin(...)` — 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
2. `ble.scanner().start(...)` — 設定した入口から処理を開始します。実行中はコンテキストとオブジェクトの寿命を保ちます。
3. `bridge.addInput(...)` — 寿命を保った入力Adapterを、意図する割り当て／配列設定で登録します。
4. `bridge.addOutput(...)` — 寿命を保った出力Adapterを登録し、実際のTransportも初期化します。
5. `bridge.applyConfig(...)` — Adapterを登録してから、ルートと変換の設定を構築・適用します。
6. `ble.update(...)` — 例にある実行場所から定期的に呼び、対象の処理を進めます。

## APIの使い方と注意点

USB／BLE／Classic／UARTの実機側を初期化し、入力・出力アダプタを登録して設定を適用し、bridge.update()を継続します。Bridgeが基板にない無線やUSBの能力を追加するわけではありません。アダプタ、スタック、設定が参照するデータを必要な間保持します。

入力の文字配列解釈、出力の文字配列変換、Usageの置換、文字列注入、Layer選択は別の操作なので、文字とHID Usageが同じ意味だとは考えません。特に入力合成やLayer変更ではPress／Releaseの対応を保ちます。影響のないテキスト窓で確認します。

バーコードの文字化例はキーボードモードのReader用で、Bulk／シリアル形式には別アダプタが必要です。

## 確認と問題の切り分け

BLEキーボードをUSB Device出力へ渡すことを出力から確認します。まず例のままの入力で試し、その後に設定やデータ源を1つずつ変えます。

| 症状 | 最初に確認すること |
|---|---|
| 出力がない | ボード／依存ライブラリ、初期化結果、表示先とシリアル速度 |
| 開始するが途中で止まる | 待機条件、バッファの空き、相手や入力の準備、継続呼び出し |
| 値が不自然・不安定 | 長さと単位、形式、寿命、共有状態、部分的な処理結果 |

共通の考え方は[入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)、別の例は[サンプル一覧](../../README.ja.md)へ進んでください。
