# 環境変数リファレンス

Hagane COBOL で使用される環境変数について説明します。

## コンパイラ設定

準備中

## ランタイム設定

以下のランタイム設定は、JVM内でCOBOLランタイムが初期化されるときに1回だけ読み込まれ、
そのJVMのすべてのスレッドに適用されます。スレッドごとに異なる値を設定することはできません。
ただし`COB_SWITCH_1`〜`COB_SWITCH_8`は例外で、実行単位ごと、すなわちスレッドごとに読み込まれます。
[マルチスレッドのJavaアプリケーションから変換後のプログラムを呼び出す](./multithreading_JP.md)を参照してください。

### 一般設定

#### COB_DATE

実行時の日付を固定するための環境変数です。

- **形式**: `YYYY/MM/DD`
- **例**: `COB_DATE=2024/01/15`
- **用途**: `CURRENT-DATE` などの組み込み関数が返す日付を固定できます。テストや再現性のある実行に便利です。
- **注意**: 固定されるのは日付のみです。`FUNCTION CURRENT-DATE` が返す時刻部分とGMTオフセットは評価のたびにシステムクロックから取得されるため、プログラムの実行中も進み続けます。したがってGMTオフセットは、固定した日付の当時のものではなく現在有効なものになります。たとえば `TZ=Asia/Tokyo` かつ `COB_DATE=1880/01/01` の場合、`FUNCTION CURRENT-DATE` が返すのは1880年当時の `+0918` ではなく `+0900` です。
- **日付の正規化**: 指定した月に存在しない日は、opensource COBOL と同様に翌月へ繰り越されます。`COB_DATE=2026/02/30` は 2026/03/02 として扱われ、2026年は平年であるため `COB_DATE=2026/02/29` は 2026/03/01 として扱われます。`COB_DATE=2024/02/29` は実在する日付なのでそのまま使用されます。
- **不正な値**: `YYYY/MM/DD` の形式に合致しない値、1〜12の範囲外の月、1〜31の範囲外の日、および年 `0000` を指定した場合は、標準エラー出力に `Warning: COB_DATE format invalid, ignored.` を出力し、実際の日付を使用します。`COB_DATE=2026/13/01`, `COB_DATE=2026/99/99`, `COB_DATE=2026/00/00` はいずれもこの扱いになります。

**サンプルプログラム**

`ACCEPT FROM DATE YYYYMMDD` と `FUNCTION CURRENT-DATE` の両方で取得した日付を表示するプログラムです。`COB_DATE` を設定すると、どちらの方法で取得した日付も固定値になります。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobdate.
       DATA             DIVISION.
       WORKING-STORAGE  SECTION.
       01  DATE-YMD.
         03  DATE-YYYY PIC X(4).
         03  DATE-MM   PIC X(2).
         03  DATE-DD   PIC X(2).
       01  CURR-DATE.
         03  CURR-YYYY PIC X(4).
         03  CURR-MM   PIC X(2).
         03  CURR-DD   PIC X(2).
         03  FILLER    PIC X(13).
       PROCEDURE        DIVISION.
           ACCEPT DATE-YMD FROM DATE YYYYMMDD.
           DISPLAY "ACCEPT FROM DATE: " DATE-YMD.
           MOVE FUNCTION CURRENT-DATE TO CURR-DATE.
           DISPLAY "CURRENT-DATE:     "
               CURR-YYYY CURR-MM CURR-DD.
           STOP RUN.
```

実行例:

```bash
$ cobj cobdate.cbl

# 環境変数なし（今日の日付が表示される）
$ java cobdate
ACCEPT FROM DATE: 20260227
CURRENT-DATE:     20260227

# COB_DATE を設定（日付が固定される）
$ COB_DATE=1970/01/02 java cobdate
ACCEPT FROM DATE: 19700102
CURRENT-DATE:     19700102

# 存在しない日は翌月に繰り越される
$ COB_DATE=2026/02/30 java cobdate
ACCEPT FROM DATE: 20260302
CURRENT-DATE:     20260302

