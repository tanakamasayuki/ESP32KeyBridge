# UsbKeyboardToBle

[English](README.md)

有線 USB キーボードを無線化します。キーボードは ESP32 に挿し、PC / タブレット / スマートフォンからは **Bluetooth キーボード**に見えます。USB ポートに空きがないマシンや、そもそも USB のないタブレットで、好きなキーボードをそのまま使えます。

- キーボードは USB Host 入力アダプタで読み、結果を BLE HID 出力アダプタ(`EspBleHidOutputAdapter`)から HID over GATT の keyboard + consumer + mouse として出します。
- 途中でできる変換はすべてそのまま使えます(リマップ、無効化、モーメンタリレイヤー、テキストマクロ、レイアウト変換)。このスケッチでは CapsLock 長押しのナビゲーションレイヤーを足しています。無線キーボードはマウスのない場所で使うことが多いためです。
- lock 状態は Bluetooth ホストが正本です。ホストの LED output report を受け取り、bridge が USB キーボードの LED へ転送します。キーボードで Caps Lock を押したときの LED は推測ではなくホストに追従します。

## USB ポートは 1 つで足りる

PC 側が USB ではなく Bluetooth なので、USB を使うのはキーボード側だけです。したがって USB が 1 つのチップで足ります — USB 対 USB の example(`SwapCtrlCapsLock`、`NavLayer` など)が要求する ESP32-P4 ではなく、**ESP32-S3** で動きます。

## ハードウェア構成(ESP32-S3)

- キーボードを ESP32-S3 のネイティブ USB ポートに挿します(USB Host として読みます)。キーボードへのバス電源供給が必要なので、USB-A ホストコネクタ付きのボードか、USB-OTG ケーブル + 外部 5V を使います。
- ボード自体は UART ポートまたはバッテリから給電します。UART0 のシリアルコンソールに BLE の状態が出ます。

## ペアリング

`KeyBridge Keyboard` という名前でアドバタイズします。ホストの Bluetooth 設定から一度ペアリングすれば、ボンディングで以後も繋がります。切断後は再アドバタイズするので、ホスト側から戻ってこられます。

## ble.update() と bridge.update()

EspBle は `ble.update()` を呼んだコンテキストからコールバックを配送します。したがって `bridge.update()` と同じ `loop()` に置き、届いたばかりの report を同じサイクルに含めるために **先に** 呼びます:

```cpp
void loop() { ble.update(); bridge.update(); delay(1); }
```

## 準備と実行

1. [サンプル入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)で導入条件と必要な機器を確認します。対応するボード・外部ライブラリはルートREADMEを参照します。
2. [UsbKeyboardToBle.ino](UsbKeyboardToBle.ino)を開き、実際のボードとポートを選びます。次のincludeで使う依存機能も準備してください。

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBle.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<EspBle.h>`, `<EspUsbHost.h>`

3. 書き込んだらシリアルモニタを115200 baudへ合わせます。起動ログとソースの操作条件を確認します。

## 動作の流れ

USBキーボードをBLE出力へ渡す例です。詳細なAPIとデータの扱いは次の項目で確認します。

以下はソース内で最初に現れるAPIの順です。コールバック登録の位置は、実際の呼び出し順序とは異なります。

1. `usbHost.begin(...)` — 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
2. `ble.advertising().start(...)` — 設定した入口から処理を開始します。実行中はコンテキストとオブジェクトの寿命を保ちます。
3. `bridge.addInput(...)` — 寿命を保った入力Adapterを、意図する割り当て／配列設定で登録します。
4. `bridge.addOutput(...)` — 寿命を保った出力Adapterを登録し、実際のTransportも初期化します。
5. `bridge.applyConfig(...)` — Adapterを登録してから、ルートと変換の設定を構築・適用します。
6. `ble.update(...)` — 例にある実行場所から定期的に呼び、対象の処理を進めます。

## APIの使い方と注意点

USB／BLE／Classic／UARTの実機側を初期化し、入力・出力アダプタを登録して設定を適用し、bridge.update()を継続します。Bridgeが基板にない無線やUSBの能力を追加するわけではありません。アダプタ、スタック、設定が参照するデータを必要な間保持します。

入力の文字配列解釈、出力の文字配列変換、Usageの置換、文字列注入、Layer選択は別の操作なので、文字とHID Usageが同じ意味だとは考えません。特に入力合成やLayer変更ではPress／Releaseの対応を保ちます。影響のないテキスト窓で確認します。

バーコードの文字化例はキーボードモードのReader用で、Bulk／シリアル形式には別アダプタが必要です。

## 確認と問題の切り分け

USBキーボードをBLE出力へ渡すことを出力から確認します。まず例のままの入力で試し、その後に設定やデータ源を1つずつ変えます。

| 症状 | 最初に確認すること |
|---|---|
| 出力がない | ボード／依存ライブラリ、初期化結果、表示先とシリアル速度 |
| 開始するが途中で止まる | 待機条件、バッファの空き、相手や入力の準備、継続呼び出し |
| 値が不自然・不安定 | 長さと単位、形式、寿命、共有状態、部分的な処理結果 |

共通の考え方は[入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)、別の例は[サンプル一覧](../../README.ja.md)へ進んでください。
