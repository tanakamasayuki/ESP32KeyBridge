# FootSwitch

[English](README.md)

フットスイッチや自作ボタンをキーボードとして PC につなぎたいとき用。手がふさがっている場面のワンアクション入力に使います。

この example は 3 スイッチ構成です:

| ピン | キー | 用途 |
|---|---|---|
| GPIO4 | virtual キー(→ 文字列マクロ) | 定型文(メールアドレス等)を打つ |
| GPIO5 | Consumer PlayPause | メディアペダル(再生/停止) |
| GPIO6 | PageDown | プレゼンのページ送り |

- スイッチは `addKey(pin, key, activeLow, pullUp)` で登録します(極性・プルアップはピンごとに指定)。上限はチップの GPIO 数(`SOC_GPIO_PIN_COUNT`)そのものです。デバウンスはアダプタ内で行います。
- GPIO キーのサンプリングは `update()` 内(= loop レート)です。loop を長時間ブロックするスケッチでは、ブロック中より短い押下を取りこぼします — ペダル・ボタンのような押下の長い入力向けの割り切りです(短いタップを確実に拾いたいマトリクスは専用タスクの `GpioMatrixInputAdapter`。一覧: [ADAPTERS.ja.md](../../../docs/ADAPTERS.ja.md))。
- ペダルはどの種別のキーでも直接押せます。Consumer キーを割り当てればそのままメディアペダルです。
- virtual キーはブリッジ内専用で PC には届きません。事前定義スロット `VirtualUsage::V1`〜`V16`(足りなければ `virtualKey(n)` で 1〜65535 の任意番号)にスケッチ内で名前を付けて使います(この例では `kEmailPedal = VirtualUsage::V1`)。
- 文字は `config.hostLayout`(既定 en_us)で打鍵に展開されます。PC 側のレイアウト設定に合わせてください。

## 応用: momentary layer のペダルを足す

キーボード入力アダプタと併用する場合、ペダルを「踏んでいる間だけ有効なレイヤー」のトリガーにすると、J/K を Down/Up にするような使い方ができます(レイヤーは入力横断で効きます)。ペダルを 1 つ追加し、専用の virtual キーを割り当てます:

```cpp
const esp32keybridge::Key kNavPedal = esp32keybridge::VirtualUsage::V2;

pedals.addKey(GPIO_NUM_7, kNavPedal, /*activeLow=*/true, /*pullUp=*/true);

esp32keybridge::LayerConfig &nav = config.addLayer(kNavPedal);
nav.remap(esp32keybridge::KeyboardUsage::J, esp32keybridge::KeyboardUsage::Down);
nav.remap(esp32keybridge::KeyboardUsage::K, esp32keybridge::KeyboardUsage::Up);
```

## ハードウェア構成(ESP32-S3)

- ESP32-S3 の USB OTG ポートを PC へ挿します(キーボードを含む複合 HID デバイスとして見えます)。
- スイッチは各ピンと GND の間に接続します(閉で押下)。ピンは配線に合わせて変更してください。

## 準備と実行

1. [サンプル入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)で導入条件と必要な機器を確認します。対応するボード・外部ライブラリはルートREADMEを参照します。
2. [FootSwitch.ino](FootSwitch.ino)を開き、実際のボードとポートを選びます。次のincludeで使う依存機能も準備してください。

   `<ESP32KeyBridge.h>`, `<ESP32KeyBridgeGpio.h>`, `<ESP32KeyBridgeEspUsbDevice.h>`, `<EspUsbDevice.h>`

3. 書き込み後は画面／入力など、この例の出力先で確認します。シリアルを使う場合はソースの初期化条件に合わせます。

## 動作の流れ

Foot Switchをキー操作へ割り当てる例です。詳細なAPIとデータの扱いは次の項目で確認します。

以下はソース内で最初に現れるAPIの順です。コールバック登録の位置は、実際の呼び出し順序とは異なります。

1. `usbDevice.begin(...)` — 前提となる機器を準備してから初期化し、結果を返すAPIでは成否を確認します。
2. `bridge.addInput(...)` — 寿命を保った入力Adapterを、意図する割り当て／配列設定で登録します。
3. `bridge.addOutput(...)` — 寿命を保った出力Adapterを登録し、実際のTransportも初期化します。
4. `bridge.applyConfig(...)` — Adapterを登録してから、ルートと変換の設定を構築・適用します。
5. `bridge.update(...)` — 例にある実行場所から定期的に呼び、対象の処理を進めます。

変更する前に確認する定数: `kEmailPedal`。GPIOやチャンネル、容量などは用途に合わせます。

## APIの使い方と注意点

USB／BLE／Classic／UARTの実機側を初期化し、入力・出力アダプタを登録して設定を適用し、bridge.update()を継続します。Bridgeが基板にない無線やUSBの能力を追加するわけではありません。アダプタ、スタック、設定が参照するデータを必要な間保持します。

入力の文字配列解釈、出力の文字配列変換、Usageの置換、文字列注入、Layer選択は別の操作なので、文字とHID Usageが同じ意味だとは考えません。特に入力合成やLayer変更ではPress／Releaseの対応を保ちます。影響のないテキスト窓で確認します。

バーコードの文字化例はキーボードモードのReader用で、Bulk／シリアル形式には別アダプタが必要です。

## 確認と問題の切り分け

Foot Switchをキー操作へ割り当てることを出力から確認します。まず例のままの入力で試し、その後に設定やデータ源を1つずつ変えます。

| 症状 | 最初に確認すること |
|---|---|
| 出力がない | ボード／依存ライブラリ、初期化結果、表示先とシリアル速度 |
| 開始するが途中で止まる | 待機条件、バッファの空き、相手や入力の準備、継続呼び出し |
| 値が不自然・不安定 | 長さと単位、形式、寿命、共有状態、部分的な処理結果 |

共通の考え方は[入門ガイド](../../../docs/GUIDE_EXAMPLES.ja.md)、別の例は[サンプル一覧](../../README.ja.md)へ進んでください。