# 範囲外の値は警告を出力して無視される（今日の日付が表示される）
$ COB_DATE=2026/13/01 java cobdate
Warning: COB_DATE format invalid, ignored.
ACCEPT FROM DATE: 20260227
CURRENT-DATE:     20260227
```

#### COB_VERBOSE

詳細なデバッグ情報を出力するかどうかを制御します。

- **値**: `Y` または `y` で有効化
- **例**: `COB_VERBOSE=Y`
- **用途**: ランタイムの動作を詳細に確認したい場合に使用します。

**サンプルプログラム**

SORT処理を行うプログラムです。`COB_VERBOSE=Y` を設定すると、SORT完了時にレコード数などの情報が標準出力に表示されます。

```cobol
       IDENTIFICATION       DIVISION.
       PROGRAM-ID.          cobverbose.
       ENVIRONMENT          DIVISION.
       INPUT-OUTPUT         SECTION.
       FILE-CONTROL.
           SELECT SORT-FILE  ASSIGN TO "S01"
               ORGANIZATION SEQUENTIAL.
           SELECT INPUT-FILE  ASSIGN TO "./sort-input.txt".
           SELECT OUTPUT-FILE ASSIGN TO "./sort-output.txt".
       DATA                 DIVISION.
       FILE                 SECTION.
       SD SORT-FILE.
       01 SORT-REC.
          02 SORT-KEY  PIC XX.
          02 SORT-DATA PIC XX.
       FD INPUT-FILE.
       01 INPUT-REC.
          02 XFLD1   PIC X(2).
          02 XFLD2   PIC X(2).
       FD OUTPUT-FILE.
       01 OUTPUT-REC.
          02 XFLD1   PIC X(2).
          02 XFLD2   PIC X(2).
       PROCEDURE            DIVISION.
          SORT SORT-FILE ON ASCENDING KEY SORT-KEY
             USING INPUT-FILE
             GIVING OUTPUT-FILE.
          STOP RUN.
```

実行例:

```bash
$ cobj cobverbose.cbl

# 入力ファイルを作成（3レコード x 4バイト: キー2バイト + データ2バイト）
$ printf "11CC33AA22BB" > sort-input.txt

# 環境変数なし（メッセージなし）
$ java cobverbose

# COB_VERBOSE=Y を設定（SORT完了メッセージが表示される）
$ COB_VERBOSE=Y java cobverbose
libcobj: END OF SORT/MERGE, RECORD=3.
```

#### COB_TERMINAL_ENCODING

DISPLAY文およびACCEPT文で使用するターミナルのエンコーディングを指定します。

- **値**: `UTF-8` または `UTF8`（デフォルトは Shift_JIS）
- **例**: `COB_TERMINAL_ENCODING=UTF-8`
- **用途**: UTF-8環境でのターミナル入出力に使用します。

#### COB_SWITCH_1 〜 COB_SWITCH_8

COBOLプログラム内で参照できるスイッチの初期値を設定します。

- **値**: `ON` で有効化（それ以外は無効）
- **例**: `COB_SWITCH_1=ON`
- **用途**: プログラムの動作を切り替えるためのフラグとして使用します。

**サンプルプログラム**

SPECIAL-NAMESで定義した SWITCH-1 と SWITCH-2 の状態を IF 文で判定して表示するプログラムです。環境変数 `COB_SWITCH_1`, `COB_SWITCH_2` で各スイッチの初期値を ON/OFF に設定できます。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobswitch.
       ENVIRONMENT DIVISION.
       CONFIGURATION SECTION.
       SPECIAL-NAMES.
           SWITCH-1 IS SW1
             ON STATUS IS SWIT1-ON
             OFF STATUS IS SWIT1-OFF
           SWITCH-2 IS SW2
             ON STATUS IS SWIT2-ON
             OFF STATUS IS SWIT2-OFF.
       DATA             DIVISION.
       WORKING-STORAGE  SECTION.
       PROCEDURE        DIVISION.
           DISPLAY "SWITCH-1: " NO ADVANCING.
           IF SWIT1-ON
              DISPLAY "ON"
           ELSE
              DISPLAY "OFF"
           END-IF.
           DISPLAY "SWITCH-2: " NO ADVANCING.
           IF SWIT2-ON
              DISPLAY "ON"
           ELSE
              DISPLAY "OFF"
           END-IF.
           STOP RUN.
```

実行例:

```bash
$ cobj cobswitch.cbl

$ COB_SWITCH_1=ON COB_SWITCH_2=OFF java cobswitch
SWITCH-1: ON
SWITCH-2: OFF

$ COB_SWITCH_1=OFF COB_SWITCH_2=ON java cobswitch
SWITCH-1: OFF
SWITCH-2: ON
```

### ファイル入出力

#### COB_FILE_PATH

ファイルを検索するデフォルトのディレクトリパスを指定します。

- **例**: `COB_FILE_PATH=/data/cobol/files`
- **用途**: SELECT句で指定されたファイル名に対して、このパスを基準に検索します。

**サンプルプログラム**

`SELECT TEST-FILE ASSIGN "PATHTEST"` で定義されたファイルに書き込むプログラムです。`COB_FILE_PATH` を設定すると、ファイルの作成先ディレクトリが変わります。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobfilepath.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN "PATHTEST".
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(4).
       PROCEDURE        DIVISION.
           OPEN OUTPUT TEST-FILE.
           MOVE "DATA" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           DISPLAY "File created successfully.".
           STOP RUN.
