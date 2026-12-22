# <img src="images/ijm5stack-icon-256.png" height="32" align="absmiddle" alt=""> IJM5Stack サンプルプログラム集

**IJM5Stack** でそのまま動かせる BASIC（IchigoJam BASIC 1.4 MIT版互換）のサンプル集です。  
全機種で動く基本サンプルから、各機種の特徴（3ボタン・`M5.DISP 2`・5×5 LED マトリックス・スピーカー）を活かしたゲーム、内蔵 MicJack（Wi-Fi / BLE）連携サンプルまでまとめています。

### 🌐 サンプルプログラムの簡単ダウンロード（`MJ GSP`）

Wi-Fi 接続済みの状態でダイレクトコマンド **`?"MJ GSP <名前>"`** を実行すると、GitHub Pages（`micutil/IJM5Stack`）から対応するサンプルプログラムを直接ダウンロードして読み込みます（読み込み後は **`RUN`** で実行できます）。

```basic
?"MJ GSP"          ' ダウンロードできるサンプル一覧を表示
?"MJ GSP lchika"   ' 例: lchika を読み込む
RUN                ' 実行する
```

---

## 1. ✨ 全機種共通で使えるサンプル

### 1-1. ボタンで L チカ（動作確認用）
- **名称**: ボタンで L チカ（動作確認用）
- **説明**: 本体ボタンを押している間、LED が点灯し、離すと消灯する最もシンプルな動作確認プログラムです。
- **操作方法**: RUN で実行し、本体のメインボタン（BtnA）を押したり離したりして LED の点灯を確認します。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP lchika"`

```basic
10 LED BTN()
20 WAIT 1
30 GOTO 10
```

### 1-2. LED タイミングルーレット
- **名称**: LED タイミングルーレット
- **説明**: LED が順番に色を変えながら点滅し、緑（LED 2）になった瞬間にボタンを押してスコアを競うゲームです。
- **操作方法**: RUN で開始します。LED が緑（LED 2）に光った瞬間に本体ボタン（BtnA）を押すと成功しスピードが上がります。
- **ダウンロード**: `?"MJ GSP roulette"`

```basic
10 CLS:S=0:W=18
20 @START
30 LOCATE 0,0:?"SCORE:";S;"  SPEED:";19-W;"  "
40 LOCATE 0,2:?"PRESS BTN AT GREEN!"
50 @LOOP
60 C=C%6+1:LED C
70 FOR I=0 TO W
80 IF BTN() GOTO @HIT
90 WAIT 1
100 NEXT
110 GOTO @LOOP
120 @HIT
130 IF C=2 GOTO @OK
140 LED 1:LOCATE 0,4:?"MISS! SCORE:";S
150 WAIT 60:LED 0:GOTO 10
160 @OK
170 S=S+1:IF W>3 W=W-2
180 LOCATE 0,4:?"GREAT!          "
190 FOR I=0 TO 4:LED 2:WAIT 4:LED 0:WAIT 4:NEXT
200 WAIT 20:GOTO 30
```

### 1-3. 1ボタン・ジャンプロード
- **名称**: 1ボタン・ジャンプロード
- **説明**: 右から迫ってくる障害物（*）をジャンプで飛び越える横スクロールアクションゲームです。
- **操作方法**: RUN で開始します。本体ボタン（BtnA）またはスペースキーでジャンプします。ゲームオーバー時はボタンか任意のキーでリトライします。
- **ダウンロード**: `?"MJ GSP jumproad"`

```basic
10 CLS:S=0:Y=10:V=0:E=25
20 @LOOP
30 LOCATE 0,0:?"SCORE:";S;"  BTN/SPACE:JUMP"
40 LOCATE 0,11:FOR I=0 TO 28:?"=";:NEXT
50 LOCATE 3,Y:?" "
60 IF Y=10 IF BTN() OR INKEY()=32 V=-3:LED 4
70 Y=Y+V:IF Y<10 V=V+1 ELSE Y=10:V=0:LED 2
80 IF Y<6 Y=6
90 LOCATE 3,Y:?"O"
100 LOCATE E,10:?" "
110 E=E-1:IF E<1 E=27:S=S+1
120 IF E=3 IF Y=10 GOTO @OVER
130 LOCATE E,10:?"*"
140 WAIT 4:GOTO @LOOP
150 @OVER
160 LED 1:LOCATE 8,5:?"GAME OVER!"
170 LOCATE 8,7:?"SCORE: ";S
180 LOCATE 5,9:?"PRESS BTN TO RETRY"
190 IF BTN()=0 IF INKEY()=0 WAIT 1:GOTO 190
200 WAIT 20:LED 0:GOTO 10
```

### 1-4. 数当てハイ＆ロー（LED ヒント付き）
- **名称**: 数当てハイ＆ロー（LED ヒント付き）
- **説明**: 1〜99 の秘密の数字を推理して当てるゲームです。小さすぎると赤 LED、大きすぎると青 LED、正解すると緑 LED が光ります。
- **操作方法**: RUN で開始し、キーボードから 1〜99 の数値を入力して Enter を押します。終了後は 1 + Enter でリトライできます。
- **ダウンロード**: `?"MJ GSP highlow"`

```basic
10 CLS:LED 4:N=RND(99)+1:T=0
20 ?"=== NUMBER GUESS (1-99) ==="
30 @ASK
40 T=T+1
50 INPUT "YOUR GUESS? ",G
60 IF G=N GOTO @WIN
70 IF G<N LED 1:?"MORE BIG!":GOTO @ASK
80 LED 4:?"MORE SMALL!":GOTO @ASK
90 @WIN
100 ?"BINGO! TRIES: ";T
110 FOR I=0 TO 5:LED 2:WAIT 5:LED 0:WAIT 5:NEXT
120 INPUT "RETRY? (1=YES) ",G
130 IF G=1 GOTO 10
140 LED 0:END
```

---

## 2. 🕹️ 機種の特徴を活かしたサンプル

### <img src="images/core-color-128.png" height="24" align="absmiddle" alt=""> 2-1. M5Stack Core 川下りゲーム
- **名称**: M5Stack Core 川下りゲーム
- **説明**: M5Stack Core / Core2 / CoreS3 の 3 ボタンと 32×24 画面表示を活かした定番の川下りゲームです。
- **操作方法**: RUN 実行後、中央ボタン（BtnB）でスタート／ポーズ／リトライします。左ボタン（BtnA）または ← キーで左移動、右ボタン（BtnC）または → キーで右移動します。
- **ダウンロード**: `?"MJ GSP kawakudari"`

