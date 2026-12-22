# TalkJam — M5AtomS3 + Atomic Echo Base + IchigoJam TALK

M5AtomS3 と Atomic Echo Base（ES8311）で動く IJM5Stack 版 IchigoJam BASIC に、
Koyori-TTS Nano による発話コマンド `TALK` を追加したビルドです。

> **メインドキュメント**: [README.md](README.md)（TalkJam 全体・M5Stack Core2 版）

詳細な仕様・回路ピン・トラブルシューティングは [docs/TALKJAM.md](docs/TALKJAM.md) を参照してください。

## ハードウェア

- M5AtomS3（ESP32-S3, 8MB Flash, PSRAMなし）
- Atomic Echo Base（ES8311 スピーカー/マイク）
- I2S: BCK=GPIO8, WS=GPIO6, DOUT=GPIO5, MIC DIN=GPIO7
- コーデック制御 I2C: GPIO38/39（M5Unified が一時使用）

## ビルド・書き込み

```bash
cd ijm5stack
pio run -e atoms3_talk
pio run -e atoms3_talk -t upload
```

- PlatformIO 環境: `atoms3_talk`
- 生成物: `ijm5stack/.pio/build/atoms3_talk/firmware.bin`
- 統合イメージ: `ijm5stack/.pio/build/atoms3_talk/firmware.factory.bin`
- 書き込みポートを指定する場合: `pio run -e atoms3_talk -t upload --upload-port /dev/ttyACM0`
- M5Unified / M5GFX は `0.3.0` 固定、Arduino core は pioarduino `55.03.312-1`（arduino-esp32 3.x）。
- このビルドでは BLE キーボードは無効です（`-DIJ_DISABLE_BLE_KBD`）。
- **RMT は新ドライバ（`driver/rmt_tx.h` / `driver/rmt_rx.h`）を使用**します
  （WS2812 LED / IR 送受信）。arduino-esp32 3.x では M5Unified が新 RMT ドライバを使うため、
  レガシー `driver/rmt.h` を混在させると起動時に `rmt(legacy): CONFLICT!` で abort します。

## TALK の使い方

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

- `TALK` は発話完了まで BASIC をブロックします。
- 発話中に USB シリアルから `ESC`（0x1B）を送ると中断します。
- 文字列入力は半角カナ（例: `ｺﾝﾆﾁﾜ`）と ASCII ローマ字に対応します。全角カナの UTF-8 は
  受け付けません（IchigoJam の文字列は半角カナ前提のため）。
- ローマ字は `SHA/SHI/CHI/TSU`, 拗音, 濁音, 促音 `KK`, 撥音 `N`/`N'`, 長音 `OU/OO/-`
  に対応します。解析できない英字列はそのまま Koyori に渡し、英語読みへフォールバックします。
- 変換後のテキストは 1024 バイトまで。長文は 20 文字前後のチャンクに分割して発話します。
- `TALK "..."` の文字列は 1024 バイト以内に収めてください。

## 音声・ピン占有

Atomic Echo Base 使用中は次の GPIO を音声用に予約します。

`GPIO5, 6, 7, 8, 38, 39`

予約ピンは通常の IchigoJam I/O として使用できません。デフォルトの割り当てでは
次の端子が影響を受けます（空き GPIO が残っている場合は `PIN` で再割り当て可能なものもあります）。

- `OUT1`〜`OUT6` / `PWM`: デフォルトの全ポートが音声予約ピンと重なるため使用不可
- `UART`: デフォルトの TX=G6 / RX=G5 は使用不可
- `IN3`(G8), `IN4`(G38): 使用不可（IN1=G1, IN2=G2 は利用可能）
- `ANA0`〜`ANA4`: 使用不可（ANA5=G1 のみ利用可能）
- `IR`: G4、`BTN`: G41、Grove I2C: G1/G2（IN1/IN2 と共用）
- `BEEP` / `PLAY` は M5.Speaker 経由で鳴ります。`TALK` 開始時に既存音を停止し、
  発話中は共有します。音量は `MJ VOL`（デフォルト 27）で調整できます。

起動時に USB シリアルへ音声利用条件を表示します。`TALK 0` でも再表示できます。

## 音声ライセンス

- 音声合成: **[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano)**（開発: yossy）
- 話者: **つくよみちゃん**（© [Rei Yumesaki](https://tyc.rei-yumesaki.net/)、非公式プロジェクト）
- 音声モデル・エンジンのライセンスと禁止事項は `ijm5stack/lib/KoyoriNano/` 内の
  `LICENSE`, `NOTICE`, `NOTICE.md`, `models/LICENSE.md`, `models/README.md` を参照してください。
- 生成音声を公開する場合は、Koyori のクレジット表記条件に従ってください。

## 主な変更ファイル

- `IchigoJam_BASIC/basic.h`: `TALK` コマンド実装（引数なしで再実行）
- `IchigoJam_BASIC/tokens_v1.4.h` / `main.c`: `TOKEN_TALK` とヘッダ取り込み
- `ijm5stack/src/board_config.h`: AtomS3 の TALK / Echo Base 設定
- `ijm5stack/src/ij_port.cpp`: 音声ピン予約、LEDC 3.x 互換、 M5.Speaker 音量
- `ijm5stack/src/ij_tts.cpp`: Koyori 発話、M5.Speaker 出力、ESC 中断、再実行
- `ijm5stack/src/talk_text.cpp`: 半角カナ・ローマ字変換とチャンク分割
- `ijm5stack/src/talk_text.h`: 変換 API（ホストテスト可能）
- `ijm5stack/src/talk.h` / `console/src/talk.h`: TALK HAL ブリッジ
- `ijm5stack/src/ij_ble_kbd.cpp`: `IJ_DISABLE_BLE_KBD` 時のスタブ
- `ijm5stack/lib/KoyoriNano/`: Koyori-TTS Nano 同梱
- `tests/talk_text_test.cpp`: 変換器のホストテスト

## テスト

```bash
g++ -std=c++17 -Wall -Wextra -Iijm5stack/src \
  tests/talk_text_test.cpp ijm5stack/src/talk_text.cpp -o /tmp/talk_text_test
/tmp/talk_text_test
```

実機書き込み・音声確認は、M5AtomS3 と Atomic Echo Base を接続した環境で行ってください。