```

実行例:

```bash
$ cobj cobfilepath.cbl

# 環境変数なし（カレントディレクトリに PATHTEST が作成される）
$ java cobfilepath
File created successfully.
$ ls PATHTEST
PATHTEST

# COB_FILE_PATH を設定（subdir/PATHTEST が作成される）
$ mkdir -p subdir
$ COB_FILE_PATH=subdir java cobfilepath
File created successfully.
$ ls subdir/PATHTEST
subdir/PATHTEST
```

#### DD_ファイル名 / dd_ファイル名

特定のファイルに対して実際のファイルパスを指定します。

- **形式**: `DD_<ファイル名>=<実際のパス>` または `dd_<ファイル名>=<実際のパス>`
- **例**: `DD_MASTER=/data/master.dat`
- **用途**: COBOLプログラム内のファイル名を実行時に別のパスにマッピングできます。

**サンプルプログラム**

`SELECT TEST-FILE ASSIGN "MYDATA"` でファイルを定義しています。環境変数 `DD_MYDATA` を設定すると、論理名 `MYDATA` が指定したパスにマッピングされます。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      ddfilename.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN "MYDATA".
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(4).
       PROCEDURE        DIVISION.
           OPEN OUTPUT TEST-FILE.
           MOVE "DATA" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           DISPLAY "File created successfully.".
           STOP RUN.
```

実行例:

```bash
$ cobj ddfilename.cbl

# 環境変数なし（MYDATA というファイルが作成される）
$ java ddfilename
File created successfully.
$ ls MYDATA
MYDATA

# DD_MYDATA を設定（actual-output.dat にマッピングされる）
$ DD_MYDATA=actual-output.dat java ddfilename
File created successfully.
$ ls actual-output.dat
actual-output.dat
```

#### COB_SYNC

WRITE文、REWRITE文、DELETE文が成功した直後にファイルのflush（バッファの書き出し）を実行するかどうかを制御します。

- **値**: `Y` または `y` で有効化（flush を実行）、`P` または `p` でも有効化
- **例**: `COB_SYNC=Y`
- **用途**: 各書き込み操作の直後にバッファをディスクに書き出すことで、異常終了時のデータ損失を軽減できます。ただし、操作ごとにflushが発生するためパフォーマンスは低下します。

#### COB_LS_NULLS

準備中

#### COB_LS_FIXED

行順編成ファイルを固定長として扱うかどうかを制御します。

- **値**: `Y` または `y` で有効化
- **用途**: 行順編成ファイルのレコード長の扱いを指定します。

**サンプルプログラム**

`ORGANIZATION LINE SEQUENTIAL` のファイルに `PIC X(20)` のレコードへ `"AB"` を書き込むプログラムです。通常は末尾の空白がトリムされますが、`COB_LS_FIXED=Y` を設定すると固定長（20バイト + 改行）で書き込まれます。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      coblsfixed.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN       "./ls-test-output.txt"
                        ORGANIZATION LINE SEQUENTIAL.
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(20).
       PROCEDURE        DIVISION.
           OPEN OUTPUT TEST-FILE.
           MOVE "AB" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           DISPLAY "File written.".
           STOP RUN.
```

実行例:

```bash
$ cobj coblsfixed.cbl

# 環境変数なし（末尾空白がトリムされ、"AB" + 改行 = 3バイト）
$ java coblsfixed
File written.
$ wc -c < ls-test-output.txt
3

