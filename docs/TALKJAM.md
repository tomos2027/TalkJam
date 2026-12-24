# TalkJam ドキュメント

TalkJam は、M5AtomS3 と Atomic Echo Base を使った IchigoJam BASIC 互換機向けの
音声発話ビルドです。IJM5Stack の BASIC に `TALK` コマンドを追加し、
[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano) でオフライン音声合成を行います。

> 関連ドキュメント: メイン [README.md](../README.md)（TalkJam・M5Stack Core2 版） ／
> M5AtomS3 版 [README_TALKJAM.md](../README_TALKJAM.md) ／
> ベースプロジェクト（IJM5Stack 全機能）[README_IJM5STACK.md](../README_IJM5STACK.md)

## 1. 特徴

- IchigoJam BASIC から `TALK "..."` で発話
- 半角カナ（JIS X 0201 `0xA1`〜`0xDF`）と ASCII ローマ字に対応
- ローマ字からカナへの変換、濁点・拗音・促音・撥音・長音に対応
- ローマ字として解釈できない英字列は、そのまま Koyori に渡して英語読みへフォールバック
- 引数なしの `TALK` で直前の成功発話を再実行
- `TALK 1`〜`TALK 7` の内蔵サンプル
- `TALK 0` で音声利用条件を USB シリアルへ表示
- 発話は同期・ブロッキング。USB シリアルから `ESC` で中断可能
- 発話中は内蔵 LED を点灯
- `BEEP` / `PLAY` は M5.Speaker を共有し、`TALK` 開始時に既存の音を停止
- 音声利用条件を起動時に USB シリアルへ表示

## 2. 対象ハードウェア

| 項目 | 内容 |
| --- | --- |
| マイコン | M5AtomS3（ESP32-S3, 8MB Flash, PSRAMなし） |
| 音声ボード | Atomic Echo Base（ES8311） |
| I2S BCK | GPIO8 |
| I2S WS / LRCK | GPIO6 |
| I2S DOUT | GPIO5 |
| I2S MIC DIN | GPIO7 |
| コーデック制御 I2C | GPIO38 / GPIO39（M5Unified が一時使用） |
| GPIO I2C（Grove） | SDA=GPIO2 / SCL=GPIO1 |

`M5Unified` の設定で次を指定しています。

```cpp
cfg.external_speaker.atomic_echo = true;
cfg.internal_mic = false;
```

音声出力は `M5.Speaker`（M5Unified）を使用し、`M5.Speaker.begin()` はセットアップ時に
呼び出します。PSRAM は使用しません。

## 3. ビルド

必要なもの:

- PlatformIO CLI
- インターネット接続（初回のプラットフォーム・ライブラリ取得用）
- `ijm5stack/platformio.ini` の `atoms3_talk` 環境

```bash
cd ijm5stack
pio run -e atoms3_talk
```

ビルド設定の要点:

| 設定 | 値 |
| --- | --- |
| Platform | pioarduino `55.03.312-1`（arduino-esp32 3.x / IDF5） |
| Board | `m5stack-atoms3` |
| Framework | Arduino |
| Partition | `default_8MB.csv` |
| Flash | 8MB |
| M5Unified | `0.3.0` 固定 |
| M5GFX | `0.3.0` 固定 |
| Koyori | `ijm5stack/lib/KoyoriNano` を同梱 |

主なビルドフラグ:

```text
-DC99
-DARDUINO_m5stack_atoms3
-DIJ_HAS_TTS
-DIJ_DISABLE_BLE_KBD
-DKOYORI_ESP_DSP
-DARDUINO_USB_MODE=1
-DARDUINO_USB_CDC_ON_BOOT=1
-DCORE_DEBUG_LEVEL=0
-O3
-ffp-contract=fast
```

`IJ_DISABLE_BLE_KBD` により、arduino-esp32 3.x で NimBLE-Arduino を要求しないよう
BLE キーボード機能をスタブ化しています。

### ビルド成果物

```text
ijm5stack/.pio/build/atoms3_talk/firmware.bin
ijm5stack/.pio/build/atoms3_talk/firmware.factory.bin
```

`firmware.factory.bin` は bootloader・partition table・アプリを統合した書き込み用イメージです。

### 書き込み

シリアルポートが接続されている状態で実行します。

```bash
cd ijm5stack
pio run -e atoms3_talk -t upload
```

ポートを明示する場合:

```bash
pio run -e atoms3_talk -t upload --upload-port /dev/ttyACM0
```

## 4. BASIC での使い方

### 文字列を発話する

```basic
TALK "KONNICHIWA"
TALK "ICHIJAM"
TALK "KONNICHIWA DESU"
TALK "HELLO"
```