```basic
10 CLS:VIDEO 1:M5.DISP 2
20 L=8:W=15:X=15:S=0
30 LOCATE 10,10:?"KAWA KUDARI"
40 LOCATE 7,12:?"BTN(B) TO START"
50 IF IN(1) WAIT 1:GOTO 50
60 CLS:WAIT 15
70 @LOOP
80 IF !IN(1) LOCATE 25,0:?"PAUSE":WAIT 15:GSB @PAUSE
90 O=X
100 X=X-BTN()-BTN(LEFT)+!IN(2)+BTN(RIGHT)
110 IF X<0 X=0
120 IF X>30 X=30
130 LOCATE O,4:?" "
140 IF SCR(X,5)<>0 GOTO @OVER
150 LOCATE X,5:?"V"
160 IF RND(3)=0 L=L+RND(3)-1
170 IF L<1 L=1
180 IF L+W>29 L=29-W
190 IF S%50=0 IF W>6 W=W-1
200 LOCATE 0,23:FOR I=0 TO L-1:?"#";:NEXT
210 LOCATE L+W,23:FOR I=L+W TO 30:?"#";:NEXT
220 IF RND(4)=0 LOCATE L+RND(W),23:?"*"
230 S=S+1
240 SCROLL UP
250 LOCATE 0,0:?"SCORE:";S;"   "
260 WAIT 4:GOTO @LOOP
270 @PAUSE
280 IF IN(1) WAIT 1:GOTO @PAUSE
290 LOCATE 25,0:?"     ":WAIT 15:RTN
300 @OVER
310 BEEP 30,20
320 LOCATE 10,11:?"GAME OVER"
330 LOCATE 8,13:?"SCORE: ";S
340 LOCATE 6,15:?"BTN(B) TO RETRY"
350 IF IN(1) WAIT 1:GOTO 350
360 WAIT 15:GOTO 20
```

### 2-2. タイピング早打ちゲーム（Kidspod 2249）
- **名称**: タイピング早打ちゲーム（Kidspod 2249）
- **説明**: 画面に表示されるアルファベットを制限時間内に素早くタイプする早打ちゲームです（30×16 画面向け）。
- **操作方法**: RUN で起動後、任意のキーを押すとスタートします。表示された文字（A〜Z）をキーボードで入力してください。タイムアップ後はスペースキーでリトライします。
- **ダウンロード**: `?"MJ GSP typing"`

```basic
10 CLS:VIDEO 1:M5.DISP 2:CLT
20 S=0:T=600
30 LOCATE 8,5:?"TYPING GAME"
40 LOCATE 6,8:?"PRESS ANY KEY"
50 IF INKEY()=0 WAIT 1:GOTO 50
60 CLS
70 @NEXT
80 C=65+RND(26)
90 X=2+RND(24):Y=3+RND(11)
100 LOCATE X,Y:?CHR$(C)
110 @WAIT
120 K=INKEY()
130 IF K>=97 IF K<=122 K=K-32
140 T=T-1:LOCATE 0,0:?"SCORE:";S;"  TIME:";T/30;"  "
150 IF T<=0 GOTO @END
160 IF K=0 WAIT 2:GOTO @WAIT
170 IF K=C BEEP 10,3:S=S+1:LOCATE X,Y:?" ":GOTO @NEXT
180 BEEP 40,5:GOTO @WAIT
190 @END
200 CLS:BEEP 20,15
210 LOCATE 8,6:?"TIME UP!"
220 LOCATE 8,8:?"SCORE: ";S
230 LOCATE 5,11:?"SPACE TO RETRY"
240 IF INKEY()<>32 WAIT 1:GOTO 240
250 GOTO 20
```

### 2-3. 落下文字タイピング防衛（Kidspod 2250）
- **名称**: 落下文字タイピング防衛（Kidspod 2250）
- **説明**: 上から落ちてくるアルファベットが地面（===）に到達する前にタイプして迎撃する防衛タイピングゲームです。
- **操作方法**: RUN で起動後、スペースキーでスタートします。落ちてくる文字をキーボードで入力して消してください。ライフが 0 になるとゲームオーバーです。
- **ダウンロード**: `?"MJ GSP droptyping"`

```basic
10 CLS:VIDEO 1:M5.DISP 2
20 S=0:L=3
30 LOCATE 7,5:?"DROP TYPING"
40 LOCATE 5,8:?"PRESS SPACE KEY"
50 IF INKEY()<>32 WAIT 1:GOTO 50
60 CLS
70 @SPAWN
80 C=65+RND(26):X=1+RND(27):Y=2
90 @LOOP
100 LOCATE 0,0:?"SCORE:";S;"  LIFE:";L;"  "
110 LOCATE 0,14:FOR I=0 TO 28:?"=";:NEXT
120 LOCATE X,Y:?CHR$(C)
130 FOR I=0 TO 8
140 K=INKEY()
150 IF K>=97 IF K<=122 K=K-32
160 IF K=C BEEP 12,3:LOCATE X,Y:?"*":WAIT 3:LOCATE X,Y:?" ":S=S+1:GOTO @SPAWN
170 WAIT 2
180 NEXT
190 LOCATE X,Y:?" "
200 Y=Y+1
210 IF Y<14 GOTO @LOOP
220 BEEP 35,10:L=L-1
230 IF L>0 GOTO @SPAWN
240 CLS:LOCATE 9,6:?"GAME OVER"
250 LOCATE 9,8:?"SCORE: ";S
260 LOCATE 5,11:?"SPACE TO RETRY"
270 IF INKEY()<>32 WAIT 1:GOTO 270
280 GOTO 20
```

### 2-4. 暗算スピードチャレンジ（Kidspod 2251）
- **名称**: 暗算スピードチャレンジ（Kidspod 2251）
- **説明**: 1桁の足し算（答え 0〜9）が次々と出題される、スピード暗算ゲームです。
- **操作方法**: RUN で起動後、任意のキーでスタートします。表示された計算問題の答え（0〜9 の数字キー）を素早く押してください。タイムアップ後はスペースキーでリトライします。
- **ダウンロード**: `?"MJ GSP math"`

```basic
10 CLS:VIDEO 1:M5.DISP 2
20 S=0:T=600
30 LOCATE 8,5:?"FLASH MATH"
40 LOCATE 5,8:?"PRESS ANY KEY"
50 IF INKEY()=0 WAIT 1:GOTO 50
60 CLS
70 @Q
80 A=RND(6):B=RND(5):C=A+B
90 LOCATE 8,7:?A;" + ";B;" = ?  "
100 @WAIT
110 K=INKEY()
120 T=T-1:LOCATE 0,0:?"SCORE:";S;"  TIME:";T/30;"  "
130 IF T<=0 GOTO @END
140 IF K=0 WAIT 2:GOTO @WAIT
150 IF K=48+C BEEP 10,3:S=S+1:GOTO @Q
160 BEEP 40,5:GOTO @WAIT
170 @END
180 CLS:BEEP 20,15
190 LOCATE 8,6:?"TIME UP!"
200 LOCATE 8,8:?"SCORE: ";S
210 LOCATE 5,11:?"SPACE TO RETRY"
220 IF INKEY()<>32 WAIT 1:GOTO 220
230 GOTO 20
```

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 2-5. M5Atom Matrix フルカラーランナー
- **名称**: M5Atom Matrix フルカラーランナー
- **説明**: M5Atom Matrix の 5×5 フルカラー LED を順番に点灯させて走らせるプログラムです。
- **操作方法**: RUN で実行します。前面ボタン（BtnA）を押すたびに LED の色が緑→赤→青と切り替わります。
- **ダウンロード**: `?"MJ GSP matrix_run"`

```basic
10 FOR I=0 TO 74:[I]=0:NEXT:P=0:C=0
20 @LOOP
30 FOR I=0 TO 74:[I]=0:NEXT
40 IF BTN() C=(C+1)%3:WAIT 15
50 [P*3+C]=25:WS.LED 25
60 P=(P+1)%25:WAIT 4:GOTO @LOOP
```

