# TalkJam — IchigoJam BASIC が「話す」音声発話ファームウェア

M5Stack **Core2** / **M5AtomS3** で動く IJM5Stack 版 IchigoJam BASIC 1.4 に、
**[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano) による発話コマンド `TALK`** を追加したプロジェクトです。
[micutil/IJM5Stack](https://github.com/micutil/IJM5Stack)
（IchigoJam BASIC 1.4 互換 ＋ MicJack 内蔵）をベースに、
BASIC プログラムから 1 行で音声発話できるようにしました。
音声合成は **完全オフライン（Wi-Fi 不要）** で動作します。

音声合成エンジンは **[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano)**（開発: yossy）です。
ESP32-S3 などのマイコン単体で動く軽量な日本語音声合成エンジンで、話者は **つくよみちゃん**
（© Rei Yumesaki、本プロジェクトは非公式）の音声モデルを使用しています。
エンジンは `ijm5stack/lib/KoyoriNano/` として同梱しており、ライセンス・利用条件は
本 README 下部の「📄 ライセンス」を参照してください。

> [!TIP]
> **🚀 ブラウザだけで書き込み（Web インストーラ）**: [docs/index.html](docs/index.html) を開き、
> 機種「M5Stack Core2」→ プログラム領域「**TALK 版（音声）**」を選択してください
> （Google Chrome / Microsoft Edge が必要です）。

## 📚 ドキュメント一覧

| ドキュメント | 内容 |
| :--- | :--- |
| **本 README（README.md）** | TalkJam の概要・M5Stack Core2 版の使い方・ライセンス |
| [README_TALKJAM.md](README_TALKJAM.md) | M5AtomS3 ＋ Atomic Echo Base 版のビルド・使い方 |
| [docs/TALKJAM.md](docs/TALKJAM.md) | `TALK` コマンドの詳細仕様（変換ルール・ピン予約・トラブルシューティング） |
| [README_IJM5STACK.md](README_IJM5STACK.md) | ベースプロジェクト IJM5Stack の全機能（全機種ピン対応表・MicJack・変換基板） |
| [SAMPLES.md](SAMPLES.md) / [MJRefer.md](MJRefer.md) | サンプルプログラム集 / MicJack コマンドリファレンス |
| [LICENSE](LICENSE) | ソースコードのライセンス（MIT・詳細は本 README の「📄 ライセンス」） |

## 🎤 対応ハードウェア

| | **M5Stack Core2 版（メイン）** | M5AtomS3 版 |
| :--- | :--- | :--- |
| PlatformIO 環境 | `core2_talk` | `atoms3_talk` |
| 音声出力 | **本体スピーカー**（内蔵 8bit DAC = G25 → NS4168 アンプ） | Atomic Echo Base（16bit I2S / ES8311） |
| 追加配線 | **不要** | Echo Base を背面に装着 |
| 音声予約ピン | GPIO 25 のみ（`OUT2` / `ANA5` は自動保護） | GPIO 5, 6, 7, 8, 38, 39 |
| 品質メモ | 8bit DAC のため高域ノイズはやや多め（`MJ VOL` で調整） | 16bit I2S で高音質 |

両版とも `TALK` コマンドの仕様は同一です。atoms3 版の詳細は [README_TALKJAM.md](README_TALKJAM.md)、
共通の詳細仕様は [docs/TALKJAM.md](docs/TALKJAM.md) を参照してください。

## 💬 TALK の使い方

```basic
TALK "KONNICHIWA"       ' ローマ字
TALK "ICHIJAM"          ' イチジャン
TALK "HELLO"            ' ローマ字として解釈できない英字は英語フォールバック
TALK "ｺﾝﾆﾁﾜ"           ' 半角カナ（JIS X 0201 0xA1-0xDF）
TALK "ｺﾝﾆﾁﾜ ﾃﾞｽ"       ' 半角カナ＋空白
TALK                     ' 直前の成功発話を再実行
TALK 1                   ' 内蔵サンプル 1〜7
TALK 0                   ' 音声利用条件を USB シリアルへ表示
```

- `TALK` は発話完了まで BASIC をブロックします
- 発話中に USB シリアルから `ESC`（0x1B）を送ると中断します
- 文字列入力は半角カナと ASCII ローマ字に対応します（全角カナの UTF-8 は受け付けません）
- 変換後のテキストは 1024 バイトまで。長文は 20 文字前後のチャンクに分割して発話します

変換ルールなどの詳細は [docs/TALKJAM.md](docs/TALKJAM.md) を参照してください。

## 🗣️ 音声合成エンジン — Koyori-TTS Nano

- **[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano)**（開発: yossy）:
  ESP32-S3 などのマイコン単体で動く軽量な日本語音声合成エンジン。ネット接続なしで
  音声を合成できます（ブラウザでも試せます）。本リポジトリには
  `ijm5stack/lib/KoyoriNano/` として同梱しています。
- **話者: つくよみちゃん**（© Rei Yumesaki）:
  音声モデル「つくよみちゃんモデル」を使用しています
  （[つくよみちゃんコーパス](https://tyc.rei-yumesaki.net/material/corpus/)。
  本プロジェクトは非公式です）。
- ライセンス・利用条件の詳細は本 README 下部の「📄 ライセンス」および
  `ijm5stack/lib/KoyoriNano/` 内の各ライセンス文書を参照してください。

## 🖥️ M5Stack Core2 版の詳細

### ハードウェア

| 項目 | 内容 |
| :--- | :--- |
| マイコン | M5Stack Core2（ESP32-D0WDQ6-V3, 16MB Flash, PSRAM 8MB） |
| 音声出力 | **本体スピーカー**（NS4168 アンプ、入力は ESP32 内蔵 8bit DAC = GPIO 25） |
| コンソール | USB-C（USB-UART）`115200bps` |
| 追加配線 | **不要** |
| 音声予約ピン | **GPIO 25 のみ**（`OUT2` / `ANA5` への割当は自動保護されます） |
| ボタン | タッチ `BtnA`（`BTN()` / 長押し QR・Web キーボード） |

> [!NOTE]
> Core2 のスピーカーは ESP32 内蔵 **8bit DAC** 経由です。Atomic Echo Base（16bit I2S）の
> atoms3 版に比べ、高域ノイズが乗りやすくなります（発話の明瞭さは実用上問題ありません）。
> 音量は `?"MJ VOL"` で調整できます（初期値 60）。

### ベース（IJM5Stack Core2）との互換性

- ピン割当（`OUT1..6` / `IN1..4` / `ANA` / `I2C` / `UART`）、LCD、タッチボタン、SD、MicJack は上流 Core2 と同一です
- パーティションは上流と同じ **huge_app**（`MJ SAVE` 用 SPIFFS 約 896KB）
- `TALK` 関連の変更はすべて `IJ_HAS_TTS` マクロでゲートされており、非 TTS ビルドの挙動は変わりません
- 差分: BLE キーボードは無効（`-DIJ_DISABLE_BLE_KBD`、NimBLE 同梱のない arduino-esp32 3.x 対応）

### 制限・注意（Core2 版）

| 項目 | 内容 |
| :--- | :--- |
| 外付け ILI9341 | **併用不可**（液晶 DC = G25 とスピーカー DAC = G25 が衝突） |
| `OUT2` / `ANA5` | G25 に割当てた場合、自動保護により無効化されます |
| BLE キーボード (`BJ`/`MJ BT*` コマンド) | このビルドでは無効（`BLE: DISABLED IN THIS BUILD` を返します） |
| 音質 | 8bit DAC のため Echo Base 版よりノイズ多め。`MJ VOL` で調整してください |
| `BEEP` / `PLAY` | `M5.Speaker` 経由で鳴ります。`TALK` 開始時に既存音を停止し、発話中は共有します |

起動時に USB シリアルへ音声利用条件を表示します。`TALK 0` でも再表示できます。

## 🔨 ソースからのビルド

```bash
cd ijm5stack
pio run -e core2_talk            # M5Stack Core2 版（メイン）
pio run -e core2_talk -t upload  # 書き込み
pio run -e atoms3_talk           # M5AtomS3 + Atomic Echo Base 版
```

- 生成物: `ijm5stack/.pio/build/<env>/firmware.bin`
  （統合イメージ: `firmware.factory.bin`、0x0 から書けます）
- 書き込みポート指定: `pio run -e core2_talk -t upload --upload-port /dev/ttyACM0`
- M5Unified / M5GFX は `0.3.0` 固定、Arduino core は pioarduino `55.03.312-1`（arduino-esp32 3.x）。
- このビルドでは BLE キーボードは無効です（`-DIJ_DISABLE_BLE_KBD`）。
- **`-DKOYORI_PSRAM_HEAP`**（Core2）: 静的 DRAM が小さいため、合成バッファ
  （音響モデル隠れ層 `h[2][64][96]` 約 49KB・PCM トリプルバッファ 24KB）を
  実行時に PSRAM から確保します（失敗時は内蔵ヒープへフォールバック）。
- **RMT は新ドライバ（`driver/rmt_tx.h` / `driver/rmt_rx.h`）を使用**します
  （WS2812 LED / IR 送受信）。arduino-esp32 3.x では M5Unified が新 RMT ドライバを
  使うため、レガシー `driver/rmt.h` を混在させると起動時に
  `rmt(legacy): CONFLICT! driver_ng is not allowed to be used with the legacy driver`
  で abort します。本リポジトリの `ij_port.cpp` は新ドライバへ移行済みです。

ビルド済みバイナリを `esptool` で書き込む場合（Core2 版）:

```bash
esptool.py --chip esp32 --port /dev/ttyACM0 --baud 460800 \
  write_flash 0x0 docs/firmware/m5stack_core2_talk_merged.bin
```

## 主な変更ファイル（IJM5Stack からの追加分）

- `IchigoJam_BASIC/basic.h` / `tokens_v1.4.h` / `main.c`: `TALK` コマンド実装（引数なしで再実行）
- `ijm5stack/src/board_config.h`: Core2 / AtomS3 の TALK 設定（音声ピン予約）
- `ijm5stack/src/ij_tts.cpp`: Koyori 発話、M5.Speaker 出力、ESC 中断、再実行
- `ijm5stack/src/talk_text.cpp` / `talk_text.h`: 半角カナ・ローマ字変換とチャンク分割
- `ijm5stack/src/talk.h` / `console/src/talk.h`: TALK HAL ブリッジ
- `ijm5stack/src/ij_port.cpp`: 音声ピン予約、LEDC 3.x 互換、音量初期値（60）、
  **RMT の新ドライバ移行**（WS2812 / IR を `driver/rmt_tx.h` / `driver/rmt_rx.h` で実装）
- `ijm5stack/src/ij_ble_kbd.cpp`: `IJ_DISABLE_BLE_KBD` 時のスタブ
- `ijm5stack/lib/KoyoriNano/`: Koyori-TTS Nano 同梱（Core2 は隠れ層バッファを PSRAM から実行時確保）
- `ijm5stack/platformio.ini`: `[env:core2_talk]` / `[env:atoms3_talk]` を追加
- `docs/manifests/m5stack_core2_talk.json` / `docs/firmware/m5stack_core2_talk_merged.bin`: Web インストーラ用
- `docs/index.html`: Core2 の TALK バリアント追加
- `tests/talk_text_test.cpp`: 変換器のホストテスト

## テスト

```bash
g++ -std=c++17 -Wall -Wextra -Iijm5stack/src \
  tests/talk_text_test.cpp ijm5stack/src/talk_text.cpp -o /tmp/talk_text_test
/tmp/talk_text_test
```

実機書き込み・音声確認は M5Stack Core2（または M5AtomS3 ＋ Echo Base）実機で行ってください。

## 📄 ライセンス

| 対象 | ライセンス |
| :--- | :--- |
| ファームウェア / ソースコード（`IchigoJam_BASIC/`、`ijm5stack/`、`console/` ほか一式） | **MIT License**（[LICENSE](LICENSE)） |
| 音声合成エンジン **[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano)**（`ijm5stack/lib/KoyoriNano/` の src・mcu 等） | **[Apache-2.0](https://www.apache.org/licenses/LICENSE-2.0)**（同梱の [`LICENSE`](ijm5stack/lib/KoyoriNano/LICENSE) / [`NOTICE`](ijm5stack/lib/KoyoriNano/NOTICE)）。技術解説は [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| 音声モデル（`ijm5stack/lib/KoyoriNano/models/`） | **Koyori Model License 1.0**（[`models/LICENSE.md`](ijm5stack/lib/KoyoriNano/models/LICENSE.md)） |
| 音声利用条件・禁止事項 | [`NOTICE.md`](ijm5stack/lib/KoyoriNano/NOTICE.md)（[つくよみちゃんキャラクターライセンス](https://tyc.rei-yumesaki.net/about/terms/) 準拠） |
| 使用ライブラリ | M5Unified / M5GFX（MIT）、Arduino-ESP32（LGPL-2.1 / Apache-2.0）等、各作者・プロジェクトのライセンスに従います |
| ドキュメント・サンプル | ベースプロジェクトに準じ無償で利用・改変・再配布可（無保証・自己責任） |

**コードの著作権表示**（[LICENSE](LICENSE) より）:
Copyright (c) 2014-2024 the IchigoJam authors / Copyright (c) 2024-2026 micutil (IJM5Stack)
— IchigoJam BASIC 1.4 コアは [IchigoJam/ichigojam-firm](https://github.com/IchigoJam/ichigojam-firm) 由来です。
また `IchigoJam_BASIC/screen.h` の一部は福野泰介氏の `screen.c` 由来で [CC BY-NC-SA 4.0](http://creativecommons.org/licenses/by-nc-sa/4.0/deed.ja) を適用しています。

**音声について**:
音声合成は **[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano)**（開発: yossy）、
話者は **[つくよみちゃん](https://tyc.rei-yumesaki.net/)**（© Rei Yumesaki、本プロジェクトは非公式）です。
生成音声を公開する場合は、クレジット表記（例: 「音声: Koyori-TTS Nano / yossy（つくよみちゃん）」）と
[`NOTICE.md`](ijm5stack/lib/KoyoriNano/NOTICE.md) の禁止事項（人を批判・攻撃する目的での使用の禁止等、
つくよみちゃんキャラクターライセンス準拠）に従ってください。
商用利用・条件の詳細は [`NOTICE.md`](ijm5stack/lib/KoyoriNano/NOTICE.md) /
[`models/LICENSE.md`](ijm5stack/lib/KoyoriNano/models/LICENSE.md) を参照してください。

**商標・非公式表記（Trademarks）**:

- **IchigoJam**: 株式会社jig.jpの登録商標です。本プロジェクトは MIT ライセンスで公開されたソースコードをベースに独自移植した**コミュニティによる非公式の互換ファームウェア**であり、株式会社jig.jpおよび B Inc. の公式製品・公認ソフトウェアではありません（[ichigojam.net/license](https://ichigojam.net/license)）。
- **M5Stack 製品群**: 「M5Stack」「M5Atom」「M5AtomS3」「M5Stack Core2」等の製品名は **M5Stack Technology Co., Ltd.** の商標または登録商標・製品名です。本プロジェクトは M5Stack 社の公式製品・公式ファームウェアではありません。
- **その他商標**: 「ESP32」「ESP32-S3」「ESP32-C3」は Espressif Systems (Shanghai) Co., Ltd. の商標、「MixJuice」は関連開発者の製品名称です。その他記載の社名・製品名は各社の商標または登録商標です。