- `KONNICHIWA` はローマ字としてカナに変換されます。
- `HELLO` はローマ字として解析できないため、ASCII のまま Koyori に渡され英語読みになります。
- 文字列は IchigoJam の RAM 上にあり、終端は `"` または `\0` です。

### 半角カナを発話する

```basic
TALK "ｺﾝﾆﾁﾜ"
TALK "ｺﾝﾆﾁﾜ ﾃﾞｽ"
```

半角カナは JIS X 0201 の `0xA1`〜`0xDF` を入力します。内部で UTF-8 の
`U+FF61`〜`U+FF9F` に変換し、Koyori 側で濁点・半濁点を正規化します。

全角カナの UTF-8 は IchigoJam の文字列前提と異なるため受け付けません。

### 直前の発話を繰り返す

```basic
TALK "ICHIJAM"
TALK
```

引数なしの `TALK` は、直前に成功した発話を再実行します。

- 文字列発話の場合は、保存した入力バイト列を再変換して発話
- サンプル発話の場合は、同じサンプルを再レンダリング
- `TALK 0` は規約表示のみで、直前の発話状態を変更しない
- 失敗・中断した発話は「直前の成功発話」として保存しない

### 内蔵サンプル

```basic
TALK 1
TALK 2
...
TALK 7
```

`TALK 1`〜`TALK 7` は Koyori に同梱されたサンプル音声を再生します。
サンプルは文字列変換を経由せず、`koyori::example()` と `koyori::render()` を使用します。

### 音声利用条件を表示する

```basic
TALK 0
```

音声利用条件を USB シリアルへ出力します。起動時にも同じ内容を出力します。

### 割り込み

発話中に USB シリアルから `ESC`（`0x1B`）を送ると発話を中断します。
中断時は BASIC のキー入力へ `ESC` を戻すため、`TALK` 終了後に BREAK できます。

発話中に `ESC` 以外のキーを入力した場合は、キーバッファへ戻して発話終了後に処理します。

## 5. 入力変換仕様

変換処理は `ijm5stack/src/talk_text.cpp` にあります。

### 半角カナ

- `0xA1`〜`0xDF` を UTF-8 の `U+FF61`〜`U+FF9F` に変換
- 例: `ｺﾝﾆﾁﾜ` → `ｺﾝﾆﾁﾜ` の UTF-8 表現
- 濁点 `ﾞ`、半濁点 `ﾟ` の結合は Koyori の `reading::decode()` に任せる

### ローマ字

対応する主な表記:

| 種類 | 例 |
| --- | --- |
| 基本 | `KA KI KU KE KO` |
| 特殊 | `SHI CHI TSU FU JI` |
| 拗音 | `KYA KYU KYO`, `SHA SHU SHO`, `CHA CHU CHO` など |
| 濁音・半濁音 | `GA ZA DA BA PA` など |
| 促音 | `KITTE` の `TT` → `ッ`、`MATCHA` の `TCH` → `ッ` |
| 撥音 | `N`（後ろが母音・`Y` 以外）、`N'`、語末の `N` / `M` |
| 撥音の M | `SAMBA` の `M` → `ン` |
| 長音 | `TOU` / `TOO` の `U` / `O`、`-` |
| 小書き | `XTSU` / `LTSU` → `ッ`、`XYA` / `LYA` → `ャ` など |
| 語末 | `ICHIJAM` → `イチジャン` |

英字列は連続した英字・`'`・`-` を 1 語として解析します。解析に成功すればカナへ変換し、
失敗した場合は元の英字列をそのまま出力します。数字、空白、ASCII の記号はそのまま
Koyori に渡します。

例:

```text
KONNICHIWA  -> コンニチワ
ARIGATOU    -> アリガトー
KAN'I       -> カンイ
SHINBUN     -> シンブン
KITTE       -> キッテ
MATCHA      -> マッチャ
SAMBA       -> サンバ
ICHIJAM     -> イチジャン
HELLO       -> HELLO（英語フォールバック）
```

### 長さ制限

| 項目 | 制限 |
| --- | --- |
| 入力文字列（BASIC 文字列） | 1024 バイト |
| 変換後の UTF-8 テキスト | 1024 バイト |
| 1 チャンク | 最大 20 Unicode 文字 |
| チャンク分割の目安 | 句読点・空白付近で 8 文字以上、または 20 文字 |
| Koyori の音素上限 | 64 音素 |

長文は 20 文字前後のチャンクに分割して `koyori::Voice::prepare()` / `play()` を繰り返します。
チャンク間には 100ms の無音を入れます。

## 6. 音声出力と音量