### 2-6. 1ボタン反射神経テスト
- **名称**: 1ボタン反射神経テスト
- **説明**: ランダムな待ち時間のあと LED が緑（LED 2）に光った瞬間にボタンを押し、反応速度（1/60秒単位）を計測します。
- **操作方法**: RUN で実行し、緑色に光るまで待ちます。緑になったらすぐ本体ボタン（BtnA）を押してください（フライングすると赤点灯します）。
- **ダウンロード**: `?"MJ GSP reflex"`

```basic
10 CLS:LED 0
20 ?"WAIT GREEN..."
30 WAIT 60+RND(180)
40 IF BTN() LED 1:?"FLYING!":WAIT 60:GOTO 10
50 LED 2:CLT
60 IF BTN()=0 WAIT 1:GOTO 60
70 T=TICK()
80 LED 4:?"TIME: ";T;"/60 sec"
90 WAIT 90:GOTO 10
```

### 2-7-1. MML演奏：かえるのうた
- **名称**: MML演奏：かえるのうた
- **説明**: 内蔵スピーカーまたは外付けサウンダで「かえるのうた」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。音量を変えたい場合は事前に ?"MJ VOL 50" などで設定してください。
- **ダウンロード**: `?"MJ GSP kaeru"`

```basic
10 TEMPO 120
20 PLAY "CDEFEDCR EFGAGFER CRCRCRCR CCDDEEDD CR"
```

### 2-7-2. MML演奏：きらきら星
- **名称**: MML演奏：きらきら星
- **説明**: 内蔵スピーカーまたは外付けサウンダで「きらきら星」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP kirakira"`

```basic
10 TEMPO 120
20 PLAY "CCGGAAG2FFEEDDC2GGFFEED2GGFFEED2CCGGAAG2FFEEDDC2"
```

### 2-7-3. MML演奏：メリーさんのひつじ
- **名称**: MML演奏：メリーさんのひつじ
- **説明**: 内蔵スピーカーまたは外付けサウンダで「メリーさんのひつじ」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP merry"`

```basic
10 TEMPO 130
20 PLAY "EDCDEEE2DDD2EGG2EDCDEEEEDDEDC2"
```

### 2-7-4. MML演奏：よろこびのうた
- **名称**: MML演奏：よろこびのうた
- **説明**: ベートーヴェン交響曲第9番「よろこびのうた」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP joy"`

```basic
10 TEMPO 120
20 PLAY "EEFGGFEDCCDEED4.E8E2EEFGGFEDCCDED4.C8C2"
```

### 2-7-5. MML演奏：ちょうちょ
- **名称**: MML演奏：ちょうちょ
- **説明**: 童謡「ちょうちょ」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP chocho"`

```basic
10 TEMPO 120
20 PLAY "GEE2FDD2CDEFGGG2GEE2FDD2CEGGC2"
```

### 2-7-6. MML演奏：トルコ行進曲
- **名称**: MML演奏：トルコ行進曲
- **説明**: モーツァルト「トルコ行進曲」の冒頭フレーズを MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP turkish"`

```basic
10 TEMPO 140
20 PLAY "O4L16BAG+A<C8R8DC>B<CE8R8FED+EBAG+ABAG+A<C8>A8"
```

### 2-7-7. MML演奏：エリーゼのために
- **名称**: MML演奏：エリーゼのために
- **説明**: ベートーヴェン「エリーゼのために」の冒頭フレーズを MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP elise"`

```basic
10 TEMPO 120
20 PLAY "O5L16ED+ED+E>B<DC>A8R8CEAB8R8EG+B<C8"
```

### 2-7-8. MML演奏：聖者の行進
- **名称**: MML演奏：聖者の行進
- **説明**: スタンダード曲「聖者の行進」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP saints"`

```basic
10 TEMPO 160
20 PLAY "O4L4CEFG2R4CEFG2R4CEFG2E2C2E2D2."
```

### 2-7-9. MML演奏：メヌエット ト長調（ロング版）
- **名称**: MML演奏：メヌエット ト長調（ロング版）
- **説明**: バッハ「メヌエット ト長調」を連続 PLAY 待機サブルーチン付きでロング演奏します。
- **操作方法**: RUN で演奏が始まります。ESC キーで途中停止できます。
- **ダウンロード**: `?"MJ GSP minuet"`

```basic
10 TEMPO 130
20 PLAY "O5L4D8G8A8B8<C8>D4G4G4E8C8D8E8F+8G4>G4G4":GSB 100
30 PLAY "O5L4C8D8C8>B8A4B8<C8>B8A8G4F+8G8A8B8G4A2.":GSB 100
40 PLAY "O5L4D8G8A8B8<C8>D4G4G4E8C8D8E8F+8G4>G4G4":GSB 100
50 PLAY "O5L4C8D8C8>B8A4B8<C8>B8A8G4A8B8A8F+8G2.":GSB 100
60 END
100 IF SOUND() WAIT 1:GOTO 100
110 RETURN
```

### 2-7-10. MML演奏：きらきら星＆よろこびのうたメドレー
- **名称**: MML演奏：きらきら星＆よろこびのうたメドレー
- **説明**: 「きらきら星」と「よろこびのうた」を連続演奏するロングメドレーです。
- **操作方法**: RUN で演奏が始まります。ESC キーで途中停止できます。
- **ダウンロード**: `?"MJ GSP medley"`

```basic
10 TEMPO 130
20 PLAY "O4L4CCGGAAG2FFEEDDC2":GSB 100
30 PLAY "O4L4GGFFEED2GGFFEED2":GSB 100
40 PLAY "O4L4CCGGAAG2FFEEDDC2":GSB 100
50 PLAY "O4L4EEFGGFEDCCDEED4.E8E2":GSB 100
60 PLAY "O4L4EEFGGFEDCCDED4.C8C2":GSB 100
70 END
100 IF SOUND() WAIT 1:GOTO 100
110 RETURN
```

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 2-8. M5AtomS3 ジャンプ避けゲーム（16×16）
- **名称**: M5AtomS3 ジャンプ避けゲーム（16×16）
- **説明**: M5AtomS3 の 128×128 画面（M5.DISP 2 = 16×16 文字）と正面ボタンに合わせた 1 ボタン障害物避けゲームです。
- **操作方法**: RUN で開始します。正面ボタン（BtnA）を押して障害物 # をジャンプで飛び越えてください。ゲームオーバー時はボタンを押すとリトライします。
- **ダウンロード**: `?"MJ GSP atoms3_jump"`

```basic
10 M5.DISP 2:CLS:S=0:Y=13:V=0:X=15:H=1
20 LOCATE 0,0:?"SCORE:";S;"  "
30 LOCATE 0,14:?"================"
40 IF BTN() && Y=13 V=-3:LED 1 ELSE LED 0
50 LOCATE 3,Y:?" "
60 Y=Y+V:V=V+1:IF Y>=13 Y=13:V=0
70 IF Y<2 Y=2
80 LOCATE 3,Y:?"@"
90 LOCATE X,13:?" ":IF H=2 LOCATE X,12:?" "
100 X=X-1:IF X<0 X=15:S=S+1:H=RND(2)+1
110 LOCATE X,13:?"#":IF H=2 LOCATE X,12:?"#"
120 IF X=3 && Y>13-H GOTO 200
130 WAIT 5:GOTO 20
200 LED 1:LOCATE 2,6:?"GAME OVER!"
210 LOCATE 2,8:?"BTN:RETRY"
220 IF BTN()=0 WAIT 1:GOTO 220
230 WAIT 20:GOTO 10
```

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 2-9. M5AtomS3 10秒ジャスト止めゲーム（8×8 大文字）
- **名称**: M5AtomS3 10秒ジャスト止めゲーム（8×8 大文字）
- **説明**: M5.DISP 3（2倍拡大）の大きな文字で見やすく表示する 10.0 秒ぴったり止めチャレンジです。
- **操作方法**: RUN 実行後、正面ボタン（BtnA）を押して計測スタートし、10.0 秒だと思ったタイミングで再度ボタンを押してストップします。
- **ダウンロード**: `?"MJ GSP atoms3_10sec"`

