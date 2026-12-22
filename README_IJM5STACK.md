# <picture><source media="(prefers-color-scheme: dark)" srcset="images/ijm5stack-logo-white-512.png"><img alt="IJM5Stack" src="images/ijm5stack-logo-512.png" height="60"></picture>

M5Stack 社の ESP32 / RISC-V マイコンシリーズおよび汎用 ESP32 ボード向けの **IchigoJam BASIC 1.4（MIT ライセンス版）互換ファームウェア**（コミュニティによる非公式移植・拡張プロジェクト）です。

> [!NOTE]
> **このリポジトリは TalkJam です。**
> M5Stack **Core2** / **M5AtomS3** で動く IJM5Stack 版 IchigoJam BASIC 1.4 に、
> [Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano) による発話コマンド `TALK` を追加したプロジェクトです。
> [micutil/IJM5Stack](https://github.com/micutil/IJM5Stack)（IchigoJam BASIC 1.4 互換 ＋ MicJack 内蔵）をベースに、
> BASIC プログラムから 1 行で音声発話できるようにしました。
> 音声合成は **完全オフライン（Wi-Fi 不要）** で動作します。
>
> 音声合成エンジンは **[Koyori-TTS Nano](https://github.com/yossy79/Koyori-TTS-Nano)**（開発: yossy）、
> 話者は **つくよみちゃん**（© Rei Yumesaki、本プロジェクトは非公式）の音声モデルを使用しています。
> ライセンス・利用条件は [README.md](README.md) の「📄 ライセンス」を参照してください。
>
> **→ メインドキュメント: [README.md](README.md)**
> （M5AtomS3 ＋ Atomic Echo Base 版: [README_TALKJAM.md](README_TALKJAM.md) ／
> `TALK` の詳細仕様: [docs/TALKJAM.md](docs/TALKJAM.md)）
> 以下はベースプロジェクト（IJM5Stack 全機種・全機能）のドキュメントです。

> [!TIP]
> **🚀 Web インストーラ（ブラウザから書き込み）**: [https://micutil.github.io/IJM5Stack/](https://micutil.github.io/IJM5Stack/)
> （Google Chrome / Microsoft Edge を使って、USB 接続した M5Stack / ESP32 へそのままファームウェアを書き込めます）

本家互換の BASIC 命令セットに加え、**[MixJuice](http://mixjuice.shizentai.jp/) の機能をベースに、さらに多彩な機能を追加した進化版である [MicJack](https://github.com/micutil/MicJack) を内蔵** しています。外付けの Wi-Fi モジュールなしで、M5Stack 単体で Wi-Fi 接続、HTTP / HTTPS 通信、UDP、NTP 時刻同期、SPIFFS プログラム保存、スマホ Web キーボード、BLE キーボード連携、Tello ドローン操作などが利用できます。

<img src="images/IJM5Atom.jpg" alt="IJM5Stack 動作イメージ（M5Atom Lite ＋ 外付け 2.4インチ SPI 液晶 ＋ CardKB）" width="380">

## 📚 ドキュメント一覧（Markdown / HTML）
- **🗣️ TalkJam（音声発話 `TALK` 版・本リポジトリのメイン）**: [README.md](README.md)（M5Stack Core2） / [README_TALKJAM.md](README_TALKJAM.md)（M5AtomS3） / 詳細仕様: [docs/TALKJAM.md](docs/TALKJAM.md)
- **サンプルプログラム集**: [SAMPLES.md](SAMPLES.md) / [SAMPLES.html](SAMPLES.html)
- **MicJack コマンドリファレンス（`IJM5Stack` 対応表付き）**: [MJRefer.md](MJRefer.md) / [MJRefer.html](MJRefer.html)
- **IchigoJam-T 変換基板（ガーバー＆配線図・全12機種）**: [docs/pcb/index.html](docs/pcb/index.html)
  - M5Stamp / M5Atom: [Stamp C3U](docs/pcb/stamp_c3u/index.html) / [Stamp S3](docs/pcb/stamp_s3/index.html) / [Stamp Pico](docs/pcb/stamp_pico/index.html) / [Atom Lite/Matrix](docs/pcb/atom_lite/index.html) / [AtomS3](docs/pcb/atoms3/index.html)
  - M5Stack / M5Stick（L字等）: [M5Stack Core](docs/pcb/m5stack_core/index.html) / [M5StickC Plus/Plus2](docs/pcb/stickc_plus/index.html) / [M5StickS3](docs/pcb/stick_s3/index.html)
  - 汎用 ESP32 モジュール: [ESP32-C3 SuperMini](docs/pcb/esp32c3_supermini/index.html) / [Seeed XIAO ESP32C3](docs/pcb/xiao_esp32c3/index.html) / [ESP32 DevKitC (30P)](docs/pcb/esp32_devkitc_30p/index.html) / [ESP32-S3-DevKitC-1 (44P)](docs/pcb/esp32s3_devkitc_44p/index.html)
- **外付け SPI 液晶接続基板（ガーバー＆配線図・2機種）**: [28P DIP 共通ベース基板 (`ext_lcd_base`)](docs/pcb/ext_lcd_base/index.html) / [M5Atom 専用基板 (`atom_ext_lcd`)](docs/pcb/atom_ext_lcd/index.html)
- **この README の HTML 版**: [README.html](README.html)

## 📁 ディレクトリ構成
- `IchigoJam_BASIC/`: IchigoJam BASIC 1.4 C99 コア（[IchigoJam/ichigojam-firm](https://github.com/IchigoJam/ichigojam-firm) 由来）
- `console/`: コンソール向け共通ヘッダ
- `ijm5stack/`: IJM5Stack 共通 Arduino / PlatformIO ファームウェア（`src/board_config.h` で各機種に対応）
- `docs/`: Web インストーラ（`index.html`）、結合済みファームウェア（`firmware/`）、サンプル（`samples/`）、変換基板ガーバー（`pcb/`）

> [!CAUTION]
> **⚠️ 重要（破損注意）：GPIO・外部接続はすべて 3.3V 専用（5V 入力厳禁）**
> 本家 IchigoJam（LPC1114）の一部ピンとは異なり、**ESP32 / ESP32-S3 / ESP32-C3 の GPIO は 5V 耐性（5V トレラント）がありません**。`OUT` / `IN` / `ANA` / `I2C` / `UART` / `SPI` に **3.6V を超える電圧（5V など）が直接入ると IC が破損** します。
> 1. **Grove 端子の電源（5V）と信号（3.3V）に注意**: M5Stack 系 Grove の赤線（VCC）は **5V**、信号線（白・黄）は **3.3V** です。M5Stack 純正 Unit は安全ですが、**市販の 5V 専用センサーを Grove に直結すると信号線に 5V が返り破損** します。
> 2. **5V 機器との直結禁止**: Arduino Uno（5V）、5V 設定の USB-UART 変換器、5V リレー、PS/2 キーボード等の 5V 信号を `IN` / `RX` に直結しないでください（必ず **3.3V** に設定するかレベル変換／分圧回路を使用）。
> 3. **アナログ入力（`ANA()`）**: 最大 **3.3V** まで（4.5V〜5V を直接入力しないでください）。
> 4. **外付け ILI9341 液晶・I2C EEPROM**: `VCC` / `LED` / 信号線はすべて **`3.3V`** へ接続してください。

## 📌 対応ボード＆ピン対応表

各表の「本家 IchigoJam ピン」は、IchigoJam-T（LPC1114FN28 / CN4・CN3・CN5）での対応端子を示しています。

### <img src="images/core-color-128.png" height="24" align="absmiddle" alt=""> 1. M5Stack Core / Core2 / CoreS3 — [変換基板 (Core)](docs/pcb/m5stack_core/index.html)
| 互換機能 | 本家 IchigoJam-T ピン (IC2 / CN) | M5Stack Core (`core`) | M5Stack Core2 (`core2`) | M5Stack CoreS3 (`cores3`) |
| :--- | :--- | :--- | :--- | :--- |
| コンソール / LCD | `VIDEO1/2` (1,2) / `TXD,RXD` | **USB-UART** / **2.0" LCD (320×240)** | **USB-UART** / **2.0" LCD (320×240)** | **USB-C (CDC)** / **2.0" LCD (320×240)** |
| `LED n` / `WS.LED` | `LED` (Pin 14 / CN4) | **仮想 LED** (LCD 右上) | **仮想 LED** (LCD 右上) | **仮想 LED** (LCD 右上) |
| `BTN()` | `BTN` (Pin 13 / CN4 SW2) | **GPIO 39** (BtnA・左) | **タッチ BtnA** (`M5.BtnA`) | **タッチ BtnA** (`M5.BtnA`) |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..4`(9..12), `OUT5..6`(18,17) | **G2, G5, G13, G26, G16, G17** | **G26, G25, G27, G19, G13, G14** | **G2, G1, G8, G9, G17, G18** |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6 / CN4) | **G38(BtnB), G37(BtnC), G35, G36** | **タッチ BtnB, BtnC, G35, G36** | **タッチ BtnB, BtnC, G8, G9** |
| `ANA(n)` | `IN2, IN3, BTN` 等 (`ANA()`) | **G35, G36, G35, G36, G26, G2** | **G35, G36, G35, G36, G26, G25** | **G1, G2, G8, G9, G5, G6** |
| `I2CR` / `I2CW` | `SDA`(Pin 5/IN3), `SCL`(Pin 27) | **SDA=G21, SCL=G22** (Port A) | **SDA=G32, SCL=G33** (Port A) | **SDA=G2, SCL=G1** (Port A) |
| 外部 `UART` / `BPS` | `TXD`(Pin 16), `RXD`(Pin 15) | **TX=G17, RX=G16** | **TX=G14, RX=G13** (Port C) | **TX=G17, RX=G18** (Port C) |
| `BEEP` / `PLAY` | `SND` (Pin 25 / CN3) | **GPIO 25** (`M5.Speaker` / PWM) | **NS4168 I2S** (`M5.Speaker`) | **AW88298 I2S** (`M5.Speaker`) |

### <img src="images/stick-color-128.png" height="24" align="absmiddle" alt=""> 2. M5StickC Plus / Plus2 / M5StickS3 — 変換基板: [Plus/Plus2 (L字)](docs/pcb/stickc_plus/index.html) / [StickS3 (L字)](docs/pcb/stick_s3/index.html)
| 互換機能 | 本家 IchigoJam-T ピン | M5StickC Plus (`stickc_plus`) | M5StickC Plus2 (`stickc_plus2`) | M5StickS3 (`-DIJ_BOARD_STICK_S3`) |
| :--- | :--- | :--- | :--- | :--- |
| コンソール / LCD | `VIDEO1/2`, `TXD/RXD` | **USB-UART** / **1.14" LCD (240×135)** | **USB-UART** / **1.14" LCD (240×135)** | **USB-C (CDC)** / **1.14" IPS (240×135)** |
| `LED n` | `LED` (Pin 14) | **GPIO 10** (赤 LED, Active LOW) | **仮想 LED** (LCD 右上 ※G19 BL競合回避) | **仮想 LED** (LCD 右上) |
| `BTN()` | `BTN` (Pin 13) | **GPIO 37** (BtnA) | **GPIO 37** (BtnA) | **GPIO 11** (KEY1) |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G0, G26, G25, G32, G33, G36** | **G0, G26, G25, G32, G33, G36** | **G1, G2, G3, G4, G5, G6** |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G39(BtnB), G36, G32, G33** | **G39(BtnB), G36, G32, G33** | **G7, G8, G9, G10** |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G36, G32, G36, G33, G25, G26** | **G36, G32, G36, G33, G25, G26** | **G1, G2, G3, G4, G5, G6** |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G32, SCL=G33** (Grove) | **SDA=G32, SCL=G33** (Grove) | **SDA=G9, SCL=G10** (Grove) |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G0, RX=G26** | **TX=G0, RX=G26** | **TX=G43, RX=G44** |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 2** (内蔵ブザー) | **GPIO 2** (内蔵ブザー) | **ES8311 + AW8737** (`M5.Speaker`) |

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 3. M5Atom Lite / M5Atom Matrix / M5Atom Echo (`m5stack:esp32:atom`) — [変換基板](docs/pcb/atom_lite/index.html)
| 互換機能 | 本家 IchigoJam-T ピン | M5Atom Lite / Matrix ピン | M5Atom Echo (`-DIJ_BOARD_ATOM_ECHO`) |
| :--- | :--- | :--- | :--- |
| コンソール入出力 | `TXD`(16), `RXD`(15) | **USB-C** (`115200bps`) | **USB-C** (`115200bps`) |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **GPIO 27** (Lite=1 / Matrix=25) | **GPIO 27** (SK6812 1個) |
| `BTN()` | `BTN` (Pin 13) | **GPIO 39** | **GPIO 39** |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G22, G19, G23, G33, G21, G25** | **G26, G32, G21, G25, G21, G25** (I2S保護) |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G26, G32, G33, G25** | **G26, G32, G21, G25** |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G33, G32, G33, G33, G32, G25** | **G32, G32, G26, G25, G26, G32** |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G26, SCL=G32** (Grove) | **SDA=G26, SCL=G32** (Grove) |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G22, RX=G19** | **TX=G21, RX=G25** |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 23** (`OUT3` 兼用) | **内蔵 I2S スピーカー** (`M5.Speaker`) |

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4. M5AtomS3 (`m5stack:esp32:atoms3`) — [変換基板](docs/pcb/atoms3/index.html)
| 互換機能 | 本家 IchigoJam-T ピン | M5AtomS3 ピン | 仕様・備考 |
| :--- | :--- | :--- | :--- |
| コンソール / LCD | `VIDEO1/2`, `TXD/RXD` | **USB-C (CDC)** / **0.85" LCD (128×128)** | `M5.DISP` 切替対応 |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **仮想 LED** | LCD 右上の丸インジケータに表示 |
| `BTN()` | `BTN` (Pin 13) | **GPIO 41** | 画面ボタン（押下=`1`、離す=`0`） |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G5, G6, G7, G8, G38, G39** | Grove (G1/G2) とは分離 |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G1, G2, G8, G38** | G1/G2 は Grove 端子 |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G5, G6, G5, G7, G8, G1** | 10bit (`0..1023`) |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G2, SCL=G1** | Grove 端子 I2C |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G6, RX=G5** | `Serial1` |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 7** (`OUT3` 兼用) | `ledcWriteTone` 出力 |

### <img src="images/stamp-color-128.png" height="24" align="absmiddle" alt=""> 5. M5Stamp Pico (`m5stack:esp32:stamp_pico`) — [変換基板](docs/pcb/stamp_pico/index.html)
| 互換機能 | 本家 IchigoJam-T ピン | M5Stamp Pico ピン | 仕様・備考 |
| :--- | :--- | :--- | :--- |
| コンソール入出力 | `TXD`(16), `RXD`(15) | **外部 USB-UART** (`115200bps`) | G1/G3 (UART0) |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **GPIO 27** (SK6812) | 7色 / RGB フルカラー指定 |
| `BTN()` | `BTN` (Pin 13) | **GPIO 39** | オンボードボタン（押下=`1`、離す=`0`） |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G18, G19, G25, G26, G21, G22** | `OUT` / `PWM` |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G32, G33, G26, G36** | G36 は外部プルアップ推奨 |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G32, G33, G32, G36, G25, G26** | 10bit (`0..1023`) |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G32, SCL=G33** | `Wire` 経由 |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G22, RX=G21** | `Serial1` |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 25** (`OUT3` 兼用) | `ledcWriteTone` 出力 |

### <img src="images/stamp-color-128.png" height="24" align="absmiddle" alt=""> 6. M5Stamp C3U Mate (`m5stack:esp32:stamp_c3`) — [変換基板](docs/pcb/stamp_c3u/index.html)
| 互換機能 | 本家 IchigoJam-T ピン | M5Stamp C3U ピン | 仕様・備考 |
| :--- | :--- | :--- | :--- |
| コンソール入出力 | `TXD`(16), `RXD`(15) | **USB-C** (GPIO18/19) | `115200bps` USB-CDC |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **GPIO 2** (RGB LED) | 7色 / `[0]=G,[1]=R,[2]=B` フルカラー |
| `BTN()` | `BTN` (Pin 13) | **GPIO 9** | オンボード中央ボタン（押下=`1`、離す=`0`） |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G0, G1, G3, G4, G5, G6** | `OUT` / `PWM` |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G7, G10, G4, G5** | 内部プルアップ入力 |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G0, G1, G3, G4, G5** | 10bit (`0..1023`) |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G8, SCL=G10** | `Wire` 経由 |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G21, RX=G20** | `Serial1` |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 3** (`OUT3` 兼用) | `ledcWriteTone` 出力 |

### <img src="images/stamp-color-128.png" height="24" align="absmiddle" alt=""> 7. M5Stamp S3 / S3A (`m5stack:esp32:stamp_s3`) — [変換基板](docs/pcb/stamp_s3/index.html)
| 互換機能 | 本家 IchigoJam-T ピン | M5Stamp S3 / S3A ピン | 仕様・備考 |
| :--- | :--- | :--- | :--- |
| コンソール入出力 | `TXD`(16), `RXD`(15) | **USB-C (CDC)** (`115200bps`) | S3 / S3A 共通バイナリ対応 |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **GPIO 21** (SK6812) | 7色 / RGB フルカラー指定 |
| `BTN()` | `BTN` (Pin 13) | **GPIO 0** | オンボードボタン（押下=`1`、離す=`0`） |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G1, G3, G5, G7, G9, G11** | `OUT` / `PWM` |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G13, G15, G7, G9** | 内部プルアップ入力 |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G1, G3, G1, G5, G7, G9** | 10bit (`0..1023`) |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G13, SCL=G15** | `Wire` 経由 |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G43, RX=G44** | `Serial1` |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 5** (`OUT3` 兼用) | `ledcWriteTone` 出力 |

### <img src="images/cardputer-color-128.png" height="24" align="absmiddle" alt=""> 8. M5Cardputer（初代） / 9. M5Cardputer-Adv
| 互換機能 | 本家 IchigoJam-T ピン | M5Cardputer（初代） | M5Cardputer-Adv |
| :--- | :--- | :--- | :--- |
| ビルドフラグ | — | `-DIJ_BOARD_CARDPUTER` | `-DIJ_BOARD_CARDPUTER_ADV` |
| コンソール / LCD | `VIDEO1/2`, `TXD/RXD` | **USB-C** / **1.14" LCD (240×135)** | **USB-C** / **1.14" LCD (240×135)** |
| キーボード | `KBD1/2` (28,26) | **GPIO マトリックス** (`Fn+;/./,/` で矢印、`` Fn+` `` / `Ctrl+C` で ESC) | **I2C (TCA8418)**（操作は初代と共通） |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **仮想 LED** (LCD 右上) | **仮想 LED** (LCD 右上) |
| `BTN()` | `BTN` (Pin 13) | **GPIO 0** | **GPIO 0** |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G1, G2** (Grove のみ、KBピン保護) | **G1, G2, G3, G4, G5, G6** (14P拡張+Grove) |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G1, G2** | **G13, G15, G1, G2** |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G1, G2** | **G1, G2, G3, G4, G5, G6** |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G2, SCL=G1** (Grove) | **SDA=G2, SCL=G1** (Grove) |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G43, RX=G44** | **TX=G43, RX=G44** |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **内蔵 I2S スピーカー** (`M5.Speaker`) | **ES8311 + NS4150B** (`M5.Speaker`) |

### 10. 汎用 ESP32 ボードシリーズ（非 M5Stack 汎用モジュール向け）
- 変換基板: [ESP32-C3 SuperMini](docs/pcb/esp32c3_supermini/index.html) / [XIAO ESP32C3](docs/pcb/xiao_esp32c3/index.html) / [ESP32 DevKitC (30P)](docs/pcb/esp32_devkitc_30p/index.html) / [ESP32-S3-DevKitC-1 (44P)](docs/pcb/esp32s3_devkitc_44p/index.html)

| 互換機能 | 本家 IchigoJam-T ピン | 汎用 ESP32 (`-DIJ_BOARD_GENERIC_ESP32`) | 汎用 ESP32-C3 (`-DIJ_BOARD_GENERIC_ESP32C3`) | 汎用 ESP32-S3 (`-DIJ_BOARD_GENERIC_ESP32S3`) |
| :--- | :--- | :--- | :--- | :--- |
| 想定ボード | — | ESP-WROOM-32 / DevKitC 等 | ESP32-C3 DevKitM / SuperMini / XIAO | ESP32-S3 DevKitC-1 等 |
| コンソール入出力 | `TXD`(16), `RXD`(15) | **UART0** (`115200bps`) | **USB-CDC** (`115200bps`) | **USB-CDC** (`115200bps`) |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **GPIO 2** (Active HIGH 青色LED) | **GPIO 8** (Active LOW) | **GPIO 48** (SK6812 RGB LED) |
| `BTN()` | `BTN` (Pin 13) | **GPIO 0** (BOOT ボタン) | **GPIO 9** (BOOT ボタン) | **GPIO 0** (BOOT ボタン) |
| `OUT1` 〜 `OUT6` / `PWM` | `OUT1..6` (9..12,18,17) | **G13, G14, G25, G26, G27, G33** | **G0, G1, G2, G3, G6, G7** | **G4, G5, G6, G7, G15, G16** |
| `IN1` 〜 `IN4` | `IN1..4` (Pin 3..6) | **G18, G19, G23, G32** | **G4, G5, G10, G8** | **G10, G11, G12, G13** |
| `ANA(n)` | `IN2, IN3, BTN` 等 | **G34, G35, G36, G39, G32, G33** (ADC1) | **G0, G1, G2, G3, G4, G5** | **G1, G2, G3, G4, G5, G6** |
| `I2CR` / `I2CW` | `SDA`(5/IN3), `SCL`(27) | **SDA=G21, SCL=G22** | **SDA=G4, SCL=G5** | **SDA=G8, SCL=G9** |
| 外部 `UART` / `BPS` | `TXD`(16), `RXD`(15) | **TX=G17, RX=G16** | **TX=G21, RX=G20** | **TX=G17, RX=G18** |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 25** (`OUT3` 兼用) | **GPIO 2** (`OUT3` 兼用) | **GPIO 6** (`OUT3` 兼用) |

## 🖥️ LCD 表示切替コマンド（`M5.DISP`）
LCD 搭載機種では `M5.DISP n` でフォントと表示倍率を切り替えられます（`?M5.DISP` で現在値取得可）。
- `M5.DISP 0`: 従来フォント (`Font0`) ＋ 全体フィット表示
- `M5.DISP 1`: 8×8 ドットフォント ＋ 全体フィット表示
- `M5.DISP 2`（初期値）: 8×8 ドットフォント ＋ 1倍（余裕があれば最大整数倍）カーソル追従表示
- `M5.DISP 3`: 8×8 ドットフォント ＋ 2倍（16×16px）カーソル追従表示（`240×135` では 15列×8行）

## 🔊 サウンド・スピーカーの接続方法（`BEEP` / `PLAY` / `TEMPO`）

### 1. 本体内蔵スピーカー／ブザーがある機種（配線不要）
以下の機種は追加配線なしで `BEEP`、`PLAY "CDEFGAB<C"`、`TEMPO` がそのまま鳴ります：
- **M5Stack Core / Basic**: 内蔵スピーカー (GPIO 25, `M5.Speaker` で音量抑制済み)
- **M5StickC Plus**: 内蔵パッシブブザー (GPIO 2)
- **M5Cardputer / M5Cardputer-Adv**: 内蔵スピーカー (`M5.Speaker`)

### 2. 外付けスピーカー／圧電サウンダを繋ぐ機種
以下の機種は、各ボードの信号ピンと **`GND`** の間に接続します：
- **M5Atom Lite / Matrix**: **G23** ― `GND`
- **M5AtomS3**: **G7** ― `GND`
- **M5Stamp C3U Mate**: **G3** ― `GND`
- **M5Stamp S3 / S3A**: **G5** ― `GND`
- **M5Stamp Pico**: **G25** ― `GND`
- **汎用 ESP32 / C3 / S3**: **G25** / **G2** / **G6** ― `GND`

**繋ぎ方のポイント**：
- **パッシブ圧電サウンダ（圧電スピーカー）**: そのまま信号ピンと `GND` に直結して鳴らせます（※電源を入れるだけでピーッと鳴る「アクティブブザー」は音程を変えられないため非推奨です）。
- **8Ω などの小型ダイナミックスピーカー**: ESP32 の GPIO を保護するため、信号ピンとの間に **100〜220Ω程度の保護抵抗**、または **小型アンプモジュール** を挟んで接続してください。

### 3. 音量の確認・変更（`?"MJ VOL"`）
初期設定ではスピーカー保護のため音量を控えめ（`13`%）にしています。ダイレクトコマンドまたはプログラムから変更できます（設定値は内蔵フラッシュ NVS に保存され、次回起動時も維持されます）：
- `?"MJ VOL"` : 現在の音量を確認（`0` 〜 `100`、初期値 `13`）
- `?"MJ VOL <0..100>"` : 音量を変更（`0`＝消音、`100`＝最大。例：`?"MJ VOL 50"`）
- `M5.Speaker` 搭載機（M5Stack Core / Cardputer / Adv）だけでなく、PWM ブザー接続機種（M5StickC Plus / Atom / Stamp 等）でもデューティ比制御により音量調整が有効になります。

---

## 💾 プログラムの保存とメモリ容量（`SAVE` / `LOAD` / SPIFFS / 外部メモリ）

### 1. 本体内蔵メモリ（NVS）への保存：`SAVE 0〜9`（10個）
- **やり方**: `SAVE 0` 〜 `SAVE 9` で保存、`LOAD 0` 〜 `LOAD 9`（または `LRUN 0` 〜 `9`）で読込・実行します。
- **保存数**: 本家 IchigoJam（0〜3 の 4個）より多い **0〜9 の計 10 個** まで保存できます（電源を切っても消えません）。
- **一覧表示**: `FILES` で 0〜3、`FILES 0,9` で 0〜9 のタイトルを確認できます。

### 2. 本体内蔵フラッシュ（SPIFFS）への大容量保存：`?"MJ SAVE"`（数百個以上）
M5Stack / ESP32 の内蔵フラッシュにある **SPIFFS 領域（`huge_app` 設定で約 896 KB）** を使って、さらに大量のプログラムを保存できます：
- **保存**: `?"MJ SAVE 10"` や `?"MJ SAVE game1"` のように番号や任意の名前で保存
- **読込**: `?"MJ LOAD 10"` / `?"MJ LOAD game1"`
- **一覧 / 削除**: `?"MJ FILES"` / `?"MJ DELETE game1"`

### 3. microSD カードへの保存・読込（SD スロット搭載機種）
- **対応機種**: **M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv**（microSD カードスロット内蔵機、FAT32 推奨）
- **初期化 / 確認**: `?"MJ SDINIT"`（認識と容量を確認）
- **保存**: `?"MJ SDSAVE game1"`（例: `/game1.txt` として保存。番号だけでも可）
- **読込**: `?"MJ SDLOAD game1"`（現在のプログラムを消去して読込。`/` または `/files/` から検索）
- **一覧 / 削除**: `?"MJ SDDIR"`（または `?"MJ SDFILES"`）/ `?"MJ SDDEL game1"`（`SDDELETE` も可）

### 4. 外付けメモリ（`SAVE 100〜` の I2C EEPROM）について
- **接続方法**: 各機種とも `I2C` 端子（`SDA` / `SCL`、`3.3V`、`GND`）を持っており、I2C EEPROM（24LC256 等、`3.3V` 電源）を `SDA`・`SCL`・`3.3V`・`GND` に接続できます（M5Stack / Grove 端子なら `I2C` 信号線そのまま、汎用ボードは 4.7kΩ 程度で `3.3V` へプルアップ推奨）。
- **現在の対応状況**: 現行ファームウェアの [flashstorage.h](ijm5stack/src/flashstorage.h) は内蔵 NVS の **`0〜9` のみ対応** しており、`SAVE 100〜` による自動 EEPROM 保存は未実装です（`I2CR` / `I2CW` を使った直接アクセスは可能で、将来的に `n >= 100` で I2C EEPROM 保存へ分岐追加することも可能です）。

---

## 📺 外付け SPI カラー液晶（ILI9341 / ST7796 / ILI9488）の接続方法

液晶のない機種（Atom / Stamp / 汎用 ESP32 系）や、画面を大きくしたい機種（AtomS3 / Cardputer-Adv / StickC Plus / Core 系）向けに、**通常版** と **外付け液晶対応版（`*_ili9341` / `-DIJ_EXT_ILI9341=1`）** のファームウェアを用意しています。

外付け液晶版では、1 つのファームウェアのまま 4 線式 SPI 接続（`SDO/MISO` 未使用）の **3 種類のカラー液晶（`ILI9341` 320×240 / `ST7796` 480×320 / `ILI9488` 480×320 18bit）** へ直接画面（8×8 ドットフォント、`M5.DISP 0〜3`）を出力できます。

### ⚡ 共通の電源・バックライト配線（重要：`J1` ジャンパの有無）
市販の赤い SPI 液晶モジュール（`TJCTM24024-SPI` 等）の裏面には 3.3V レギュレータバイパス用の **`J1`** ハンダジャンパがあります。

- **`VCC`**：
  - **`J1` が未ハンダ（オープン・購入時の初期状態）の場合** → **`5V`（VBUS）** へ接続（基板上の 3.3V レギュレータ経由で駆動）
  - **`J1` をハンダでショートした場合／レギュレータ非搭載の 3.3V 専用基板** → **`3.3V`** へ接続
- **`GND`** → **`GND`**
- **`LED`（バックライト / `BL`）** → **`3.3V`** に接続（基板上の直列抵抗 `R6` が `3.9Ω` 等と小さいため、`5V` に直結すると過電流になる場合があります）
- **信号線（`SCK` / `MOSI` / `DC` / `CS` / `RST`）** → すべて **3.3V ロジック**

> **⚠️ 外付け液晶使用時の GPIO 自動保護仕様**
> 外付け液晶で使用中のピン（および同じピンに割り当てられた `OUT` / `IN` / `ANA` / `PWM` / `BEEP` / `UART`）はファームウェア側で自動保護され、上書きされません。そのため液晶利用中は衝突する番号の `OUT` やブザー `BEEP` は無効化されます。

### 🎛️ 液晶ドライバ・ピン配置・表示向きの切り替えコマンド
```basic
?"MJ EXTLCD"        ' 現在の液晶設定を確認
?"MJ EXTLCD 0"      ' ILI9341 (320×240) ※デフォルト
?"MJ EXTLCD 1"      ' ST7796  (480×320)
?"MJ EXTLCD 2"      ' ILI9488 (480×320, 18bit)
?"MJ EXTLCDPIN STD" ' 各機種標準 SPI ピンを使用（デフォルト）
?"MJ EXTLCDPIN OUT" ' OUT1..OUT5 (SCK/MOSI/DC/CS/RST) を使用（28P共通基板用）
?"MJ ROT 1"         ' 画面の向き（0〜3 の 90°単位）
```
- `MJ EXTLCD` / `MJ EXTLCDPIN` を実行すると NVS に保存され、自動で再起動して切り替わります。
- `?"MJ EXTLCDPIN OUT"` を有効にすると、SPI 液晶ピンを機種デフォルトから `OUT1=SCK / OUT2=MOSI / OUT3=DC / OUT4=CS / OUT5=RST` に変更でき、全機種の IchigoJam-T 変換基板を共通の [28P DIP 外付け液晶ベース基板](docs/pcb/ext_lcd_base/index.html) へそのまま差し込んで利用できます（`STD` で標準に戻ります）。
- `320×240` では `32×24` 文字（`256×192 px`）を中央へ等倍表示、`480×320` では画面サイズに合わせて自動フィット拡大されます（`VIDEO 3` 等でも自動拡大）。

### 🔌 機種別 接続可否・対応ピン表（`-DIJ_EXT_ILI9341=1`）
| 機種 | 外付け版 | SCK | MOSI (SDI) | DC (RS) | CS | RST | 接続箇所・備考 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **M5Stack Core** | ✅ 可 | G18 | G23 | G26 | G5 | G13 | 背面 M-Bus 使用（CardKB 併用 ✅ 可） |
| **M5Stack Core2** | ✅ 可 | G33 | G27 | G25 | G26 | G13 | 背面 M-Bus 使用（I2C=G32/G33 のため CardKB 併用 ❌ 不可） |
| **M5Stack CoreS3** | ✅ 可 | G5 | G6 | G7 | G8 | G9 | 背面 M-Bus 使用（Port.A=G2/G1 のため CardKB 併用 ✅ 可） |
| **M5StickC / Plus / Plus2** | ✅ 可 | G26 | G25 | G32 | G33 | `3.3V` (`-1`) | 上部 HAT (`G26/G25`)＋Grove (`G32/G33`) 4本使用（CardKB ❌ 不可） |
| **M5StickS3** | ✅ 可 | G4 | G6 | G5 | G7 | G3 | 拡張ピン使用（Grove=G9/G10 のため CardKB 併用 ✅ 可） |
| **M5Atom Lite / Matrix** | ✅ 可 | G22 | G19 | G23 | G33 | G21 | 底面ピン使用（Grove=G26/G32 のため CardKB 併用 ✅ 可） |
| **M5AtomS3** | ✅ 可 | G5 | G6 | G7 | G8 | G38 | 底面・側面ピン使用（Grove=G2/G1 のため CardKB 併用 ✅ 可） |
| **M5Stamp Pico** | ✅ 可 | G18 | G26 | G21 | G22 | G25 | 2.54mm 端子（CardKB 併用 ✅ 可） |
| **M5Stamp C3U Mate** | ✅ 可 | G4 | G6 | G5 | G7 | G3 | USB-CDC 使用時（CardKB 併用 ✅ 可） |
| **M5Stamp S3 / S3A** | ✅ 可 | G7 | G9 | G5 | G11 | G3 | USB-CDC 使用時（CardKB 併用 ✅ 可） |
| **M5Cardputer（初代）** | ❌ 不可 | — | — | — | — | — | 外部ピンが Grove 2 本のみのため内蔵 LCD 専用 |
| **M5Cardputer-Adv** | ✅ 可 | G4 | G6 | G5 | G13 | G15 | 上部 14P 拡張端子使用（本体キーボード・CardKB 併用 ✅ 可） |
| **汎用 ESP32** | ✅ 可 | G18 | G23 | G27 | G5 | G33 | 標準 VSPI ピン構成（CardKB 併用 ✅ 可） |
| **汎用 ESP32-C3** | ✅ 可 | G4 | G6 | G5 | G7 | G3 | USB-CDC 使用時（I2C=G4/G5 と競合） |
| **汎用 ESP32-S3** | ✅ 可 | G12 | G11 | G13 | G10 | G14 | USB-CDC 使用時（CardKB 併用 ✅ 可） |

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> M5Atom Lite 裏面ピン配置図（ブレッドボード配線例）
M5Atom Lite の実機は **USB-C と Grove 端子が同じ下側** にあり、**`3V3` だけが上側（`ATOM LITE` ロゴ側）に 1 本飛び出した 5 ピン＋4 ピン構成** です。

```text
  [裏面（シール面）を見たとき]           [表面（ボタン側）を上にして挿すとき]
         [上: ATOM LITE ロゴ]                    [上: 液晶側]
  ┌──────────────────────────────┐     ┌──────────────────────────────┐
  │ 液晶 LED  ← (3V3) │  (空き)  │     │  (空き)  │ (3V3) → 液晶 LED  │
  │ 液晶 SCK  ← (G22) │ (G21)→RST│     │ RST←(G21)│ (G22) → 液晶 SCK  │
  │ 液晶 MOSI ← (G19) │ (G25)(空)│     │ (空)(G25)│ (G19) → 液晶 MOSI │
  │ 液晶 D/C  ← (G23) │ (5V) →VCC│     │ VCC←( 5V)│ (G23) → 液晶 D/C  │
  │ 液晶 CS   ← (G33) │ ( G )→GND│     │ GND←( G )│ (G33) → 液晶 CS   │
  └──────────────────────────────┘     └──────────────────────────────┘
         [下: USB-C / Grove 側]                  [下: USB-C / Grove 側]
```
※ 液晶側 `J1` がオープンなら `VCC` を `5V` へ、`J1` ショート済みなら `3V3` へ繋いでください。`LED` は常に `3V3` です。また、M5Atom Lite 裏面の穴はケース表面よりやや奥にあるため、ブレッドボード用ピンヘッダは長い側を上向きにして奥まで差し込んでください。

## ⌨️ キーボードの接続・文字入力方法

### ✅ 標準で使える入力方法（全機種・追加設定不要）
1. **本体キーボード（M5Cardputer / M5Cardputer-Adv）**
   - 内蔵キーボードでそのまま入力できます（`Fn+;/./,/` で矢印、`` Fn+` `` または `Ctrl+C` で ESC）。
2. **USB シリアル経由（全機種共通・115200 bps）**
   - PC やスマホと USB 接続し、IJUtilities やシリアルターミナルソフトから文字を送って操作できます。

---

### 🔗 外付けキーボードを接続する 4 つの方法

用途や機種に合わせて、以下の 4 通りの接続方式があります。

| 方式 | 対応状況 | 対象機種 | 必要な配線・部品 | 特徴 |
| :--- | :--- | :--- | :--- | :--- |
| **① Bluetooth (BLE) キーボード** | **✅ 対応済み** | **全機種** | **配線・追加部品なし** | 市販のワイヤレス BLE キーボードをそのまま接続可能（JIS/US 切替対応） |
| **② M5Stack CardKB（I2C）** | **✅ 対応済み** | **全機種** | Grove ケーブル 1 本 (`0x5F`) | Port.A 等にポン付け可能。起動時に自動認識（未接続時は GPIO を占有しません） |
| **③ USB キーボード直結（OTG）** | 🔜 拡張予定 | **ESP32-S3 機のみ** | USB-C OTG 変換（＋必要に応じ外部 5V 給電） | 市販の USB キーボードを直結（無印 ESP32 / C3 は非対応） |
| **④ PS/2 キーボード（GPIO 2本）** | 🔜 拡張予定 | **全機種** | CLK / DATA の 2 本＋**5V→3.3V レベル変換** | 初代 IchigoJam 風（5V 信号の直結は ESP32 破損の原因になるため変換必須） |

#### ① Bluetooth (BLE) キーボードの接続方法（対応済み）
> **対応する Bluetooth 機器の条件（重要）**
> - **BLE（Bluetooth Low Energy / Bluetooth 4.0 以降の HOGP 対応）キーボード** である必要があります。
> - **Bluetooth 3.0 以前の Classic 専用キーボードは非対応** です（ESP32-S3 / ESP32-C3 はハードウェア自体が BLE 専用のため、全機種共通で BLE HID 専用としています）。
> - 目安として、パッケージや仕様に **「Bluetooth 4.0 / 4.2 / 5.0 / 5.1 / 5.3」「BLE 対応」** と記載された近年のキーボード（`?"BJ SCAN"` で一覧に表示されるもの）をご使用ください。

1. BLE キーボードの電源を入れ、**ペアリングモード**にします。
2. USB シリアルまたは本体キーボードから以下を実行して周囲のデバイスを探します：
   ```basic
   ?"BJ SCAN"
   ```
   （`?"MJ BTS"` でも同じ動作になります）
3. 一覧に `'0: [HID] ... (XX:XX:XX:XX:XX:XX)` のように表示されたら、番号（例: `0`）または MAC アドレスを指定して接続します：
   ```basic
   ?"BJ CONN 0"
   ```
   （`?"MJ BTC 0"` でも同じ動作になります）
4. 一度接続するとアドレスが内蔵 Flash（NVS）に保存され、次回起動時からは電源を入れるだけで**自動再接続**（約 8 秒間隔でチェック）します。

| `BJ` コマンド | `MJ` エイリアス | 説明 |
| :--- | :--- | :--- |
| `?"BJ SCAN"` | `?"MJ BTS"` | 周囲の BLE デバイスを 4 秒間スキャンして番号付きで表示 |
| `?"BJ CONN <番号\|MAC>"` | `?"MJ BTC <番号\|MAC>"` | 指定した BLE キーボードへ接続＆NVS 保存（引数なしで保存先へ再接続） |
| `?"BJ STAT"` / `?"BJ"` | `?"MJ BTL"` | 現在の接続状態と保存済みアドレスを表示 |
| `?"BJ DISC"` | `?"MJ BTD"` | BLE キーボードを一時切断（保存情報は維持） |
| `?"BJ FORGET"` | `?"MJ BTF"` | 保存済みのペアリング情報を消去＆切断 |
| `?"BJ JIS"` / `?"BJ US"` | `?"MJ BT..."` | キー配列を **JIS（日本語）** / **US（英語）** に切り替え＆NVS 保存（`BJ KBD 1` / `BJ KBD 0` も可） |

> ※ 矢印キー（上下左右）、`Enter`、`BackSpace`、`Tab`、`ESC`、`Ctrl+C`（STOP）、テンキーに対応しています。
> ※ BLE HID 規格上、多くの市販キーボードが国別コード（JIS/US）を通知しないため自動判別はできません。日本語配列キーボード（例：Buffalo `BSKBB345BK` 等）を使う場合は、初回接続後に **`?"BJ JIS"`** を 1 回実行してください（NVS に保存され、次回起動時も維持されます）。

**Bluetooth (BLE) のキーボード以外の活用例（拡張アイデア）**：
ESP32 は BLE セントラル（GATT Client）として動作するため、キーボード以外にも以下のような用途へ応用できます：
- **BLE ビーコンスキャン / 距離測定**: 周囲の iBeacon や紛失防止タグ（Tile 等）の電波強度（RSSI）を測って近づき検知。
- **BLE センサーデータ受信**: SwitchBot 温湿度計や心拍計などのアドバタイズパケットを受信して BASIC で表示・記録。
- **BLE UART（スマホ連携）**: スマホアプリ（Bluefruit Connect 等）とワイヤレスシリアル通信し、コントローラやモニターとして利用。
- **BLE HID ゲームパッド / プレゼンクリッカー**: ボタン入力を `INKEY()` や `BTN()` に割り当ててゲーム操作。
- **BLE ロボット・ガジェット制御**: toio、LEGO、micro:bit などの BLE 対応機器を BASIC からコントロール。
（※ 実装済みの `?"BJ SCAN"` を使って周囲の BLE デバイスをスキャンするサンプルは [SAMPLES.md](SAMPLES.md) に掲載しています）

#### ② M5Stack CardKB（I2C キーボード）の接続方法（対応済み）
- M5Stack 純正の CardKB Unit（I2C アドレス `0x5F`）を各機種の **I2C（Grove Port.A 等）** に接続してから電源を入れます（VCC=5V/3.3V、GND、SDA、SCL の 4 線）。
- **起動時（および `RESET` 時）に自動認識**して有効化されます（CardKB が繋がっていない場合は I2C バスを開放するため、`OUT`/`IN` への影響はありません）。
- **対応キー**：英数字・記号、`Enter`、`BS`、`Tab`、`ESC`、矢印キー（上下左右）。
- **M5Stack Core の FACES モジュール対応（QWERTY / Calculator / GameBoy / Joystick）**：
  - M5Stack Core（`G21/G22` I2C + 割込み `GPIO 5`）に FACES ボトム＋各種パネルを装着すると起動時に自動認識します（I2C アドレス `0x08` は QWERTY / Calculator / GameBoy、`0x5E` は Joystick）。
  - `?"MJ FACES"` で状態確認、`?"MJ FACES KBD"`（初期値：QWERTY/Calculator キー入力）、`?"MJ FACES GB"`（GameBoy パネルを `!IN(1..4)` 十字キー / `BTN()` A・START 入力）、`?"MJ FACES GBKEY"`（ゲーム入出力に加え文字/カーソルキー入力も同時送信）、`?"MJ FACES OFF"`（`0x08` 無効化・`GPIO 5`/`OUT2` 解放）を切り替えられます（設定は NVS 保存）。
  - FACES Joystick（`0x5E`）装着時は `ANA(0)`=X、`ANA(1)`=Y（`0〜1023`）、`!IN(2)` / `BTN()`=中央ボタンに自動割り当てされます。
- **M5StickC / M5StickC Plus / M5StickC Plus2 の HAT 端子対応（外付け液晶なし版）**：
  - Hat 端子（`SDA=G0 / SCL=G26`）に接続する **HAT CardKB（`0x5F`）** および **JoyC（`0x38`）** を起動時に自動認識します（Grove Port.A の通常 CardKB と同時併用も可能）。
  - JoyC 接続時は、左スティック X/Y が `ANA(0)` / `ANA(1)`、右スティック X/Y が `ANA(2)` / `ANA(3)`（`0〜1023`、中央約 `511`）、左/右押し込みが `!IN(2)` / `!IN(3)`（および `BTN()`）に自動割り当てされます。

**⚠️ CardKB 接続時に使えなくなるピン（I2C と重複する `OUT` / `IN` / `ANA`）**：
CardKB を繋いでいる間は、各機種の I2C ピン（SDA/SCL）が I2C 通信に占有されるため、同じ GPIO に割り当てられている以下の互換ピンは使用できません（`OUT`/`RESET` 等で上書きしないようご注意ください）。

| 機種 | I2C ピン (SDA / SCL) | CardKB 接続時に使えなくなるピン | 外付け ILI9341 併用 |
| :--- | :--- | :--- | :--- |
| **M5Stack Core** | G21 / G22 | **なし** | ✅ 可 |
| **M5Stack Core2** | G32 / G33 | **`OUT4`** (G32) | ❌ 不可（SCK=33 と衝突） |
| **M5Stack CoreS3** | G2 / G1 | **`OUT1`**, **`OUT2`**, **`ANA(0)`**, **`ANA(1)`** | ✅ 可 |
| **M5StickC Plus / Plus2** | G32 / G33 | **`OUT4`**, **`OUT5`**, **`IN3`**, **`IN4`**, **`ANA(1)`**, **`ANA(3)`** | ❌ 不可（DC/CS と衝突） |
| **M5StickS3** | G9 / G10 | **`IN3`**, **`IN4`** | ✅ 可 |
| **M5Atom Lite / Matrix** | G26 / G32 | **`IN1`**, **`IN2`**, **`ANA(1)`**, **`ANA(4)`** | ✅ 可 |
| **M5Atom Echo** | G26 / G32 | **`OUT1`**, **`OUT2`**, **`IN1`**, **`IN2`**, **`ANA(0..2,4,5)`** | ❌ 不可（SCK/MOSI と衝突） |
| **M5AtomS3** | G2 / G1 | **`IN1`**, **`IN2`**, **`ANA(5)`** | ✅ 可 |
| **M5Stamp C3U** | G8 / G10 | **`IN2`** | ✅ 可 |
| **M5Stamp S3 / S3A** | G13 / G15 | **`IN1`**, **`IN2`** | ✅ 可 |
| **M5Stamp Pico** | G32 / G33 | **`IN1`**, **`IN2`**, **`ANA(0..2)`** | ✅ 可 |
| **M5Cardputer** | G2 / G1 | **`OUT1..6`**, **`IN1..2`**, **`ANA(0..5)`** | ❌ 不可 |
| **M5Cardputer-Adv** | G2 / G1 | **`OUT1`**, **`OUT2`**, **`IN3`**, **`IN4`**, **`ANA(0)`**, **`ANA(1)`** | ✅ 可 |

#### ③ USB キーボード直結（USB Host / OTG：ESP32-S3 機のみ）（※ 拡張予定）
- **対象機種**: **M5AtomS3 / M5Cardputer / M5Cardputer-Adv / M5Stamp S3 / 汎用 ESP32-S3**（USB OTG ハードウェア内蔵機）。無印 ESP32 や ESP32-C3 には USB Host 機能がないため直接接続できません。
- **つなぎ方**: USB-C ポートに **USB-C OTG 変換アダプタ**（または外部 5V 給電付き USB ハブ）を挿し、市販の USB HID キーボードを接続します。
- **注意点**: 本体 USB-C ポートを USB Host として使うため、接続中は PC との USB シリアル通信と排他になります（ファーム書き込み時は BOOT ボタンを押しながら接続して切り替え）。また、キーボードへの 5V 給電のためにバッテリー駆動または外部 5V 給電（Grove / 拡張ピン経由）が必要になる場合があります。

#### ④ PS/2 キーボードの接続方法（GPIO 2本）（※ 拡張予定）
- 空いている GPIO 2 本を `CLK`（割り込み入力）と `DATA` に割り当てて接続します。
- **重要な注意点（電圧変換必須）**: 市販の PS/2 キーボードは **5V 電源・5V ロジック** で動作します。ESP32 の GPIO は **3.3V 耐圧** であり 5V トレラントではないため、**直結すると ESP32 を破損する恐れ**があります。必ず双方向ロジックレベル変換モジュール（5V ↔ 3.3V）または適切な分圧・保護回路を挟み、キーボード電源は 5V（VBUS / 5V ピン）から供給してください。

#### ⑤ スマホ / PC Web キーボード（`BtnA` 長押し / `?"MJ SVR"`）（対応済み）
- **キーボード不要の起動方法（本体ボタン長押し）**：
  1. 本体の **`BtnA`（ボタン）を 1.5 秒長押し**すると、Web サーバー（未接続時は SoftAP **`IJM5Stack`**）が起動し、内蔵 LCD / 外付け ILI9341 に **QR コード** が表示されます。
  2. **1/2 画面（SoftAP 時）**：Wi-Fi 接続用 QR。iPhone 等のカメラでかざすか、Wi-Fi メニューから `IJM5Stack`（パスワードなし）に接続します。
  3. **`BtnA` を短く押す → 2/2 画面**：Web キーボード URL 用 QR（`http://192.168.4.1/` またはローカル IP）。カメラでかざすか、ブラウザで **`http://micjack.local/`**（mDNS 対応）を開きます。
  4. **もう一度 `BtnA` を短く押す**：IJM5Stack の通常画面に戻ります（Web サーバーは裏で動作を継続）。
- コマンドからも起動・停止できます：`?"MJ SVR"`（または `?"MJ SERVER"`）で起動、`?"MJ SVR STOP"` で停止。
- ブラウザで開くと、以下の 2 つの画面を切り替えて使えます：
  - **フルドット画面ミラーリング＋リアルタイム入力（`/`）**：本家と同じ **8×8 ドットのフル画面（PCG キャラ・セミグラ・カーソル点滅・画面反転対応）** をリアルタイム描画しながら入力できます（`DOT` / `TXT` ボタンでテキスト表示にも切替可）。
    - **Mac / PC の場合**：入力欄にカーソルを入れず（入っている場合は上の黒い画面をクリック）、そのまま物理キーボードで打つと `BS`・`矢印`・`Enter`・`ESC`・`Ctrl+C` を含め 1 打鍵ごとに即送信されます。
    - **iPhone / Android の場合**：入力欄をタップしてソフトキーボードから入力できます（`Live:ON` で即時送信 / `Line` で 1行送信）。
  - **バーチャルキーボード（`Virtual KB` ボタン → `/ijkbl.html`）**：本家 MicJack の横向き専用バーチャルキーボード（`IchigoJam-for-Display` フォント内蔵、カタカナ・特殊キャラ `C1`/`C2`・ゲームモード対応、`🏠` ボタンで元の画面へ戻ります）。

![バーチャルキーボード](images/vkb.png)

##### 各機種の `BtnA`（1.5 秒長押しで QR / SoftAP 起動）の場所

| 機種 | ボタンの物理位置 | GPIO / 種類 |
|---|---|---|
| **M5Stack Core** | 正面液晶の下にある **一番左のボタン** | `G39` (`BtnA`) |
| **M5Stack Core2 / CoreS3** | 画面下枠の **左の赤丸タッチエリア** | タッチ `BtnA` |
| **M5StickC / Plus / Plus2** | 正面液晶のすぐ下にある **`M5` ロゴボタン** | `G37` (`BtnA`) |
| **M5StickS3** | 正面液晶下の **フロントボタン (`KEY1`)** | `G11` |
| **M5Atom Lite / Matrix / Echo** | **本体天面（LED/マトリクス面）全体** を押し込む | `G39` |
| **M5AtomS3** | **正面の液晶パネル全体** を押し込む | `G41` |
| **M5Stamp C3 / C3U / Pico** | **基板中央の小さな押しボタン** | `G3` / `G9` / `G39` |
| **M5Stamp S3 / S3A** | **基板上の小さな押しボタン** | `G0` |
| **M5Cardputer / Cardputer-Adv** | 本体側面（USB-C・電源スイッチ側）の **`G0`（`BtnG0`）ボタン**（※キーボードではありません） | `G0` |
| **汎用 ESP32 / ESP32-S3 / C3** | 基板上の **`BOOT` ボタン** | `G0` / `G0` / `G9` |

#### ⚡ 電源オン自動起動（`@ARUN` / ボタン起動・全機種対応）
`SAVE 0`（スロット 0）に保存したプログラムを電源オン／リセットだけで自動実行（`LRUN 0`）できます。
1. **ボタンを押しながら起動**: 本体のメインボタン（`BtnA`）を押しながら電源オンまたはリセットすると、タイトル表示をスキップして即座に `LRUN 0` を実行します（※起動直後にボタンを離すまでは長押し QR 画面は発動しません）。
2. **`@ARUN` / `'ARUN` 自動起動**: 1 行目を `10 @ARUN`（または `10 'ARUN`）にして `SAVE 0` しておくと、ボタンを押さなくても電源オンだけで自動的に `LRUN 0` が始まります（実行停止は `ESC` キー）。

## ⬇️ ビルド済みバイナリの書き込み（`esptool`）
1. M5Stamp C3U の中央ボタン（GPIO9）を押したまま USB-C を接続し、ダウンロードモードに入れます。
2. 以下を実行します（ポート名は環境に合わせて変更してください）。

```bash
esptool.py --chip esp32c3 --port /dev/cu.usbmodem1101 --baud 921600 \
  --before default_reset --after hard_reset write_flash -z \
  --flash_mode dio --flash_freq 40m --flash_size 4MB \
  0x0 docs/firmware/m5stamp_c3u_1k_merged.bin
```

3. 書き込み後、ボタンを何も押さずに USB-C を一度抜いて差し直すと通常起動します。

## 🔨 ソースからのビルド（`arduino-cli`）
```bash
cd ijm5stack
arduino-cli compile \
  --fqbn m5stack:esp32:stamp_c3:CDCOnBoot=cdc,FlashMode=dio,FlashFreq=40,PartitionScheme=huge_app \
  --output-dir build/m5stamp_c3u \
  --build-property "compiler.c.extra_flags=-DC99 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  --build-property "compiler.cpp.extra_flags=-DC99 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  .
```

### ⚙️ ビルドオプション（1K / 4K・外付け ILI9341 の 4 パターン）
`compiler.c.extra_flags` / `compiler.cpp.extra_flags` に以下を追加してビルドし分けられます：
- **`-DIJ_4K_MODE=1`**（4K 拡張版）：プログラム領域を **4096 バイト（4KB）**、配列を **`[0]`〜`[1023]`（1024 個）** に拡張し、`SAVE 0〜9` / `LOAD 0〜9` の保存先を内蔵 SPIFFS（`/slots/slot0.bin`〜）に切り替えます（`#700` PCG・`#800` 変数・`#900` VRAM の互換アドレスは維持されます）。
- **`-DIJ_EXT_ILI9341=1`**（外付け液晶版）：外付け ILI9341（SPI 320×240）へ出力します。
- 両方を同時に指定（`-DIJ_4K_MODE=1 -DIJ_EXT_ILI9341=1`）することで、**1K / 1K+ILI9341 / 4K / 4K+ILI9341** の 4 パターンを作成できます。

## 📡 内蔵 MicJack（Wi-Fi / HTTP / HTTPS / UDP / NTP / SPIFFS / Tello）コマンド
[MicJack](https://github.com/micutil/MicJack)（[MixJuice](http://mixjuice.shizentai.jp/) 互換機能拡張版）をファームウェアに内蔵しており、BASIC プログラムやコマンドから `?"MJ ..."`（Tello は `?"TJ ..."` / `?"FP ..."`）を出力するだけで動作します。各コマンドの詳細な書式や引数・対応状況は **[MicJack コマンドリファレンス（MJRefer.md）](MJRefer.md)** / [HTML版](MJRefer.html) をご参照ください。

### 📶 Wi-Fi 接続・AP 管理・本体情報
- `?"MJ APL"`: 周囲の Wi-Fi アクセスポイント一覧を表示（番号付き）
- `?"MJ APC <SSID|番号> <PASSWORD>"`: Wi-Fi 接続＆NVS 保存（次回起動時に自動接続、空白は `\ `・`\\` でエスケープ可）
- `?"MJ APC"` / `?"MJ APS"` / `?"MJ APS S"`: 保存済み設定で再接続 / 接続状態確認 / 接続中 SSID 名表示
- `?"MJ APD"`: Wi-Fi 切断
- `?"MJ SSID"` / `?"MJ SSID <ssid>"`: SSID 確認 / 設定
- `?"MJ PWD"` / `?"MJ PWD <pass>"`: パスワード確認 / 設定
- `?"MJ RGA <slot> <SSID> <PASSWORD>"`: 指定スロットに AP 情報を登録
- `?"MJ RGC <slot>"` / `?"MJ RGL"` / `?"MJ RGD <slot>"`: 登録 AP へ接続 / 一覧表示 / 削除
- `?"MJ SOFTAP"` / `?"MJ SOFTAP <ssid> [pass]"`: SoftAP（親機）モード起動
- `?"MJ TCP <host> <port>"` 〜 `?"MJ TCP CLOSE"`: TCP サーバーへ接続し双方向メッセージ送受信
- `?"MJ SLEEP <sec>"`: 省電力ディープスリープ（`0` で無期限、`1〜4000` 秒でタイマー復帰）
- `?"MJ LIP"` / `?"MJ MAC"` (`MACADDR`): ローカル IP / MAC アドレス取得
- `?"MJ VER"` / `?"MJ MJVER"` / `?"MJ CONF"` / `?"MJ RESET"`: バージョン / 状態・ピン設定一覧 / リセット原因表示

### 🌐 HTTP / HTTPS 通信・Kidspod; 連携
- `?"MJ GET <url>"` / `?"MJ GETS <url>"`: HTTP / HTTPS GET
- `?"MJ POST START <url>"` 〜 `?"MJ POST END"`: HTTP POST（中止: `CANCEL` / `STOP` / `ESC`）
- `?"MJ POSTS START <url>"` 〜 `?"MJ POSTS END"`: HTTPS POST（中止: `CANCEL` / `STOP` / `ESC`）
- `?"MJ GETHOME"` / `?"MJ GETHOME <path>"` / `?"MJ GETSHOME [path]"`: ホーム URL 取得・設定・GET
- `?"MJ GETLAST"` / `?"MJ GETSLAST"`: 直前の URL を再取得
- `?"MJ PROXY"` / `?"MJ PROXY <host>"` / `?"MJ PORT"` / `?"MJ PORT <port>"`: プロキシ設定
- `?"MJ PCT"` / `?"MJ PCT <0|1>"`: コメント行出力モード確認 / 設定
- `?"MJ SPW"` / `?"MJ SPW <token>"`: Kidspod; トークン確認 / 設定
- `?"MJ GKP <id>"` / `?"MJ PKP <title>"`: Kidspod; からプログラム取得 / 投稿（HTTPS）

### 🖥️ UDP / Web サーバー・拡張設定
- `?"MJ UDP START [port]"` / `?"MJ UDP STOP"`: UDP 受信開始 / 停止
- `?"MJ UDP <host> <port> <msg>"` / `?"MJ UDP MSG <msg>"`: UDP 送信 / ブロードキャスト送信
- `?"MJ SVR"` (`?"MJ SERVER"`): 簡易 Web サーバー（スマホ Web キーボード）起動（ポート 80）
- `?"MJ SVR STOP"` (`?"MJ SERVER STOP"`): Web サーバー（および自動起動した SoftAP）を停止
- `?"MJ VOL"` / `?"MJ VOL <0..100>"`: サウンド音量確認 / 設定（`0`＝消音、`100`＝最大、初期値 `13`、NVS 保存）
- `?"MJ EXTLCD"` / `?"MJ EXTLCD <0|1|2>"`: 外付け SPI 液晶ドライバ切替（`0`:ILI9341, `1`:ST7796, `2`:ILI9488、NVS 保存）
- `?"MJ EXTLCDPIN"` / `?"MJ EXTLCDPIN [STD|OUT]"`: 外付け液晶ピン配置の切替（`STD`:標準ピン、`OUT`:`OUT1..OUT5`、NVS 保存）
- `?"MJ FACES [KBD|GB|GBKEY|OFF]"`: M5Stack FACES パネル切替（NVS 保存）
- `?"MJ ROT"` / `?"MJ ROT <0..3|90|180|270|RESET>"`: LCD 画面の向き変更（NVS 保存）
- `?"MJ PIN [OUTn|INn|ANAn|UART ...|RESET]"`: `OUT1..6` / `IN1..4` / `ANA0..5` / `UART` の GPIO 割り当て変更（NVS 保存）
- `?"MJ RGBPIN [<gpio> <cnt> ...|RESET]"`: `WS.LED` の出力 GPIO と LED 個数変更（NVS 保存）
- `?"MJ I2C [SCAN|ON|OFF]"`: I2C デバイススキャンおよび Grove I2C の有効/無効切替
- `?"MJ ENV [T|H|P|T10|H10|P1]"`: M5 ENV / II / III（DHT12・SHT30・BMP280）から温度・湿度・気圧を取得
- `?"MJ IR [<hex>|NEC2 <a> <c>|AEHA <hex>|SONY <hex> [bits]|RAW ...|RX [ms]|REPLAY|GROVE|PIN <tx> <rx>|DEFAULT]"`: 赤外線（NEC / AEHA / SONY / RAW）送受信・学習再生（PIN 設定は NVS 保存）

### 💾 SPIFFS 保存・ファイル操作
- `?"MJ SAVE <slot|name>"` / `?"MJ LOAD <slot|name>"` / `?"MJ DELETE <slot|name>"`: SPIFFS へ保存 / 読込 / 削除
- `?"MJ FILES"` / `?"MJ DIR"`: 保存済みファイル一覧表示

### 🕒 RTC / NTP 時刻同期
- `?"MJ NTP"` / `?"MJ GETRTC [mode]"`: NTP（JST）時刻同期＆現在時刻取得
- `?"MJ SETRTC ..."`: 時刻設定

### 🚁 Tello ドローン操作（`TJ` / `FP`）
- `?"TJ INIT"` (`START`) / `?"TJ CLOSE"`: Tello UDP 接続開始 / 終了
- `?"TJ RESON"` / `?"TJ RESOFF"` / `?"TJ STATE"`: 応答表示 ON/OFF / 機体状態取得
- `?"TJ S <cmd>"` / `?"TJ <cmd>"` / `?"FP <cmd>"`: コマンド送信（省略記法 `TO`, `LD`, `EM`, `U/D/F/B/L/R`, `TR/TL`, `FL` に対応）
- `?"TJ Q<cmd>"` / `?"TJ QRUN"` / `?"TJ QCLR"`: コマンドキュー登録 / 一括実行 / クリア

---

## 📄 ライセンス・商標（License / Trademarks）
- **ファームウェア / ソースコード（MIT License）**: 本プロジェクト（**IJM5Stack**）のコア部分は [IchigoJam/ichigojam-firm](https://github.com/IchigoJam/ichigojam-firm)（`IchigoJam_BASIC/`）のライセンスを継承し、移植コード・ドキュメント・サンプル・変換基板データ一式を含め **MIT License** で無償公開しています（詳細は [LICENSE](LICENSE) を参照）。
- **一部ソースコードの帰属・ライセンス注記（CC BY-NC-SA 4.0）**: `IchigoJam_BASIC/screen.h` の一部は、福野泰介氏（@taisukef, http://fukuno.jig.jp/）の `screen.c` 由来であり、[CC BY-NC-SA 4.0](http://creativecommons.org/licenses/by-nc-sa/4.0/deed.ja) のもとで利用しています。
- **内蔵機能・使用ライブラリ**: [MicJack](https://github.com/micutil/MicJack)（MIT）、M5Unified（MIT）、M5GFX / LovyanGFX（FreeBSD / MIT）、NimBLE-Arduino（Apache-2.0）、Arduino-ESP32（LGPL-2.1 / Apache-2.0）等は各作者・プロジェクトのライセンスに従います。
- **ドキュメント・サンプル・変換基板データ**: 本リポジトリ内のドキュメント、サンプルプログラム、変換基板のガーバーデータ・配線図（`docs/pcb/`）も無償で自由に利用・改変・再配布いただけます（いずれも無保証・自己責任となります）。
- **商標・非公式表記について（Trademarks）**:
  - **IchigoJam**: 「IchigoJam」は株式会社jig.jpの登録商標です。本プロジェクト（**IJM5Stack**）は MIT ライセンスで公開されたソースコードをベースに独自移植した**コミュニティによる非公式の互換ファームウェア**であり、株式会社jig.jpおよび B Inc. の公式製品・公認ソフトウェアではありません（本家のライセンス規定については [ichigojam.net/license](https://ichigojam.net/license) をご参照ください）。
  - **M5Stack 製品群**: 「M5Stack」「M5Stick」「M5StickC」「M5StickS3」「M5Atom」「M5AtomS3」「M5Stamp」「M5Cardputer」「M5Stack FACES」および各ユニット製品名は **M5Stack Technology Co., Ltd.** の商標または登録商標・製品名です。本プロジェクトは M5Stack 社の公式製品・公式ファームウェアではありません。
  - **その他商標**: 「ESP32」「ESP32-S3」「ESP32-C3」は Espressif Systems (Shanghai) Co., Ltd. の商標、「MixJuice」は関連開発者の製品名称です。その他記載の社名・製品名は各社の商標または登録商標です。

## ⚠️ 免責事項（Disclaimer）
本ソフトウェア（ファームウェア・Web インストーラ・ビルド済みバイナリ）、サンプルプログラム、ドキュメント、および変換基板のガーバーデータ・配線図は **現状のまま（AS-IS）** 提供され、動作の完全性・安全性・特定目的への適合性を保証するものではありません。すべて **利用者ご自身の責任** においてご利用ください。

1. **ファームウェアの書き込み・利用**: 本ファームウェアの書き込みや実行により発生したマイコン本体の起動不能、フラッシュメモリ破損、保存データ（NVS / SPIFFS 等）の消失、その他いかなる損害についても、開発者および関係者は一切の責任を負いません。
2. **サンプルプログラム・配線・電気的破損**: サンプルプログラムの実行、外部回路・センサー・スピーカー・液晶等の接続、あるいは **5V 信号の誤入力・過電流・ショート・誤配線** によって本体や周辺機器が故障・破損・発熱等した場合でも、一切の責任を負いません（ESP32 系の GPIO は **3.3V 専用・5V 非耐性** です）。
3. **ネットワーク・外部機器制御（MicJack / Wi-Fi / ドローン等）**: Wi-Fi 通信、HTTP/HTTPS 通信、簡易 Web サーバー（`MJ SVR`）、Tello ドローン制御（`TJ` / `FP`）等の利用に伴う通信トラブル、セキュリティリスク、機体墜落、物損・人身事故等について、一切の責任を負いません。
4. **ガーバーデータ・変換基板の発注と製作**: `docs/pcb/` に掲載のガーバーデータおよび配線図は参考設計データです。**基板メーカーへ発注される際は、必ず事前にご自身でガーバービューワー等を用いてピン配列・外形・穴径・配線・クリアランスをご確認のうえ発注してください**。データの不備、製造不良、実装ミス、または実機接続による破損や発注費用等について、一切の責任を負いません。
5. **生成 AI の利用について**: 本プロジェクトのソースコード、ドキュメント、サンプルプログラム、および変換基板設計データ等の開発・作成には生成 AI を利用しています。十分にご確認のうえ、自己責任でご利用ください。