# COB_LS_FIXED=Y を設定（固定長20バイト + 改行 = 21バイト）
$ COB_LS_FIXED=Y java coblsfixed
File written.
$ wc -c < ls-test-output.txt
21
```

#### COB_VARSEQ_FORMAT

可変長レコードの `SEQUENTIAL` ファイルで、各レコードの前に書き込むレコード長の形式を指定します。

- **値**: `0`、`1`、`2`、`3` のいずれか（デフォルト: `1`）
- **例**: `COB_VARSEQ_FORMAT=0`
- **用途**: デフォルトが `0` である opensource COBOL や GnuCOBOL とファイルを受け渡しできます。

| 値 | 各レコードの前のレコード長 |
|---|---|
| `0` | 2バイトのビッグエンディアン + NUL 2バイト（opensource COBOL と GnuCOBOL のデフォルト） |
| `1` | 4バイトのビッグエンディアン（Hagane COBOL のデフォルト） |
| `2` | 4バイト、実行環境のバイトオーダー |
| `3` | 2バイトのビッグエンディアン |

この設定は読み込みと書き込みの両方に、プログラムが使う可変長レコードの `SEQUENTIAL` ファイル全てに適用されます。形式はファイルに記録されないため、書き込んだときと同じ値で読み込む必要があります。固定長レコードのファイルや他のファイル編成には影響しません。`0` と `3` では、65535バイトを超えるレコードの `WRITE` はファイルステータス44で失敗します。`0`〜`3` 以外の値を指定した場合は、標準エラー出力に警告を出力してデフォルト値を使用します。

#### OC_IO_CREATES

I-O モードでファイルを開く際に、ファイルが存在しない場合に自動作成するかどうかを制御します。

- **値**: `yes` で有効化
- **例**: `OC_IO_CREATES=yes`
- **用途**: OPEN I-O時にファイルが存在しない場合の挙動を制御します。

**サンプルプログラム**

存在しないファイルに対して `OPEN I-O` を実行し、FILE STATUS を確認するプログラムです。通常はステータス `35`（ファイルが存在しない）になりますが、`OC_IO_CREATES=yes` を設定するとファイルが自動作成されステータス `00` になります。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      ociocreates.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN       "./TEST-IO-FILE"
                        ORGANIZATION SEQUENTIAL
                        FILE STATUS  F-STATUS.
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-RECORD.
         03 TEST-KEY    PIC 9(10).
       WORKING-STORAGE  SECTION.
       77 F-STATUS      PIC X(02).
       PROCEDURE DIVISION.
           OPEN I-O TEST-FILE.
           DISPLAY "FILE STATUS: " F-STATUS.
           CLOSE TEST-FILE.
           STOP RUN.
```

実行例:

```bash
$ cobj ociocreates.cbl

# 環境変数なし（ファイルが存在しないためステータス 35）
$ java ociocreates
FILE STATUS: 35

# OC_IO_CREATES=yes を設定（ファイルが自動作成されステータス 00）
$ OC_IO_CREATES=yes java ociocreates
FILE STATUS: 00
```

#### OC_EXTEND_CREATES

EXTEND モードでファイルを開く際に、ファイルが存在しない場合に自動作成するかどうかを制御します。

- **値**: `yes` で有効化
- **例**: `OC_EXTEND_CREATES=yes`
- **用途**: OPEN EXTEND時にファイルが存在しない場合の挙動を制御します。

**サンプルプログラム**

存在しないファイルに対して `OPEN EXTEND` を実行し、FILE STATUS を確認するプログラムです。OC_IO_CREATES と同様に、`OC_EXTEND_CREATES=yes` を設定するとファイルが自動作成されます。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      ocextcreates.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN       "./TEST-EXT-FILE"
                        ORGANIZATION SEQUENTIAL
                        FILE STATUS  F-STATUS.
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-RECORD.
         03 TEST-KEY    PIC 9(10).
       WORKING-STORAGE  SECTION.
       77 F-STATUS      PIC X(02).
       PROCEDURE DIVISION.
           OPEN EXTEND TEST-FILE.
           DISPLAY "FILE STATUS: " F-STATUS.
           CLOSE TEST-FILE.
           STOP RUN.
```

実行例:

```bash
$ cobj ocextcreates.cbl

# 環境変数なし（ファイルが存在しないためステータス 35）
$ java ocextcreates
FILE STATUS: 35