```basic
10 M5.DISP 3:CLS:LED 0
20 LOCATE 0,0:?"10 SEC!"
30 LOCATE 0,2:?"PUSH BTN"
40 IF BTN()=0 WAIT 1:GOTO 40
50 WAIT 15:CLT:LED 2
60 T=TICK()/6
70 LOCATE 0,4:?"TIME"
80 LOCATE 0,5:?T/10;".";T%10;"  "
90 IF BTN()=0 WAIT 1:GOTO 60
100 LED 0:LOCATE 0,6:?"STOP!"
110 WAIT 60:GOTO 40
```

---

## 3. 🌐 内蔵 MicJack（Wi-Fi / HTTP / HTTPS / UDP / NTP / BLE）を使ったサンプル

### 3-1. ボタンで NTP 現在時刻を取得
- **名称**: ボタンで NTP 現在時刻を取得
- **説明**: Wi-Fi 接続中にボタンを押すと、内蔵 MicJack の MJ NTP コマンドを実行して現在時刻を取得・表示します。
- **操作方法**: 事前に Wi-Fi 接続（MJ APL / MJ APC）を済ませてから RUN し、本体ボタン（BtnA）を押します。
- **ダウンロード**: `?"MJ GSP ntp"`

```basic
10 LED 4:?"PRESS BTN FOR NTP"
20 IF BTN()=0 WAIT 1:GOTO 20
30 LED 6:?"MJ NTP"
40 FOR I=0 TO 60
50 K=INKEY():IF K ?CHR$(K);:IF K=10 I=60
60 IF K=0 WAIT 5
70 NEXT
80 LED 2:WAIT 30:GOTO 10
```

### 3-2. HTTPS GET 通信テスト
- **名称**: HTTPS GET 通信テスト
- **説明**: mj.micutil.com/index.txt へ HTTPS GET を行い、受信したテキストを INKEY() で読み取って画面に表示します。
- **操作方法**: Wi-Fi 接続済みの状態で RUN を実行すると、通信結果が画面に表示されます。
- **ダウンロード**: `?"MJ GSP https"`

```basic
10 CLS:?"FETCHING..."
20 ?"MJ GETS mj.micutil.com/index.txt"
30 T=0
40 @LOOP
50 K=INKEY()
60 IF K ?CHR$(K);:T=0:GOTO @LOOP
70 T=T+1:IF T<80 WAIT 2:GOTO @LOOP
80 ?"":?"--- DONE ---"
```

### 3-3. Kidspod; からサンプルをダウンロードして遊ぶ
- **名称**: Kidspod; ダウンロード（ダイレクトコマンド）
- **説明**: `kidspod.club` に公開されているプログラムを ID 指定でダウンロードします。
- **操作方法**: Wi-Fi 接続後に下記コマンドを入力し、読み込み完了後に `RUN` を実行します（`2249`: タイピング、`2250`: 落下タイピング、`2251`: 暗算）。
- **ダウンロード**: `?"MJ GKP 2249"` または `?"MJ GSP typing"`

```basic
?"MJ GKP 2249"
```

### 3-4. UDP パケット送信テスト
- **名称**: UDP パケット送信テスト
- **説明**: 同一 Wi-Fi ネットワーク内の別端末（IP 192.168.1.100 ポート 20001）へ UDP メッセージを送信する最小例です。
- **操作方法**: 必要に応じてプログラム内の送信先 IP アドレス・ポート番号を書き換えてから RUN を実行してください。
- **ダウンロード**: `?"MJ GSP udp"`

```basic
10 ?"MJ UDP 192.168.1.100 20001 HELLO FROM M5"
```

### 3-5. 周辺 BLE デバイススキャン
- **名称**: 周辺 BLE デバイススキャン
- **説明**: 内蔵の BJ SCAN コマンドを実行して周囲の BLE キーボードやビーコンを探索し、結果を画面に出力します。
- **操作方法**: RUN を実行すると約 4 秒間周囲の BLE デバイスをスキャンし、検出された一覧を表示します。
- **ダウンロード**: `?"MJ GSP blescan"`

```basic
10 CLS:?"SCANNING BLE..."
20 ?"BJ SCAN"
30 T=0
40 @LOOP
50 K=INKEY()
60 IF K ?CHR$(K);:T=0:GOTO @LOOP
70 T=T+1:IF T<250 WAIT 2:GOTO @LOOP
80 ?"":?"--- SCAN END ---"
```

---

## 4. 🔧 機種ごとのハードウェア活用サンプル

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-1. M5Atom Matrix 5×5 レインボーカラー
- **名称**: M5Atom Matrix 5×5 レインボーカラー
- **説明**: M5Atom Matrix の前面 25 個のフルカラー LED をレインボー風にローテーション点灯させるデモです。
- **操作方法**: RUN でアニメーションが開始します。前面ボタン（BtnA）を押すと全消灯して停止します。
- **ダウンロード**: `?"MJ GSP matrix_rain"`

```basic
10 'M5Atom Matrix 5x5 Rainbow
20 CLS:?"ATOM MATRIX 5x5 LED"
30 FOR I=0 TO 24
40 LET [I*3],(I*10)%64,(63-I*2)%64,(I*7)%64
50 NEXT
60 WS.LED 25
70 WAIT 10
80 'Rotate pattern
90 A=[0]:B=[1]:C=[2]
100 FOR I=0 TO 71:[I]=[I+3]:NEXT
110 [72]=A:[73]=B:[74]=C
120 IF BTN()=0 GOTO 60
130 FOR I=0 TO 74:[I]=0:NEXT:WS.LED 25
```

### <img src="images/core-color-128.png" height="24" align="absmiddle" alt=""> 4-2. M5Stack Core / Core2 / CoreS3 ハードデモ
- **名称**: M5Stack Core / Core2 / CoreS3 ハードデモ
- **説明**: 320×240 液晶表示（M5.DISP 2）と本体ボタン、仮想 LED、スピーカーを組み合わせた基本動作確認デモです。
- **操作方法**: RUN で実行し、左ボタン（BtnA）を押している間ビープ音が鳴り、仮想 LED（赤）が点灯します。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP core_demo"`

```basic
10 'Core/Core2/CoreS3 Demo
20 M5.DISP 2:CLS:?"M5STACK CORE DEMO"
30 ?"PRESS BTNA TO BEEP & LED"
40 @LOOP
50 IF BTN() LED 1:BEEP 10,5 ELSE LED 0
60 LOCATE 0,5:?"TICK:";TICK();"  "
70 WAIT 5:GOTO @LOOP
```

### <img src="images/stick-color-128.png" height="24" align="absmiddle" alt=""> 4-3. M5StickC / Plus / StickS3 ミニモニター
- **名称**: M5StickC / Plus / StickS3 ミニモニター
- **説明**: 小型液晶（135×240）で見やすい M5.DISP 2 表示を使い、ボタン状態とアナログ入力値（ANA(0)）をリアルタイム表示します。
- **操作方法**: RUN でモニター表示を開始します。本体正面の「M5」ボタン（BtnA）を押すと数値変化と LED 点灯が確認できます。
- **ダウンロード**: `?"MJ GSP stick_mon"`