- 出力: `M5.Speaker`（M5Unified）のチャンネル 0
- サンプルレート: 24000Hz、モノラル、16-bit PCM
- バッファ: 4096 サンプル × 3 スロット
- 再生待ち: `M5.Speaker.isPlaying(0) >= 2` の間待機
- 最終ドレイン: 最大 3 秒待機。タイムアウト時は失敗扱い
- 既存音の停止: `ij_sound_tone(0)` と `M5.Speaker.stop(0)` を実行
- 音量: `MJ VOL` と NVS の `vol` を共有。TalkJam の初期値は 60（0〜100）
- 発話開始時に `M5.Speaker.setChannelVolume(0, 255)` と現在音量を設定

`BEEP` / `PLAY` は `IJ_USE_M5_SPEAKER=1` により M5.Speaker 経由で鳴ります。
`TALK` は同期コマンドなので、発話中は BASIC の実行が止まります。

## 7. ピン占有と利用可能な I/O

TalkJam では Atomic Echo Base の I2S と制御 I2C を保護するため、
次の 6 ピンを音声用に予約します。

```text
GPIO5, GPIO6, GPIO7, GPIO8, GPIO38, GPIO39
```

デフォルトの IchigoJam 端子への影響:

| 端子 | デフォルト GPIO | TalkJam での状態 |
| --- | --- | --- |
| OUT1 | G5 | 音声予約のため使用不可 |
| OUT2 | G6 | 音声予約のため使用不可 |
| OUT3 | G7 | 音声予約のため使用不可 |
| OUT4 | G8 | 音声予約のため使用不可 |
| OUT5 | G38 | 音声予約のため使用不可 |
| OUT6 | G39 | 音声予約のため使用不可 |
| PWM | OUT1〜OUT6 と同一 | デフォルトでは使用不可 |
| IN1 | G1 | 利用可能（Grove I2C SCL と共用） |
| IN2 | G2 | 利用可能（Grove I2C SDA と共用） |
| IN3 | G8 | 音声予約のため使用不可 |
| IN4 | G38 | 音声予約のため使用不可 |
| ANA0 | G5 | 音声予約のため使用不可 |
| ANA1 | G6 | 音声予約のため使用不可 |
| ANA2 | G5 | 音声予約のため使用不可 |
| ANA3 | G7 | 音声予約のため使用不可 |
| ANA4 | G8 | 音声予約のため使用不可 |
| ANA5 | G1 | 利用可能（IN1 / I2C SCL と共用） |
| UART TX | G6 | デフォルトでは使用不可 |
| UART RX | G5 | デフォルトでは使用不可 |
| IR | G4 | 利用可能 |
| BTN | G41 | 利用可能 |
| Grove I2C SDA/SCL | G2 / G1 | 利用可能（IN1/2・ANA5 と共用） |

`PIN` コマンドで別の空き GPIO へ再割り当てできる端子もありますが、音声予約ピン自体は
I/O 用に使用できません。また、M5AtomS3 で外部に引き出されている GPIO は限られています。

## 8. 実装構成

```text
IchigoJam_BASIC/
  basic.h              TALK コマンド、引数なし再実行
  tokens_v1.4.h        TOKEN_TALK 追加
  main.c               talk.h の取り込み

ijm5stack/
  ijm5stack.ino          M5Unified 設定、Echo Base 初期化、TALK 初期化、タスクスタック 48KB
  platformio.ini          atoms3_talk ビルド環境
  src/
    board_config.h        AtomS3 TALK / Echo Base 設定
    ij_port.cpp           音声ピン予約、M5.Speaker 音量、LEDC 3.x 互換
    ij_tts.cpp            Koyori 音声合成、M5.Speaker 出力、ESC 中断、再実行
    talk.h                TALK HAL ブリッジ
    talk_text.cpp         半角カナ・ローマ字変換、チャンク分割
    talk_text.h           変換 API
    ij_ble_kbd.cpp        IJ_DISABLE_BLE_KBD 時のスタブ
  lib/
    KoyoriNano/           Koyori-TTS Nano 本体・モデル・ライセンス

console/
  src/talk.h              PC/コンソールビルド用の TALK スタブ

tests/
  talk_text_test.cpp      変換器のホストテスト
```

### 処理の流れ

```text
BASIC `TALK "..."` / `TALK` / `TALK n`
        ↓
command_talk() (IchigoJam_BASIC/basic.h)
        ↓
talk_output() (talk.h)
        ↓
ij_tts_speak() (ijm5stack/src/ij_tts.cpp)
        ├─ 文字列: talkjam::convert() → split_chunks()
        ├─ サンプル: koyori::render(koyori::example())
        └─ 規約表示: voiceNotice を USB シリアルへ出力
        ↓
koyori::Voice::prepare() / play() または koyori::render()
        ↓
PCM 16-bit / 24kHz / mono
        ↓
M5.Speaker（Atomic Echo Base ES8311）
```

### タスクスタック