# OC_EXTEND_CREATES=yes を設定（ファイルが自動作成されステータス 00）
$ OC_EXTEND_CREATES=yes java ocextcreates
FILE STATUS: 00
```

#### COB_FILE_SEQ_WRITE_BUFFER_SIZE

順編成ファイルの書き込みバッファサイズを指定します。

- **値**: 0以上の整数（デフォルト: 10）
- **例**: `COB_FILE_SEQ_WRITE_BUFFER_SIZE=100`
- **用途**: 書き込みパフォーマンスを調整できます。

値は一度にバッファリングするレコード数です。バッファのバイト数は、この値に最大レコード長を掛けた値になります(オープン中のファイル1件あたり64MBが上限)。`0` を指定するとバッファリングは無効になり、レコードは1件ずつ書き込まれます。0以上の整数として解釈できない値を指定した場合は、標準エラー出力に警告を出力してデフォルト値を使用します。バッファは `SEQUENTIAL` または `LINE SEQUENTIAL` のファイルを `OUTPUT` あるいは `EXTEND` で開いたときに使用されます。値を大きくするとシステムコールの回数が減り `WRITE` が高速になりますが、オープン中のファイルごとに使用するメモリが増加します。

#### COB_FILE_SEQ_READ_BUFFER_SIZE

順編成ファイルの読み込みバッファサイズを指定します。

- **値**: 0以上の整数（デフォルト: 10）
- **例**: `COB_FILE_SEQ_READ_BUFFER_SIZE=100`
- **用途**: 読み込みパフォーマンスを調整できます。

値は一度に読み込むレコード数です。バッファのバイト数は、この値に最大レコード長を掛けた値になります(オープン中のファイル1件あたり64MBが上限)。行順編成では改行文字、可変長の順編成では2バイトまたは4バイトのレコード長（`COB_VARSEQ_FORMAT` を参照）が別途必要になるため、実際に一度に読み込めるレコード数は指定した値の目安と考えてください。`0` を指定するとバッファリングは無効になり、レコードは1件ずつ読み込まれます。0以上の整数として解釈できない値を指定した場合は、標準エラー出力に警告を出力してデフォルト値を使用します。バッファは `SEQUENTIAL` または `LINE SEQUENTIAL` のファイルを `INPUT` で開いたときに使用されます。ただし `/dev/` 以下のファイルは、先読みによって `ACCEPT` や同じファイル記述子を共有する他のプロセスが読むはずの入力を消費してしまうため、バッファを使用しません。値を大きくするとシステムコールの回数が減り `READ` が高速になりますが、オープン中のファイルごとに使用するメモリが増加します。

#### COB_FILE_IDX_COMMIT_INTERVAL

`OUTPUT` で開いた索引編成ファイルへの `WRITE` をコミットする間隔を指定します。

- **値**: 0以上の整数 または `INF`（デフォルト: `INF`）
- **例**: `COB_FILE_IDX_COMMIT_INTERVAL=100000`
- **用途**: 索引編成ファイルの書き込み中にクラッシュした場合に失われるレコード数の上限を設定できます。

`OUTPUT` で開いた索引編成ファイルは排他ロックされ、`CLOSE` まで実行されるのは `WRITE` だけであるため、バックエンドのSQLiteトランザクションを `WRITE` のたびにコミットする必要はありません。デフォルトの `INF`（大文字小文字不問）では途中のコミットを一切行わず、プログラムが `COMMIT` 文を実行した時点とファイルをクローズした時点でレコードが確定します。コミットの時点をプログラムが決められるようにするのが COBOL の `COMMIT` 文の役割だからです。整数を指定すると、その件数の `WRITE` が成功するごとにランタイムが自分でコミットします。`CLOSE` 前にプロセスが強制終了・クラッシュした場合に失われるレコードをその件数までに抑えられますが、コミット1回ごとにfsyncのコストがかかります。`0` は `1` と同じ扱いで、`WRITE` のたびにコミットします。0以上の整数とも `INF` とも解釈できない値を指定した場合は、標準エラー出力に警告を出力してデフォルト値を使用します。

`CLOSE` せずに `STOP RUN` に到達したプログラムでレコードが失われることはありません。開いたままのファイルは警告を出力した上で暗黙的にクローズされ、レコードがコミットされます。`ROLLBACK` 文を実行すると、最後のコミット以降に書き込んだレコードは取り消されます。`INPUT`・`I-O`・`EXTEND` で開いたファイルには影響しません。重複キーの検出（ファイルステータス21/22）にも影響はなく、従来通り `WRITE` のたびに行われます。

#### COB_IO_ASSUME_REWRITE

REWRITEの前にREADが必要かどうかの動作を制御します。

- **値**: `Y` または `y` で有効化
- **例**: `COB_IO_ASSUME_REWRITE=Y`
- **用途**: READなしでREWRITEを許可する場合に使用します。

**サンプルプログラム**

3レコード（各4バイト）のファイルを `OPEN I-O` で開き、2レコード目まで READ した後に `WRITE` を実行するプログラムです。`COB_IO_ASSUME_REWRITE=Y` を設定すると、`WRITE` が `REWRITE` として動作し、2レコード目が上書きされます。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobrewrite.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN "TEST-REWRITE".
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(4).
       PROCEDURE        DIVISION.
           OPEN I-O TEST-FILE.
           READ  TEST-FILE.
           READ  TEST-FILE.
           MOVE  "AAAA" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           STOP RUN.
```

実行例:

```bash
$ cobj cobrewrite.cbl

# 入力ファイルを作成（3レコード x 4バイト: "0000", "1111", "2222"）
$ printf "000011112222" > TEST-REWRITE

# COB_IO_ASSUME_REWRITE=Y を設定して実行
$ COB_IO_ASSUME_REWRITE=Y java cobrewrite

# 2レコード目が "AAAA" に上書きされている
$ cat TEST-REWRITE
0000AAAA2222
```

### 一時ファイル

#### TMPDIR / TMP / TEMP