```basic
10 'StickC / StickS3 Mini Monitor
20 M5.DISP 2
30 @LOOP
40 CLS:?"STICK MONITOR"
50 ?"BTN:";BTN();" ANA:";ANA(0)
60 LED BTN()
70 WAIT 10:GOTO @LOOP
```

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-4. M5AtomS3 / AtomS3R ビッグカウンター
- **名称**: M5AtomS3 / AtomS3R ビッグカウンター
- **説明**: 0.85 インチ超小型液晶でもくっきり読める 2 倍拡大表示（M5.DISP 3）のデジタルカウンターです。
- **操作方法**: RUN で起動し、液晶表面のボタン（BtnA）を押すたびにカウントが +1 されます。
- **ダウンロード**: `?"MJ GSP atoms3_cnt"`

```basic
10 'AtomS3 Big Counter
20 M5.DISP 3:N=0
30 @LOOP
40 CLS:?"CNT:";N
50 IF BTN() N=N+1:WAIT 15
60 WAIT 3:GOTO @LOOP
```

### <img src="images/cardputer-color-128.png" height="24" align="absmiddle" alt=""> 4-5. M5Cardputer / Adv ミニピアノ
- **名称**: M5Cardputer / Adv ミニピアノ
- **説明**: 本体キーボードの数字キー 1〜8 でドレミファソラシドを演奏できるミニ電子ピアノです。
- **操作方法**: RUN で起動後、キーボードの 1〜8 キーを押すと音階が鳴ります。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP piano"`

```basic
10 'Cardputer Mini Piano
20 CLS:?"KEYS 1-8: PLAY, ESC: END"
30 @LOOP
40 K=INKEY()
50 IF K=27 END
60 IF K=49 PLAY "O4C"
70 IF K=50 PLAY "O4D"
80 IF K=51 PLAY "O4E"
90 IF K=52 PLAY "O4F"
100 IF K=53 PLAY "O4G"
110 IF K=54 PLAY "O4A"
120 IF K=55 PLAY "O4B"
130 IF K=56 PLAY "O5C"
140 GOTO @LOOP
```

### <img src="images/stick-color-128.png" height="24" align="absmiddle" alt=""> 4-6. M5StickC 系＋JoyC 視覚モニター
- **名称**: M5StickC 系＋JoyC 視覚モニター
- **説明**: M5StickC / Plus / Plus2 に JoyC HAT を装着した状態で、左右アナログスティックの動き（3×3 マップ＆0〜200 換算値＆方向テキスト）と押し込みボタン・M5 ボタンの状態をリアルタイム表示します。縦向き（9文字幅）でも画面ズレせずに表示できます。
- **操作方法**: RUN で自動縦向き（MJ ROT 0）に切り替わって開始します。JoyC の左右スティックを倒す／押し込む、または M5 ボタンを押して各値の反応を確認できます。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP joyc_mon"`

```basic
10 'JoyC Visual Monitor
20 ?"MJ ROT 0":M5.DISP 2:WAIT 10
25 FOR I=0 TO 15:K=INKEY():NEXT:CLS
30 LOCATE 0,1:?"+---+---+";
40 LOCATE 0,5:?"+---+---+";
50 @LOOP
60 X=ANA(0):Y=ANA(1):S=ANA(2):T=ANA(3)
70 J=!IN(2):K=!IN(3):L=BTN()
80 P=1+(X<340)-(X>680):Q=1+(Y<340)-(Y>680)
90 U=1+(S<340)-(S>680):V=1+(T<340)-(T>680)
100 LED J+K+L
110 LOCATE 0,0:?"L";J;" R";K;" M5";L;
120 FOR I=2 TO 4:LOCATE 0,I:?"|   |   |";:NEXT
130 LOCATE 2,3:?"+";:LOCATE 6,3:?"+";
140 LOCATE 1+P,2+Q:?CHR$(79-15*J);
150 LOCATE 5+U,2+V:?CHR$(79-15*K);
160 LOCATE 0,6:?"L:";DEC$(X*20/102,3);",";DEC$(Y*20/102,3);
170 LOCATE 0,7:?"R:";DEC$(S*20/102,3);",";DEC$(T*20/102,3);
180 LOCATE 0,8:?"L:";:GSB @DIR
190 P=U:Q=V:LOCATE 0,9:?"R:";:GSB @DIR
200 LOCATE 8,9:WAIT 2:GOTO @LOOP
300 @DIR
310 IF P=1 && Q=1 ?"CENTER";:RTN
320 IF Q=0 ?"UP ";
330 IF Q=2 ?"DN ";
340 IF Q=1 ?"-- ";
350 IF P=0 ?"LT ";
360 IF P=2 ?"RT ";
370 IF P=1 ?"-- ";
380 RTN
```

### <img src="images/stick-color-128.png" height="24" align="absmiddle" alt=""> 4-7. M5StickC 系＋JoyC スペースシューター (JOYC SHOT)
- **名称**: M5StickC 系＋JoyC スペースシューター (JOYC SHOT)
- **説明**: JoyC の左右スティックとボタンを使って遊ぶ、M5StickC 縦画面（1K モード完全対応）向けの本格シューティングゲームです。隕石 # を撃ち落とすと +2 点（かわすと +1 点）、ボーナス星 $ を取ると +5 点になります。
- **操作方法**: RUN で自動縦向き（MJ ROT 0）で起動し、スティック押し込みまたは M5 ボタンでスタートします。左スティックで自機 A を移動し、右スティックを倒すかボタンを押してレーザー | を発射します（10 @ARUN にして SAVE 0 すると電源オン自動起動で遊べます）。
- **ダウンロード**: `?"MJ GSP joyc_shot"`

```basic
10 'JoyC Shot
15 ?"MJ ROT 0":M5.DISP 2:WAIT 10
20 IF INKEY() GOTO 20
30 CLS:LED 0:LC 0,5:?"JOYC SHOT":LC 0,9:?"PUSH BTN"
40 LC 8,1:WAIT 15
45 IF BTN()=0&&IN(2)&&IN(3) WAIT 2:GOTO 45
50 CLS:D=0:S=0:X=4:Y=15:B=0:T=0:LC 0,1:?"--------";:LET [0],RND(9),RND(9),RND(9),2,9,5
60 T=(T+1)%12:LC X,Y:?" ";:IF B LC A,B:?" ";
70 X=X+(ANA(0)<340)-(ANA(0)>680):X=X+(X<0)-(X>8):Y=Y+(ANA(1)<340)-(ANA(1)>680):Y=Y+(Y<4)-(Y>16)
80 IF B B=B-1:IF B<2 B=0
90 J=BTN()+!IN(2)+!IN(3)+(ABS(ANA(2)-511)+ABS(ANA(3)-511)>200):IF B=0&&J A=X:B=Y-1:LED 1
100 K=4-(S>19)-(S>49)
110 FOR I=0 TO 2:E=[I]:F=[I+3]
120 IF I<2&&B&&A=E&&ABS(B-F)<2 LC E,F:?" ";:S=S+2:B=0:E=RND(9):F=2
130 IF T%K=0 LC E,F:?" ";:F=F+1:IF F>16 F=2:E=RND(9):S=S+(I<2)
140 D=D+(X=E&&Y=F&&I<2):IF X=E&&Y=F&&I=2 S=S+5:E=RND(9):F=2
150 [I]=E:[I+3]=F:LC E,F:?CHR$(35+(I=2));:NEXT:IF D GOTO 180
160 IF B LC A,B:?"|"; ELSE LED 0
170 LC X,Y:?"A";:LC 0,0:?"SCORE:";DEC$(S,3);:LC 8,1:WAIT 2:GOTO 60
180 LC X,Y:?"*";:LED 1:LC 0,6:?"GAME OVER":LC 0,9:?"PUSH BTN":WAIT 15:LED 0:GOTO 45
```

