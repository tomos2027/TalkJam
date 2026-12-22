# <img src="images/ijm5stack-icon-256.png" height="28" align="absmiddle" alt=""> IJM5Stack 外付けパーツ I/O テストガイド

外付けパーツ（ブザー、LED、スイッチ、可変抵抗、I2Cセンサー、外部UART等）を接続して確認するときのテスト手順とサンプルコード集です。

---

## <img src="images/stamp-color-128.png" height="24" align="absmiddle" alt=""> M5Stamp C3U Mate 接続＆テスト一覧

| 機能 | 繋ぐもの | 接続ピン（C3U） | テスト用 BASIC コード |
| :--- | :--- | :--- | :--- |
| **`BEEP` / `PLAY`** | 圧電（パッシブ）ブザー | **G3** ＋ **GND** | `BEEP` / `PLAY "CDEFGAB"` |
| **`OUT1〜6`** | LED ＋ 抵抗（330Ω〜1kΩ） | **G0, G1, G3, G4, G5, G6** ＋ **GND** | `OUT 1,1`（点灯） / `OUT 1,0`（消灯） |
| **`PWM`** | LED ＋ 抵抗 または サーボ | **G0, G1, G3, G4, G5, G6** ＋ **GND** | `PWM 1,100` 〜 `PWM 1,1800` |
| **`IN1〜4`** | タクトスイッチ / ジャンパ線 | **G7, G10, G4, G5** ＋ **GND** | `10 ?IN(1):WAIT10:GOTO10`（繋ぐと`0`、離すと`1`） |
| **`ANA()`** | 半固定抵抗（10kΩ） / CdS | **3V3 — G0 — GND**（`ANA(0)`/`ANA()`） | `10 ?ANA(0):WAIT10:GOTO10`（`0〜1023`） |
| **`I2CR` / `I2CW`** | I2C センサー（例: BME280/AQM0802） | **SDA=G8, SCL=G10, 3V3, GND** | `?I2CR(#3E, #00)` 等（成功で `1` / エラーで `0`） |
| **外部 `UART`** | 外部シリアル機器 / 別IchigoJam | **TX=G21, RX=G20, GND** | `UART 1,1` で `Serial1` 出力開始、`BPS 9600` で速度変更 |

> ※ **`LED` / `WS.LED` / `BTN()`** は内蔵パーツ（LED=**G2**, ボタン=**G9**）のため外付け不要です。

---

## 📌 他機種の主要ピンメモ（[board_config.h](ijm5stack/src/board_config.h) 準拠）
- **M5Atom Lite / Matrix**: `OUT1〜6` = G22, G19, G23, G33, G21, G25 / `I2C` = G26(SDA), G32(SCL) / `BEEP` = G23
- **M5AtomS3**: `OUT1〜6` = G5, G6, G7, G8, G38, G39 / `I2C` = G2(SDA), G1(SCL) / `BEEP` = G7
- **M5StickC Plus**: `OUT1〜6` = G0, G26, G2, G25, G32, G33 / `I2C` = G32(SDA), G33(SCL) / 内蔵ブザー = G2
- **M5Stack Core**: `OUT1〜6` = G2, G5, G25, G26, G16, G17 / `I2C` = G21(SDA), G22(SCL) / 内蔵スピーカー = G25
- **M5Stamp S3**: `OUT1〜6` = G1, G3, G5, G7, G9, G11 / `I2C` = G13(SDA), G15(SCL) / `BEEP` = G5
- **M5Stamp Pico**: `OUT1〜6` = G18, G19, G25, G26, G21, G22 / `I2C` = G32(SDA), G33(SCL) / `BEEP` = G25