音声合成中のスタック使用量を考慮し、`IJ_HAS_TTS` ビルドでは `ij_task` のスタックを
49152 バイトに拡張しています。Koyori の `Voice` オブジェクトと PCM バッファは
静的領域に置き、小さいタスクスタック上には配置しません。

## 9. テスト

### 変換器のホストテスト

```bash
g++ -std=c++17 -Wall -Wextra -Iijm5stack/src \
  tests/talk_text_test.cpp ijm5stack/src/talk_text.cpp -o /tmp/talk_text_test
/tmp/talk_text_test
```

テスト内容:

- ローマ字変換（基本、拗音、濁音、促音、撥音、長音、語末 M）
- 半角カナの UTF-8 変換
- 英語フォールバック
- 不正バイト、空文字列、1024 バイト超過
- チャンク分割の最大文字数

### ファームウェアビルド

```bash
/home/honda/.local/bin/pio run -d ijm5stack -e atoms3_talk
```

ビルド確認時点のサイズ:

- RAM: 53.5%（175244 / 327680 bytes）
- Flash: 59.2%（1978843 / 3342336 bytes）

### 実機確認

この環境ではシリアルポートが接続されていなかったため、実機への書き込みと
スピーカー出力の確認は未実施です。実機では次を確認してください。

1. 起動時に USB シリアルへ Koyori のクレジットと利用条件が表示される
2. `TALK "KONNICHIWA"` で音声が出る
3. `TALK "ｺﾝﾆﾁﾜ"` で半角カナが発話される
4. `TALK` で直前の発話が繰り返される
5. `TALK 0` で利用条件が表示される
6. `PLAY` / `BEEP` と `TALK` を切り替えても音声が破綻しない
7. 発話中の `ESC` で中断できる

## 10. ライセンスとクレジット

- 音声合成エンジン: **Koyori-TTS Nano**（開発: yossy）
- 音声モデル・話者: **つくよみちゃん**（© Rei Yumesaki、非公式プロジェクト）
- 同梱ライセンス:
  - `ijm5stack/lib/KoyoriNano/LICENSE`
  - `ijm5stack/lib/KoyoriNano/NOTICE`
  - `ijm5stack/lib/KoyoriNano/NOTICE.md`
  - `ijm5stack/lib/KoyoriNano/models/LICENSE.md`
  - `ijm5stack/lib/KoyoriNano/models/README.md`
  - `ijm5stack/lib/KoyoriNano/THIRD_PARTY_NOTICES.md`

生成音声を動画・音声作品・製品などで公開する場合は、Koyori のクレジット表記・
利用条件に従ってください。禁止事項の全文は `TALK 0` または起動時の USB シリアル出力で
確認できます。

## 11. トラブルシューティング

### `TALK` で「ERR: speaker unavailable」になる

- Atomic Echo Base が M5AtomS3 に正しく接続されているか確認
- M5Unified のスピーカー初期化に失敗していないか USB シリアルを確認
- 電源容量が不足していないか確認

### 音が出ない、または小さい

- `MJ VOL` で音量を確認（初期値 60）
- `TALK 0` で規約表示のみになっていないか確認
- Atomic Echo Base の接続と向きを確認
- `TALK` 実行中は BASIC がブロックされるため、発話完了まで待つ

### 文字化けする / 発話されない

- 文字列が半角カナ（`ｺﾝﾆﾁﾜ` など）か ASCII か確認
- 全角カナの UTF-8 は非対応
- 1024 バイトを超えていないか確認
- 変換できない英字列は英語フォールバックになるため、意図した読みにならない場合がある

### 他の I/O が動かない

- OUT1〜OUT6、PWM、IN3/IN4、UART のデフォルトピン、ANA0〜ANA4 は音声ピンと競合
- `PIN` で空き GPIO へ変更できる場合があるが、音声予約ピンは使用不可

### ビルドで `ledcSetup` / `ledcAttachPin` エラーになる

- TalkJam では Arduino-ESP32 3.x 向けに `ij_ledc_*` 互換ラッパーを使用しています。
- `ijm5stack/src/ij_port.cpp` の互換コードが有効か確認してください。

## 12. 既知の制限

- 実機での音声確認は未実施（ビルドとホストテストのみ確認済み）
- 全角カナの直接入力は非対応（半角カナまたはローマ字を使用）
- ローマ字変換は英語辞書ベースではなく、かな表記を前提とした規則変換
- 未知の英字列は Koyori の英語読みフォールバックに依存
- BLE キーボードは無効化
- Atomic Echo Base 使用中は音声予約ピンと競合する IchigoJam I/O が制限される
- 長文はチャンク分割されるため、句読点や英単語の途中で分割される場合がある
- PSRAM 非搭載のため、メモリ使用量は比較的厳しい。大きなプログラムと併用する場合は注意