### 4-8. 外付け SPI 液晶 3 種切り替え（`ILI9341` / `ST7796` / `ILI9488`）
- **名称**: 外付け SPI 液晶ドライバ切り替え（ダイレクトコマンド）
- **説明**: 外付け液晶対応版（`*_ili9341` 系ファームウェア）において、接続した外部 SPI 液晶モジュールに合わせてドライバ（解像度・色形式）を切り替えます。
- **操作方法**: 使用する液晶に合わせて下記いずれかのコマンドを実行します。設定は NVS に保存され、自動で再起動して画面が表示されます（設定後は `M5.DISP 2` で全画面表示できます）。
- **ダウンロード**: ダイレクトコマンドのためダウンロード不要

```basic
?"MJ EXTLCD 0   ' ILI9341 (320x240)
?"MJ EXTLCD 1   ' ST7796  (480x320)
?"MJ EXTLCD 2   ' ILI9488 (480x320, 18bit)
```

### 4-9. 赤外線リモコン送受信（`MJ IR` / NEC・AEHA・SONY・学習再生）
- **名称**: 赤外線リモコン（内蔵 IR / M5Stack Unit IR `U002`）送受信
- **説明**: 内蔵 IR LED（Atom Lite / Matrix / StickC 系 / StickS3 / AtomS3 / Cardputer 等）および Grove 赤外線ユニット（`Unit IR U002`）を使い、NEC / AEHA（家電製品協会）/ SONY SIRC / RAW 形式の赤外線信号を送受信・学習再生（`REPLAY`）します。Grove ポートが `I2C`（CardKB 等）と共用している機種では、`?"MJ I2C OFF"` で I2C を解放するか、空いている GPIO に `?"MJ IR PIN <tx> <rx>"` で割り当てます（ピン設定は NVS に自動保存）。
- **操作方法**: 直接コマンドを実行するか、`?"MJ GSP ir_demo"` でサンプルを読み込み、`RUN` して本体ボタンを押すと NEC 送信をテストできます。
- **ダウンロード**: `?"MJ GSP ir_demo"`

```basic
' --- 送信テスト（内蔵IR搭載機: Atom Lite / StickC / Cardputer 等） ---
?"MJ IR                      ' 現在の TX/RX ピン設定と最終フレームを確認
?"MJ IR 20DF10EF             ' NEC 32bit をそのまま送信
?"MJ IR NEC2 00 45           ' Addr=0x00, Cmd=0x45 (自動反転付き標準NEC)
?"MJ IR AEHA 0220E00400000006 ' 家電協(AEHA) 形式を送信
?"MJ IR SONY A90 12          ' SONY SIRC (12bit / 40kHz) を送信

' --- Grove IR ユニット (U002) 等を使う場合の受信学習・再送例 ---
?"MJ I2C OFF                 ' Grove (SDA/SCL) を使うため I2C を解放
?"MJ IR GROVE                ' 機種標準の Grove TX/RX ピンへ切替
?"MJ IR RX 5000              ' 5秒待機してリモコン信号を受信・自動判別
?"MJ IR REPLAY               ' 直前に受信・学習した信号をそのまま再送信
```

### 4-9-2. テレビのチャンネル変更（内蔵 IR 版 / `tv_ch_in`）
- **名称**: テレビ チャンネル変更（内蔵 IR 送信）
- **対象機種**: M5Atom Lite / Matrix / AtomS3 / M5StickC / Plus / Plus2 / M5StickS3 / M5Cardputer 系
- **説明**: 内蔵 IR を使い、本体ボタン（`BTN`）を押すたびに **CH+** / **CH-** を交互に送信します（初期設定 `M=0` は SONY / Panasonic / 東芝REGZA の 3 社を連続送信するためそのまま試せます。キーボードの `1`〜`3` でメーカー固定、`0` で全社送信、`↑`/`+` と `↓`/`-` で明示操作も可能です）。
- **ダウンロード**: `?"MJ GSP tv_ch_in"`

```basic
NEW
10 'TV CH Remote (Built-in IR)
20 CLS:?"TV CH (BUILTIN IR)"
30 ?"MJ IR DEFAULT":?"MJ I2C ON"
40 M=0:D=0:?"0:ALL 1:SONY 2:PANA 3:REGZ"
50 ?"BTN:CH+/CH- KEY:0-3,+/-"
60 @LOOP
70 K=INKEY()
80 IF K>=48 && K<=51 M=K-48:?"M=";M
90 IF K=30 OR K=43 D=0:GSB @TX
100 IF K=31 OR K=45 D=1:GSB @TX
110 IF BTN() GSB @TX:D=1-D:WAIT 30
120 WAIT 2:GOTO @LOOP
200 @TX:LED 1:?"TX ";
210 IF D ?"CH-" ELSE ?"CH+"
220 IF M=0 OR M=1 GSB @SO
230 IF M=0 OR M=2 GSB @PA
240 IF M=0 OR M=3 GSB @RE
250 LED 0:RTN
300 @SO:IF D ?"MJ IR SONY 890 12" ELSE ?"MJ IR SONY 090 12"
310 RTN
320 @PA:IF D ?"MJ IR AEHA 40040100ACAD" ELSE ?"MJ IR AEHA 400401002C2D"
330 RTN
340 @RE:IF D ?"MJ IR 02FDF807" ELSE ?"MJ IR 02FDD827"
350 RTN
```

### 4-9-3. テレビのチャンネル変更＋学習再生（Grove Unit IR `U002` 版 / `tv_ch_grv`）
- **名称**: テレビ チャンネル変更＆学習リモコン（Grove `Unit IR U002`）
- **対象機種**: 全機種（M5GO / M5Stack Core / StickC / Atom / Stamp 等）
- **説明**: Grove Port.A（赤）に繋いだ `Unit IR (U002)` から CH+ / CH- を送信します（M5GO の黒 Port.B に繋ぐ場合は 30 行目を `?"MJ IR PIN 26 36"` に変更すると Port.A I2C を止めずに使えます）。さらに **`R` キー** を押すと手持ちのテレビリモコン信号を 5 秒待機で受信・学習し、以後は `BTN` でその信号をそのまま再送信できます（`0`〜`3` キーでプリセット送信へ戻せます）。
- **ダウンロード**: `?"MJ GSP tv_ch_grv"`

