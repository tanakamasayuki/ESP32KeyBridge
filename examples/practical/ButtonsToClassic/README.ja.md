# ButtonsToClassic

[English](README.md)

GPIO スイッチ 3 個を Bluetooth Classic（BR/EDR）の keyboard / media controller にします。BLE HID を受け付けない旧世代 PC、ゲーム機、産業機器向けです。相手が BLE HID を使えるなら、対応 SoC が広く省電力な BLE を優先してください。

## ハードウェア

**無印 ESP32 専用**です。ESP32-S3 / C3 / C6 / H2 / P4 には Bluetooth Classic 無線がないため動きません。スイッチを GPIO 25 / 26 / 27 と GND の間につなぎます（内部 pull-up、Low で押下）。

## 構成とペアリング

`EspBleClassicHidOutputAdapter` は BLE 出力と同じ keyboard 6KRO + consumer 1 usage + mouse report を、Classic HID Device として送ります。アダプタを `bluetooth.begin()` より前に構築してください。Host 側の Bluetooth 設定から `KeyBridge Classic` をペアリングします。

Classic では Report Descriptor と device identity 文字列が 1 個の SDP record に入り、合計 214 byte が上限です。このアダプタの 3 profile は既定文字列なら収まりますが、長い `EspBleClassicHidProfileConfig` の文字列を渡すと `begin()` が失敗することがあります。

イベントは `bluetooth.update()` から配送されるため、同じ `loop()` で `bridge.update()` より先に呼びます。

## 準備と実行

1. [サンプル入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)で導入条件と必要な機器を確認します。対応するボード・外部ライブラリはルートREADMEを参照します。
2. [ButtonsToClassic.ino](ButtonsToClassic.ino)を開き、実際のボードとポートを選びます。次のincludeで使う依存機能も準備してください。

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBleClassic.h>`, `<ESP32KeyBridgeGpio.h>`, `<EspBleClassic.h>`

3. 書き込んだらシリアルモニタを115200 baudへ合わせます。起動ログとソースの操作条件を確認します。

## 動作の流れ

ボタンからClassic HIDのキーを送る例です。詳細なAPIとデータの扱いは次の項目で確認します。

以下はソース内で最初に現れるAPIの順です。コールバック登録の位置は、実際の呼び出し順序とは異なります。

1. `bluetooth.begin(...)` — 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
2. `bridge.addInput(...)` — 寿命を保った入力Adapterを、意図する割り当て／配列設定で登録します。
3. `bridge.addOutput(...)` — 寿命を保った出力Adapterを登録し、実際のTransportも初期化します。
4. `bridge.applyConfig(...)` — Adapterを登録してから、ルートと変換の設定を構築・適用します。
5. `bluetooth.update(...)` — 例にある実行場所から定期的に呼び、対象の処理を進めます。

## APIの使い方と注意点

USB／BLE／Classic／UARTの実機側を初期化し、入力・出力アダプタを登録して設定を適用し、bridge.update()を継続します。Bridgeが基板にない無線やUSBの能力を追加するわけではありません。アダプタ、スタック、設定が参照するデータを必要な間保持します。

入力の文字配列解釈、出力の文字配列変換、Usageの置換、文字列注入、Layer選択は別の操作なので、文字とHID Usageが同じ意味だとは考えません。特に入力合成やLayer変更ではPress／Releaseの対応を保ちます。影響のないテキスト窓で確認します。

バーコードの文字化例はキーボードモードのReader用で、Bulk／シリアル形式には別アダプタが必要です。

## 確認と問題の切り分け

ボタンからClassic HIDのキーを送ることを出力から確認します。まず例のままの入力で試し、その後に設定やデータ源を1つずつ変えます。

| 症状 | 最初に確認すること |
|---|---|
| 出力がない | ボード／依存ライブラリ、初期化結果、表示先とシリアル速度 |
| 開始するが途中で止まる | 待機条件、バッファの空き、相手や入力の準備、継続呼び出し |
| 値が不自然・不安定 | 長さと単位、形式、寿命、共有状態、部分的な処理結果 |

共通の考え方は[入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)、別の例は[サンプル一覧](../../README.ja.md)へ進んでください。
