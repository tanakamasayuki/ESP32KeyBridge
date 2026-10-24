# ClassicKeyboardToBle

[English](README.md)

Bluetooth Classic HID だけを話す古いキーボードを、BLE HID Host から使えるように変換します。Classic keyboard/mouse を `EspBleClassicHidHost*InputAdapter` で読み、既存の `EspBleHidOutputAdapter` へ渡します。

## 制約

- **無印 ESP32 専用**です。Classic 無線を持つ ESP32 SoC は無印だけです。
- `keyboardAddress` を対象の Bluetooth address に書き換えてください。Classic は BLE の service advertisement を scan して選ぶ方式ではありません。address は EspBle の `Classic/Inquiry` example で調べられます。
- Classic HID Host は 1 接続です。keyboard と mouse が同じ複合 device なら両方を取得できます。
- EspBle 1.3.0 の Classic Host が標準復号するのは keyboard / mouse です。consumer / gamepad report は raw callback には届きますが、このアダプタの入力にはなりません。
- BLE と Classic を同時に動かす dual-host mode は EspBle では実験扱いです。旧機器変換のように両方が本当に必要な場合だけ使ってください。
- 2 つの host stack を含むため flash を多く使います。arduino-esp32 3.3.11 の既定 partition ではこの example だけで app 領域の約 97% です。機能を追加する製品では app の大きい partition scheme を選んでください。

Classic 側には BLE の `setAutoReconnect()` / `setAutoRediscover()` 相当がありません。切断後の再接続方針（再度 `connect(address)` する時機）は製品側で決めます。この最小例は起動時に 1 回だけ接続します。

## 準備と実行

1. [サンプル入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)で導入条件と必要な機器を確認します。対応するボード・外部ライブラリはルートREADMEを参照します。
2. [ClassicKeyboardToBle.ino](ClassicKeyboardToBle.ino)を開き、実際のボードとポートを選びます。次のincludeで使う依存機能も準備してください。

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspBle.h>`, `<ESP32KeyBridgeEspBleClassic.h>`, `<EspBle.h>`, `<EspBleClassic.h>`

3. 書き込んだらシリアルモニタを115200 baudへ合わせます。起動ログとソースの操作条件を確認します。

## 動作の流れ

Classicキーボードの入力をBLE出力へ渡す例です。詳細なAPIとデータの扱いは次の項目で確認します。

以下はソース内で最初に現れるAPIの順です。コールバック登録の位置は、実際の呼び出し順序とは異なります。

1. `ble.begin(...)` — 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
2. `ble.advertising().start(...)` — 設定した入口から処理を開始します。実行中はコンテキストとオブジェクトの寿命を保ちます。
3. `bridge.addInput(...)` — 寿命を保った入力Adapterを、意図する割り当て／配列設定で登録します。
4. `bridge.addOutput(...)` — 寿命を保った出力Adapterを登録し、実際のTransportも初期化します。
5. `bridge.applyConfig(...)` — Adapterを登録してから、ルートと変換の設定を構築・適用します。
6. `bluetooth.update(...)` — 例にある実行場所から定期的に呼び、対象の処理を進めます。

## APIの使い方と注意点

USB／BLE／Classic／UARTの実機側を初期化し、入力・出力アダプタを登録して設定を適用し、bridge.update()を継続します。Bridgeが基板にない無線やUSBの能力を追加するわけではありません。アダプタ、スタック、設定が参照するデータを必要な間保持します。

入力の文字配列解釈、出力の文字配列変換、Usageの置換、文字列注入、Layer選択は別の操作なので、文字とHID Usageが同じ意味だとは考えません。特に入力合成やLayer変更ではPress／Releaseの対応を保ちます。影響のないテキスト窓で確認します。

バーコードの文字化例はキーボードモードのReader用で、Bulk／シリアル形式には別アダプタが必要です。

## 確認と問題の切り分け

Classicキーボードの入力をBLE出力へ渡すことを出力から確認します。まず例のままの入力で試し、その後に設定やデータ源を1つずつ変えます。

| 症状 | 最初に確認すること |
|---|---|
| 出力がない | ボード／依存ライブラリ、初期化結果、表示先とシリアル速度 |
| 開始するが途中で止まる | 待機条件、バッファの空き、相手や入力の準備、継続呼び出し |
| 値が不自然・不安定 | 長さと単位、形式、寿命、共有状態、部分的な処理結果 |

共通の考え方は[入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)、別の例は[サンプル一覧](../../README.ja.md)へ進んでください。