ソート処理などで使用する一時ファイルのディレクトリを指定します。

- **優先順位**: `TMPDIR` > `TMP` > `TEMP`
- **例**: `TMPDIR=/tmp/cobol`
- **用途**: ソートや一時ファイルの作成場所を指定します。

### プログラム呼び出し

#### COB_LOAD_CASE

準備中

#### COB_LIBRARY_PATH

CALL文で呼び出されるプログラムを検索するパスを指定するための環境変数です。

- **注意**: 現在の実装では、設定された値は内部変数に格納されますが、プログラム検索時に参照されないため、動作に影響を与えません。

#### COB_PACKAGE_PATH

CALL文で呼び出されるJavaクラスのパッケージパスを指定します。

- **例**: `COB_PACKAGE_PATH=com.example.cobol`
- **用途**: Javaパッケージ構造でのプログラム検索に使用します。

#### COB_PRE_LOAD

プログラム開始時に事前ロードするモジュールを指定します。

- **注意**: 現在未実装

### 数値処理

#### COB_NIBBLE_C_UNSIGNED

符号なしパック10進数のニブル値に関する処理を制御します。

- **値**: `Y` または `y` で有効化
- **例**: `COB_NIBBLE_C_UNSIGNED=Y`
- **用途**: 特定のCOBOL方言との互換性のために使用します。

**サンプルプログラム**

`S9(2) COMP-3`（符号付き）と `9(2) COMP-3`（符号なし）の REDEFINES を使い、`IS NUMERIC` テストの結果を表示するプログラムです。通常は符号付きフィールドのみが NUMERIC と判定されますが、`COB_NIBBLE_C_UNSIGNED=Y` を設定するとニブルCが符号なしとして扱われ、符号なしフィールドも NUMERIC と判定されます。

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobnibble.
       DATA             DIVISION.
       WORKING-STORAGE  SECTION.
       01  UNI01.
         03 SIGNED01.
           05 SDEC01 PIC S9(2) COMP-3.
         03 UNSIGNED01 REDEFINES SIGNED01.
           05 UDEC01 PIC  9(2) COMP-3.
       PROCEDURE        DIVISION.
           MOVE 1 TO SDEC01.
           IF SDEC01 IS NUMERIC THEN
               DISPLAY "Signed:   NUMERIC"
           ELSE
               DISPLAY "Signed:   NOT NUMERIC"
           END-IF.
           IF UDEC01 IS NUMERIC THEN
               DISPLAY "Unsigned: NUMERIC"
           ELSE
               DISPLAY "Unsigned: NOT NUMERIC"
           END-IF.
           STOP RUN.
```

実行例:

```bash
$ cobj cobnibble.cbl

# 環境変数なし（符号付きのみ NUMERIC と判定される）
$ java cobnibble
Signed:   NUMERIC
Unsigned: NOT NUMERIC