```basic
NEW
10 'TV CH Remote (Grove U002)
20 CLS:?"TV CH (GROVE U002)"
30 ?"MJ I2C OFF":?"MJ IR GROVE"
40 'M5GO PortB: ?"MJ IR PIN 26 36"
50 M=0:D=0:?"0:ALL 1:SONY 2:PANA 3:REGZ"
60 ?"BTN:TX R:LEARN KEY:0-3,+/-"
70 @LOOP
80 K=INKEY()
90 IF K>=48 && K<=51 M=K-48:?"M=";M
100 IF K=30 OR K=43 D=0:GSB @TX
110 IF K=31 OR K=45 D=1:GSB @TX
120 IF K=82 OR K=114 GSB @RX
130 IF BTN() GSB @TX:D=1-D:WAIT 30
140 WAIT 2:GOTO @LOOP
200 @TX:LED 1
210 IF M=4 ?"REPLAY":?"MJ IR REPLAY":LED 0:RTN
220 ?"TX ";:IF D ?"CH-" ELSE ?"CH+"
230 IF M=0 OR M=1 GSB @SO
240 IF M=0 OR M=2 GSB @PA
250 IF M=0 OR M=3 GSB @RE
260 LED 0:RTN
300 @SO:IF D ?"MJ IR SONY 890 12" ELSE ?"MJ IR SONY 090 12"
310 RTN
320 @PA:IF D ?"MJ IR AEHA 40040100ACAD" ELSE ?"MJ IR AEHA 400401002C2D"
330 RTN
340 @RE:IF D ?"MJ IR 02FDF807" ELSE ?"MJ IR 02FDD827"
350 RTN
400 @RX:?"PUSH REMOTE (5s)..."
410 ?"MJ IR RX 5000"
420 M=4:?"BTN=REPLAY (0-3:MAKER)":RTN
```

### 4-10. I2C デバイススキャン（`MJ I2C SCAN`）
- **名称**: I2C バス接続デバイススキャン
- **説明**: 本体の `SDA` / `SCL` 端子（Grove Port.A 等）に繋がっている I2C デバイスのアドレス（`0x03〜0x77`）を一覧表示します（CardKB は `0x5F` 等）。
- **ダウンロード**: `?"MJ GSP i2c_scan"`

```basic
NEW
10 'I2C Bus Scanner (MJ I2C SCAN)
20 CLS:?"I2C SCANNER"
30 ?"MJ I2C SCAN
40 ?"PUSH BTN TO RESCAN"
50 @LOOP
60 IF BTN() ?"MJ I2C SCAN":WAIT 30
70 WAIT 5:GOTO @LOOP
```

### <img src="images/core-color-128.png" height="24" align="absmiddle" alt=""> 4-11. M5Stack FACES 4パネル別サンプル（QWERTY / GameBoy / 電卓 / ジョイスティック）

#### ① FACES QWERTY キーボードテスト（`faces_kbd`）
- **説明**: `?"MJ FACES KBD"` を有効にし、打った文字と文字コード（ASCII・矢印・BS・Enter 等）を画面に表示します。
- **ダウンロード**: `?"MJ GSP faces_kbd"`

```basic
NEW
10 'FACES QWERTY Keyboard Test
20 CLS:?"MJ FACES KBD"
30 ?"=== FACES QWERTY TEST ==="
40 ?"TYPE KEYS (ESC=STOP)"
50 X=0:Y=3
60 @LOOP
70 K=INKEY():IF K=0 WAIT 1:GOTO @LOOP
80 BEEP 30,2
90 LC 0,2:?"CODE:";K;"  CHAR:";
100 IF K>=32 && K<=126 ?CHR$(K);" "; ELSE ?"[CTL]";
110 IF K=10 X=0:Y=Y+1:GOTO @CHK
120 IF K=8 && X>0 X=X-1:LC X,Y:?" ";:GOTO @LOOP
130 IF K=28 && X>0 X=X-1:GOTO @LOOP
140 IF K=29 && X<31 X=X+1:GOTO @LOOP
150 IF K=30 && Y>3 Y=Y-1:GOTO @LOOP
160 IF K=31 && Y<22 Y=Y+1:GOTO @LOOP
170 IF K>=32 && K<=126 LC X,Y:?CHR$(K);:X=X+1
180 @CHK:IF X>=32 X=0:Y=Y+1
190 IF Y>=23 CLS:?"TYPE KEYS (ESC=STOP)":Y=3
200 GOTO @LOOP
```

#### ② FACES GameBoy ゲーム＆ボタンテスト（`faces_gb`）
- **説明**: `?"MJ FACES GBKEY"` に切り替え、十字キー（`!IN(1..4)`）でキャラを動かして `*` を集めます。A / B / SELECT / START（`START` でスコアリセット、`SELECT` で `*` 再配置）の **全 8 ボタン** に反応し、押したボタンが上段の `LAST:` に表示されます。
- **ダウンロード**: `?"MJ GSP faces_gb"`

```basic
NEW
10 'FACES GameBoy 8-Button Test
20 CLS:?"MJ FACES GBKEY"
30 X=15:Y=12:S=0:A=RND(30)+1:B=RND(18)+4:Z=0
40 @LOOP
50 U=!IN(1):D=!IN(2):L=!IN(3):R=!IN(4):F=BTN()
60 FOR I=0 TO 7:K=INKEY():IF K GSB @KEY
70 NEXT
80 LC 0,0:?"FACES GB  SC:";S;" LAST:";:IF Z ?CHR$(Z);"  "; ELSE ?"-  ";
90 LC 0,1:?"U:";U;" D:";D;" L:";L;" R:";R;" BTN:";F;" "
100 LC X,Y:?" ";
110 X=X+R-L:Y=Y+D-U
120 IF X<1 X=1
130 IF X>30 X=30
140 IF Y<3 Y=3
150 IF Y>22 Y=22
160 LC A,B:?"*";
170 LC X,Y:?CHR$(236);
180 IF X=A && Y=B S=S+1:BEEP 10,4:A=RND(30)+1:B=RND(18)+4
190 WAIT 3:GOTO @LOOP
200 @KEY
210 IF K=32 Z=65:BEEP 5,3:RTN
220 IF K=66 Z=66:BEEP 20,3:RTN
230 IF K=90 Z=83:BEEP 30,3:LC A,B:?" ";:A=RND(30)+1:B=RND(18)+4:RTN
240 IF K=10 Z=84:BEEP 40,5:S=0:LC 10,11:?"RESET!":WAIT 15:CLS
250 RTN
```

#### ③ FACES 電卓パネル（`faces_calc`）
- **説明**: `?"MJ FACES KBD"` で電卓パネル（`0-9`, `+`, `-`, `*`, `/`, `=`, `C`）から 4 則演算を行うテストプログラムです（押したキーの ASCII コードも下部に表示されます）。
- **ダウンロード**: `?"MJ GSP faces_calc"`

