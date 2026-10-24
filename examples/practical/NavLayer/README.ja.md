# NavLayer

[English](README.md)

どんな USB キーボードにも「押している間だけのナビレイヤー」を足したいとき用。**CapsLock を押している間だけ H/J/K/L が矢印キー**(U/O が Home/End)になります。ノート PC の Fn レイヤーや vim の矢印と同じ感覚で、PC には何もインストールしません。

- **レイヤーの仕組み**: CapsLock を仮想キー(`VirtualUsage::V1`)に remap し、その仮想キーで有効になるレイヤーを 1 枚用意します。レイヤーが有効な間だけ `layer.remap()` の差し替えが効き、登録の無いキーはそのまま通るので、CapsLock を押しながらでも普通のタイピングはできます。
- **押下時に確定**: キーは押した瞬間に「何になるか」が決まり、離すまで保持されます。先に CapsLock(トリガ)を離しても、押しっぱなしの矢印はそのまま(スタックしません)。
- CapsLock は**レイヤー(Fn)キー専用**になり、PC には届きません(Caps トグルも無くなります)。CapsLock を残したい場合は、スケッチのトリガキーを別のキーに変えてください。
- レイヤーは複数枚(`MaxLayers` まで)登録でき、トリガを別の仮想キーにすれば重ねられます。

## カスタマイズ

`config.addLayer(...)` に続けて `nav.remap(元キー, 差し替え先)` を足すだけです。差し替え先はキー種別をまたげます(例: レイヤー中の数字段をメディアキーに):

```cpp
nav.remap(esp32keybridge::KeyboardUsage::Digit1,
          esp32keybridge::ConsumerUsage::VolumeDecrement);
```

## ハードウェア構成(ESP32-P4)

USB を 2 系統(Host + Device)使うため ESP32-P4 が必要です(ESP32-S3 など USB 1 系統のチップ単体では動きません)。

- **USB Device = HS ポート**: PC へ挿します。
- **USB Host = FS ポート**: キーボードを挿します。

P4 の USB ポートの詳細(どのコネクタがどのピンに配線されているか、FS PHY のスワップが必要な場合、M5Stack Tab5 の事例など)は [../SwapCtrlCapsLock/README.ja.md](../SwapCtrlCapsLock/README.ja.md) が基準です。本 example も同じ配線に従います。

## 準備と実行

1. [サンプル入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)で導入条件と必要な機器を確認します。対応するボード・外部ライブラリはルートREADMEを参照します。
2. [NavLayer.ino](NavLayer.ino)を開き、実際のボードとポートを選びます。次のincludeで使う依存機能も準備してください。

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeEspUsbHost.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbHost.h>`, `<EspUsbDevice.h>`

3. 書き込み後は画面／入力など、この例の出力先で確認します。シリアルを使う場合はソースの初期化条件に合わせます。

## 動作の流れ

移動用のキー Layerへ切り替える例です。詳細なAPIとデータの扱いは次の項目で確認します。

以下はソース内で最初に現れるAPIの順です。コールバック登録の位置は、実際の呼び出し順序とは異なります。

1. `usbHost.begin(...)` — 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
2. `bridge.addInput(...)` — 寿命を保った入力Adapterを、意図する割り当て／配列設定で登録します。
3. `bridge.addOutput(...)` — 寿命を保った出力Adapterを登録し、実際のTransportも初期化します。
4. `bridge.applyConfig(...)` — Adapterを登録してから、ルートと変換の設定を構築・適用します。
5. `bridge.update(...)` — 例にある実行場所から定期的に呼び、対象の処理を進めます。

## APIの使い方と注意点

USB／BLE／Classic／UARTの実機側を初期化し、入力・出力アダプタを登録して設定を適用し、bridge.update()を継続します。Bridgeが基板にない無線やUSBの能力を追加するわけではありません。アダプタ、スタック、設定が参照するデータを必要な間保持します。

入力の文字配列解釈、出力の文字配列変換、Usageの置換、文字列注入、Layer選択は別の操作なので、文字とHID Usageが同じ意味だとは考えません。特に入力合成やLayer変更ではPress／Releaseの対応を保ちます。影響のないテキスト窓で確認します。

バーコードの文字化例はキーボードモードのReader用で、Bulk／シリアル形式には別アダプタが必要です。

## 確認と問題の切り分け

移動用のキー Layerへ切り替えることを出力から確認します。まず例のままの入力で試し、その後に設定やデータ源を1つずつ変えます。

| 症状 | 最初に確認すること |
|---|---|
| 出力がない | ボード／依存ライブラリ、初期化結果、表示先とシリアル速度 |
| 開始するが途中で止まる | 待機条件、バッファの空き、相手や入力の準備、継続呼び出し |
| 値が不自然・不安定 | 長さと単位、形式、寿命、共有状態、部分的な処理結果 |

共通の考え方は[入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)、別の例は[サンプル一覧](../../README.ja.md)へ進んでください。