# COB_NIBBLE_C_UNSIGNED=Y を設定（両方 NUMERIC と判定される）
$ COB_NIBBLE_C_UNSIGNED=Y java cobnibble
Signed:   NUMERIC
Unsigned: NUMERIC
```

### トレース（OpenTelemetry）

ランタイムは、COBOLプログラムの実行とファイル入出力を
[OpenTelemetry](https://opentelemetry.io/)のトレースとして記録できます。トレースはデフォルトでは無効です。
Hagane COBOL 3.1.0より新しいバージョンが必要です。
無効の間、ランタイムの動作はこの機能が無い場合と全く変わりません。

`libcobj.jar`に同梱しているのはOpenTelemetry API（`opentelemetry-api` 1.68.0）だけで、SDKやエクスポーターは含みません。
スパンの送信先は、`GlobalOpenTelemetry`として登録されたOpenTelemetryの実装が決めます。
通常は[OpenTelemetry Java agent](https://opentelemetry.io/docs/zero-code/java/agent/)を付けてプログラムを実行し、
標準の`OTEL_*`環境変数で設定します。

```sh
JAVA_TOOL_OPTIONS="-javaagent:/path/to/opentelemetry-javaagent.jar" \
OTEL_SERVICE_NAME=myjob \
COB_OTEL_ENABLED=Y \
java MAINPROG
```

実際に試すには、小さなバッチのトレースをトレースビューアで表示する[samples/playground/telemetry](../samples/playground/telemetry/README.md)を実行してください。
[samples/aws-ecs-fargate](../samples/aws-ecs-fargate/README_JP.md)は、トレースをAWS X-Rayに送るサンプルです。

**動作要件と設定**

- OpenTelemetry Java agentは2.23.0以降を使ってください。それより古いJava agentはSDKを登録済みとして報告しないため、スパンが作られません。
- `libcobj.jar`を組み込むアプリケーションが自前の`opentelemetry-api`を持つ場合は、1.57以降を使い、クラスパス上に1つだけ載るようにしてください
  （公開しているMavenアーティファクトは`opentelemetry-api`を依存関係として宣言しています）。
  APIが1.57より古い場合や存在しない場合、ランタイムは標準エラー出力に
  `Warning: COB_OTEL_ENABLED is set, but OpenTelemetry API 1.57 or later is not available. Tracing is disabled.`
  と出力し、トレースなしで動作します。
- `OTEL_SERVICE_NAME`を設定してください。設定しないと、全てのジョブが`unknown_service:java`として報告されます。
- `cobjrun`にはJVMオプションを渡すオプションが無いため、`cobjrun`で実行する場合も上記のように`JAVA_TOOL_OPTIONS`でJava agentを指定してください。
  なお、このときJVMは標準エラー出力に`Picked up JAVA_TOOL_OPTIONS: ...`と出力するため、標準エラー出力を比較するジョブやテストに影響することがあります。

トレースが有効なのに、ルート（主）プログラムの復帰時にSDKが登録されていない場合、スパンは破棄され、
ランタイムは標準エラー出力に次の警告を一度だけ出力します。

```
Warning: COB_OTEL_ENABLED is set, but no OpenTelemetry SDK is registered, so the spans are discarded. Attach the OpenTelemetry Java agent 2.23.0 or later, or register an SDK as GlobalOpenTelemetry.
```

**スパン**

- **プログラムのスパン**: COBOLプログラムの呼び出し（主プログラムおよび各`CALL`）ごとに1つ作成されます。
  スパン名は`PROGRAM-ID`で、属性`cobol.program.id`を持ちます。
  `STOP RUN`を実行したプログラムのスパンには属性`cobol.stop_run=true`と`cobol.return_code`が追加され、
  実行単位のルート（主）プログラムのスパンにも`cobol.return_code`（終了コード）が追加されます。
  `CALL`したプログラムのスパンとファイルのスパンは、呼び出し元のプログラムのスパンの下にネストされます。
  `EXEC SQL`の実行中はプログラムのスパンが現在のコンテキストになるため、そのSQLについてJava agentのJDBC計装が作るスパンもその下にネストされます。
  `EXEC SQL`とファイル操作の実行中以外は、ランタイムはスレッドのOpenTelemetryの現在のコンテキストを変更しません。
  そのため、COBOLプログラムから呼び出したJavaのコードからはプログラムのスパンが現在のスパンとして見えず、そのコードのスパンはプログラムのスパンの下にネストされません。
  Javaアプリケーション（Spring Bootなど）がスパンを現在のコンテキストにした状態でCOBOLプログラムを呼び出した場合、プログラムのスパンはそのスパンの下にネストされます。
- **ランタイムエラー**: ランタイムエラー（添字の範囲外、ゼロ除算、不正な数値データ、処理されないファイルエラーなど、
  標準エラー出力に`libcobj: ...`と報告されるもの全て）が発生すると、最も内側のプログラムのスパンにイベント`cobol.runtime_error`が追加されます。
  イベントは属性`message`、`code.file.path`、`code.line.number`（後の2つはソースの位置が判明している場合のみ）を持ちます。
  また、スタック上の全てのプログラムのスパンのステータスが`ERROR`になります。
  その後、実行単位は終了します。エラーを起こしたプログラムには`cobol.stop_run`は付かず、主プログラムのスパンに`cobol.return_code=1`が付きます。
- **ファイルのスパン**: スパン名は`<操作> <ファイル名>`（例: `OPEN INFILE`）で、ファイル名は`SELECT`句で指定した名前です。
  属性`cobol.file.operation`、`cobol.file.name`、`cobol.file.status`を持ちます。
  ファイルステータスが`3`以上で始まる場合、スパンのステータスは`ERROR`になります。
  `0x`、`1x`（ファイル終了など）、`2x`（キー不正など）はプログラムが処理する結果であり、エラーとはしません。
  どの操作にスパンを作るかは`COB_OTEL_FILE_TRACE`で指定します。
  `CLOSE`のスパンは、さらに属性`cobol.file.records_read`、`cobol.file.records_written`、`cobol.file.records_rewritten`、`cobol.file.records_deleted`を持ちます。
  これらはファイルをオープンしてから成功した（ファイルステータスが`0x`の）操作の回数で、
  デフォルトの`open-close`でも`all`を使わずに処理したレコード数がわかります。
  `COB_IO_ASSUME_REWRITE`により書き換えとして実行された`WRITE`は、書き込みとして数えます。

主プログラムの復帰後にランタイムが暗黙的にクローズする、開いたままのファイルの`CLOSE`のスパンは、主プログラムのスパンの子として同じトレースに入ります。

ファイルのスパンは操作の実行中は現在のコンテキストになるため、`INDEXED`ファイルが使うSQLiteデータベースについてJava agentが作るJDBCのスパンはその下にネストされます。
`open-close`では`READ`や`WRITE`などのレコード単位の操作にファイルのスパンが無いため、それらのSQLiteのJDBCスパンはCOBOLのトレースに入らず、別のトレースとして現れることがあります。
問題になる場合は、`all`を使うか、Java agentのJDBC計装を無効にしてください（`OTEL_INSTRUMENTATION_JDBC_ENABLED=false`。`EXEC SQL`のスパンも作られなくなります）。

**スレッドプールでの利用**: スレッドプールのスレッドでCOBOLプログラムを呼び出すアプリケーションは、呼び出しの後に
（たとえば`finally`ブロックで）`CobolRunUnit.end()`を呼び出してください。
プログラムが捕捉されない例外で終了し、`end()`が呼ばれなかった場合、スレッドに残ったスパンは、
実行単位の終了時に、ステータス`ERROR`で終了します。残ったプログラム自体がアプリケーションのスパンの下で呼ばれていた場合は、
そのスレッドで別のトレースのスパンが現在のコンテキストにある状態で次のCOBOLプログラムが開始したときにも終了します。
それ以外の場合（アプリケーションのスパンが無い場合や、アプリケーションが呼び出しをまたいで同じトレースを使い続ける場合）は残ったスパンを検出できないため、確実に後始末するには`end()`を呼び出してください。

**制限事項**:

- COBOLプログラムが捕捉されないJava例外で終了した場合、そのスパンはその時点では終了しません。
  実行単位の終了時（`CobolRunUnit.end()`）に、ステータス`ERROR`で終了します。
  単体で実行したプログラムがこのように終了した場合は、実行単位を終了せずにJVMが終了するため、スパンは送信されません。

#### COB_OTEL_ENABLED

OpenTelemetryによるトレースを有効にします。

- **値**: `Y`（`Y`または`y`で始まる値）でトレースが有効になります。それ以外の値または未設定の場合は無効です（デフォルト: 無効）。
- **例**: `COB_OTEL_ENABLED=Y`
- **用途**: プログラムの呼び出しとファイル入出力をOpenTelemetryのスパンとして記録できます。

#### COB_OTEL_FILE_TRACE

トレースが有効なとき、どのファイル操作にスパンを作るかを指定します。

- **値**: `none`、`open-close`、`all` のいずれか（デフォルト: `open-close`）
- **例**: `COB_OTEL_FILE_TRACE=all`
- **用途**: トレースに含めるファイル入出力の詳細さを調整できます。

`none` はファイルのスパンを作りません。`open-close` は `OPEN` と `CLOSE` にだけスパンを作ります。`all` は加えて `READ`、`WRITE`、`REWRITE`、`DELETE`、`START` のたびにスパンを作ります。大量のレコードを処理するバッチジョブではスパンが非常に多くなるため、日常の実行ではなく調査のために使用してください。値の大文字小文字は区別しません。それ以外の値を指定した場合は、標準エラー出力に `Warning: COB_OTEL_FILE_TRACE format invalid, ignored.` を出力して `open-close` を使用します。`COB_OTEL_ENABLED` を設定していない場合、この環境変数は効果がありません。

#### TRACEPARENT / TRACESTATE

[W3C Trace Context](https://www.w3.org/TR/trace-context/)形式で親のトレースコンテキストを指定します。

- **例**: `TRACEPARENT=00-4bf92f3577b34da6a3ce929d0e0e4736-00f067aa0ba902b7-01`
- **用途**: ジョブスケジューラやCIパイプライン、他のプロセスが開始したトレースを引き継ぎ、COBOLプログラムをそのトレースの中に表示できます。

これらの環境変数はランタイムの初期化時に1回だけ読み込まれます。トレースが有効で `TRACEPARENT` に正しい値が設定されている場合、そのスレッドで他のCOBOLプログラムが実行されておらず、現在のスパンも無いときに開始したプログラムのスパン（通常はバッチジョブの主プログラム）は、このコンテキストの子になります。`TRACESTATE` が設定されていれば、それも引き継がれます。Javaアプリケーションが自身のスパンを現在のコンテキストにした状態でCOBOLプログラムを呼び出した場合は、そのスパンが親になり、`TRACEPARENT` は使われません。不正な値は無視され、環境変数が無い場合と同じようにスパンが作られます。