```basic
NEW
10 'FACES Calculator Test
20 CLS:?"MJ FACES KBD"
30 A=0:N=0:O=0:F=0
40 LC 0,0:?"=== FACES CALCULATOR ==="
50 LC 0,1:?"KEYS: 0-9 + - * / = C"
60 @DRAW
70 LC 0,3:?"[ ";
80 IF F ?N; ELSE ?A;
90 ?" ] ";:IF O ?CHR$(O); ELSE ?" ";
100 ?"              "
110 @LOOP
120 K=INKEY():IF K=0 WAIT 1:GOTO @LOOP
130 BEEP 35,2:LC 0,6:?"KEY:";K;" ";
140 IF K>=32 && K<=126 ?CHR$(K);" "; ELSE ?"[CTL]";
150 IF K>=48 && K<=57 GSB @NUM:GOTO @DRAW
160 IF K=43 OR K=45 OR K=42 OR K=47 GSB @OP:GOTO @DRAW
170 IF K=61 OR K=10 GSB @EQ:GOTO @DRAW
180 IF K=67 OR K=99 OR K=65 OR K=97 OR K=8 A=0:N=0:O=0:F=0:LC 0,5:?"          ":GOTO @DRAW
190 GOTO @LOOP
300 @NUM
310 IF F=0 N=0:F=1
320 IF N<3200 N=N*10+(K-48)
330 RTN
340 @OP
350 IF F GSB @DO ELSE O=K:RTN
360 O=K:N=0:F=0:RTN
370 @EQ
380 IF F=0 && O=0 RTN
390 GSB @DO:O=0:N=0:F=0:RTN
400 @DO
410 IF O=0 A=N:RTN
420 IF O=43 A=A+N:RTN
430 IF O=45 A=A-N:RTN
440 IF O=42 A=A*N:RTN
450 IF O<>47 RTN
460 IF N<>0 A=A/N ELSE LC 0,5:?"DIV BY 0!":BEEP 50,10
470 RTN
```

#### ④ FACES ジョイスティック（`0x5E` / `faces_joy`）
- **説明**: 自動検出された FACES Joystick の `ANA(0)`（X）、`ANA(1)`（Y）、押込ボタン（`!IN(2)` / `BTN()`）を画面の十字カーソル `+` と数値で表示します。スティックを押し込むと軌跡（お絵かき）モードの ON / リセットが切り替わります。
- **ダウンロード**: `?"MJ GSP faces_joy"`

```basic
NEW
10 'FACES Joystick Test (0x5E)
20 CLS:?"=== FACES JOYSTICK (0x5E) ==="
30 ?"PUSH=PEN/CLR  ESC=STOP"
40 P=15:Q=12:E=0
50 @LOOP
60 X=ANA(0):Y=ANA(1):B=(!IN(2)+BTN())>0
70 LC 0,1:?"X:";X;"  Y:";Y;"  PUSH:";B;"  "
80 U=1+X*29/1023:V=3+Y*19/1023
90 IF U<>P OR V<>Q GSB @MV
100 LC U,V:?"+";:P=U:Q=V
110 IF B GSB @PUSH
120 WAIT 2:GOTO @LOOP
200 @MV:LC P,Q:IF E ?"."; ELSE ?" ";
210 RTN
300 @PUSH:BEEP 15,3:E=1-E
310 IF E=0 CLS:?"=== FACES JOYSTICK (0x5E) ===":?"PUSH=PEN/CLR  ESC=STOP":LC U,V:?"+";
320 WAIT 15:RTN
```

### 4-12. M5 ENV ユニット温湿度・気圧モニター（`MJ ENV` / `env_demo`）
- **名称**: M5 ENV ユニット温湿度・気圧モニター
- **説明**: Grove I2C に繋いだ初代 ENV ユニット（`DHT12 0x5C` + `BMP280 0x76`）や ENV II（`SHT30+BMP280`）から、約 3 秒おき（または `BTN` 押下時）に温度・湿度・気圧を読み取って表示します。
- **ダウンロード**: `?"MJ GSP env_demo"`

```basic
NEW
10 'M5 ENV Sensor Demo (MJ ENV)
20 CLS:?"=== M5 ENV MONITOR ==="
30 ?"BTN=NOW (ESC TO STOP)"
40 @LOOP
50 ?"MJ ENV"
60 FOR I=0 TO 48
70 K=INKEY():IF K ?CHR$(K);:IF K=10 I=48
80 IF K=0 WAIT 1
90 NEXT
100 FOR W=0 TO 35:IF BTN() W=35
110 WAIT 5:NEXT
120 GOTO @LOOP
```

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-13. ATOMIC GPS Base NMEA 生データモニター（`gps_mon`）
- **名称**: ATOMIC GPS Base NMEA 生データモニター
- **説明**: M5Atom Lite ＋ ATOMIC GPS Base（非 v2.0 系、`GPS TX → G22`）から届く生の NMEA-0183 センテンスを受信表示します。受信ごとに LED が青⇔シアンで切り替わり、`BTN()` 押下で `UART 0,0` を実行して綺麗に終了します。
- **ダウンロード**: `?"MJ GSP gps_mon"`

```basic
NEW
10 'Atomic GPS NMEA Monitor
20 ?"MJ PIN UART 21 22":WAIT 5:FOR I=0 TO 15:K=INKEY():NEXT
30 ?"GPS MONITOR (BTN=STOP)":BPS 9600:UART 0,1:F=0
40 @LP:IF BTN() UART 0,0:LED 0:?"GPS STOP":END
50 K=INKEY():IF K=0 GOTO @LP
60 IF K=36 F=!F:LED 4+F*2
70 ?CHR$(K);:GOTO @LP
```

### <img src="images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-14. ATOMIC GPS Base Google マップ座標モニター（`gps_map`）
- **名称**: ATOMIC GPS Base Google マップ座標モニター（5秒おき）
- **説明**: M5Atom Lite ＋ ATOMIC GPS Base の `$GNRMC` を解析し、5 秒おきに測位状態（`A`/`V`）・JST 時刻・Google マップにそのまま貼り付けられる **10進数緯度経度（小数点以下6桁）** を表示します（LED は未測位 `V`=青 / 測位 `A`=緑、本体ボタンで停止）。
- **ダウンロード**: `?"MJ GSP gps_map"`

```basic
NEW
10 'GPS Map 5s (Atomic GPS Base)
20 ?"MJ PIN UART 21 22":WAIT 5:CLK:BPS 9600:UART 0,1:A=#700:N=4
30 @LP:IF BTN() UART 0,0:LED 0:END
40 K=INKEY():IF K=10 GSB @P:P=0:GOTO @LP
50 IF K>31 IF P<110 POKE A+P,K:P=P+1
60 GOTO @LP
70 @P:IF P<10||PEEK(A+3)!=82||PEEK(A+5)!=67 RTN
80 C=0:[12]=0:FOR I=0 TO P-1:IF PEEK(A+I)=44 IF C<9 C=C+1:[10+C]=I+1
90 NEXT:IF ![12] RTN
100 S=PEEK(A+[12]):LED 4-(S=65)*2:N=(N+1)%5:IF N RTN
110 ?CHR$(S);" ";:IF [12]-[11]>6 GSB @T ELSE ?"--:--:--";
120 IF S!=65 ?" WAIT FIX":RTN
130 ?" ";:IF PEEK(A+[14])=83 ?"-";
140 X=[13]:Y=[14]-1:GSB @L:?",";:IF PEEK(A+[16])=87 ?"-";
150 X=[15]:Y=[16]-1:GSB @L:?:RTN
160 @T:U=[11]:?DEC$((PEEK(A+U)*10+PEEK(A+U+1)-519)%24,2);
170 FOR I=2 TO 5:IF I%2=0 ?":";
180 ?CHR$(PEEK(A+U+I));:NEXT:RTN
190 @L:Z=0:FOR I=X TO Y-1:IF PEEK(A+I)=46 Z=I
200 NEXT:IF Z<X+3 ?"0";:RTN
210 FOR I=X TO Z-3:?CHR$(PEEK(A+I));:NEXT:".";:R=PEEK(A+Z-2)*10+PEEK(A+Z-1)-528
220 FOR I=1 TO 6:W=0:IF Z+I<Y W=PEEK(A+Z+I)-48
230 R=R*10+W:?R/60;:R=R%60:NEXT:RTN
```
