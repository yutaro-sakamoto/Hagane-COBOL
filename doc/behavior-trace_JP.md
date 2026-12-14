# 振る舞いトレース

振る舞いトレースは、COBOLプログラムの実行で観測できる振る舞い(DISPLAYの出力、ACCEPTの結果、
ファイル操作、プログラム終了時のWORKING-STORAGEの内容など)をファイルに記録する機能です。
同じ入力で2つの実装を実行し、それぞれのトレースを`cobj-tracediff`で比較することで、
振る舞いが一致するかを確かめられます。典型的な用途は、`cobj`が生成したJavaを人手(またはツール)で
書き換えたJavaプログラムを、生成されたJavaと突き合わせて検証することです。

## 概要

| 構成要素 | 役割 |
| -- | -- |
| `COB_BEHAVIOR_TRACE=<パス>` | 環境変数。`libcobj`が`<パス>`にトレースを書き出す |
| `COB_BEHAVIOR_REPLAY=<トレース>` | 環境変数。ACCEPT文は実際の入力を読まず、`<トレース>`に記録された結果を返す |
| `cobj -fbehavior-trace` | コンパイラオプション。生成されたコードがプログラム終了時にWORKING-STORAGEを記録する |
| `cobj-tracediff 参照トレース 検証対象トレース` | 2つのトレースを比較するコマンド |

`-fbehavior-trace`でコンパイルしたプログラムでも、実行時に`COB_BEHAVIOR_TRACE`が設定されていなければ何も記録しません。

## 使い方

次の例では、`cobj`が生成したJava(参照実装)と、同じプログラムを書き換えた実装を比較します。

```bash
# 1. -fbehavior-trace を付けてCOBOLプログラムを変換する
$ cobj -fbehavior-trace prog.cbl sub.cbl

# 2. 生成されたプログラムを実行し、参照トレースを記録する
$ COB_BEHAVIOR_TRACE=expected.jsonl java prog < input.txt

# 3. もう一方の実装を同じ入力で実行する。
#    COB_BEHAVIOR_REPLAY により、ACCEPT(日付、時刻など)は記録された結果を返す
$ COB_BEHAVIOR_REPLAY=expected.jsonl COB_BEHAVIOR_TRACE=actual.jsonl \
    java -cp rewritten:$CLASSPATH prog < input.txt

# 4. 2つのトレースを比較する
$ cobj-tracediff expected.jsonl actual.jsonl
Traces match.
```

トレースは`libcobj`が書き出すため、もう一方の実装も`libcobj.jar`を使っている必要があります。
また、読み込むデータファイルは参照トレースを記録したときと同じ状態にしておいてください。

`COB_BEHAVIOR_TRACE`と`COB_BEHAVIOR_REPLAY`には別々のファイルを指定してください。
同じファイルを指定した場合は、参照トレースを上書きしないよう何も記録せず、標準エラー出力に次のエラーを表示します。

```
Error: COB_BEHAVIOR_TRACE and COB_BEHAVIOR_REPLAY name the same file; the behavior trace is not recorded.
```

トレースが一致しない場合、`cobj-tracediff`は最初に食い違ったイベントを表示します。

```
$ cobj-tracediff expected.jsonl actual.jsonl
Event #4 differs (expected line 4, actual line 4):
  expected: {"ev":"file","op":"write","file":"OUT-FILE","assign":"out.dat","opt":2162689,"status":"00","record":"30303035352020202020"}
  actual:   {"ev":"file","op":"write","file":"OUT-FILE","assign":"out.dat","opt":2162689,"status":"00","record":"30303034352020202020"}
1 difference(s) found.
```

## トレースの形式

トレースは1行に1イベントの[JSON Lines](https://jsonlines.org/)形式のファイルです。
イベントの種類は`ev`に入ります。バイト列(`data`、`record`)は小文字の16進数で記録します。

| `ev` | 記録されるとき | メンバ |
| -- | -- | -- |
| `enter` | プログラムの開始(CALLで呼び出されたプログラムを含む) | `prog`: プログラム名 |
| `display` | DISPLAY文が出力したとき | `to`: `stdout`または`stderr`、`data`: 出力したバイト列(末尾の改行は、異なるOSで記録したトレースを比較できるよう、CRLFを出力するWindowsでも`0a`として記録する)、`text`: 同じ出力を読みやすいよう文字列にしたもの(比較しない) |
| `accept` | すべての形式のACCEPT文の実行後(`FROM DATE`、`TIME`、`DAY`、`DAY-OF-WEEK`、`ENVIRONMENT`、`COMMAND-LINE`、`ARGUMENT-NUMBER`/`ARGUMENT-VALUE`を含む) | `src`: 入力元(`stdin`、`date`、`date-yyyymmdd`、`day`、`day-yyyyddd`、`day-of-week`、`time`、`environment`、`command-line`、`argument-number`、`argument-value`)、`data`: ACCEPT後の受け取り側データ項目のバイト列、`exc`: そのACCEPT文自身が発生させた例外コード(整数。例えば環境変数が存在しないとき。発生させなかった場合は0) |
| `file` | OPEN、CLOSE、START、READ、WRITE、REWRITE、DELETE | `op`: 操作の種類、`file`: SELECT句の名前、`assign`: ASSIGN句で指定したファイル名(前後の空白を除く)、`opt`: 操作のオプションを表す整数(後述)、`status`: 2バイトのFILE STATUS、`record`: レコードのバイト列(OPENとCLOSEには無い。READは成功したときのみ。WRITEとREWRITEは文に指定したレコード) |
| `storage` | プログラムの終了時(GOBACK、EXIT PROGRAM、STOP RUN)。`-fbehavior-trace`でコンパイルしたプログラムのみ | `prog`: プログラム名、`name`: データ項目名、`data`: データ項目のバイト列 |
| `stop` | STOP RUNで実行単位が終了したとき | `code`: 返り値 |
| `end` | STOP RUNを使わずに実行単位が正常に終了したとき(生成されたプログラムの`main`メソッドが記録する) | なし |

`stop`と`end`は実行単位の終了処理を始める時点で記録します。開いたままのファイルはその後で閉じられるため、
その`close`イベントは`stop`や`end`の後に記録されます。

`storage`イベントは、プログラムが参照するWORKING-STORAGEの01/77レベルの記憶域ごとに記録します。
`RETURN-CODE`やファイルのレコード領域(例えば`OUT-FILE_record`)も含みます。EXTERNAL項目は記録しません。
01レベルのFILLER項目はコンパイラが生成した名前(`WORK$n`)で記録され、データ部を変更すると番号がずれることがあります。

`file`イベントの`opt`には、`libcobj`がその操作に受け取った値が入ります。

| `op` | `opt` |
| -- | -- |
| `open` | OPENのモード: 1 INPUT、2 OUTPUT、3 I-O、4 EXTEND |
| `close` | CLOSEのオプション: 0 指定なし、1 WITH LOCK、2 NO REWIND、3 UNIT、4 UNIT FOR REMOVAL |
| `start` | START文のKEYの条件: 1 `=`、2 `<`、3 `<=`、4 `>`、5 `>=`、6 NOT `=` |
| `read` | READのオプションのビットフラグ。例えば1 NEXT、2 PREVIOUS、0x10 WITH LOCK |
| `write`、`rewrite` | ADVANCING指定とLOCK指定のビットフラグ。例えば2162689(`0x210001`)はBEFORE ADVANCING 1 LINEで、ADVANCINGを指定しないLINE SEQUENTIALファイルへのWRITEにはコンパイラがこれを補う |
| `delete` | 常に0 |

`COB_IO_ASSUME_REWRITE`によって、I-OでオープンしたシーケンシャルファイルへのWRITEがREWRITEとして動作する場合は、
`rewrite`イベントを1件だけ記録します。

記録例(日付をACCEPTし、ファイルに書き込み、`sub`をCALLしてからSTOP RUNで終了するプログラムの出力):

```
{"ev":"enter","prog":"prog"}
{"ev":"accept","src":"date-yyyymmdd","data":"3230323631323134","exc":0}
{"ev":"file","op":"open","file":"OUT-FILE","assign":"out.dat","opt":2,"status":"00"}
{"ev":"file","op":"write","file":"OUT-FILE","assign":"out.dat","opt":2162689,"status":"00","record":"30303035352020202020"}
{"ev":"file","op":"close","file":"OUT-FILE","assign":"out.dat","opt":0,"status":"00"}
{"ev":"enter","prog":"sub"}
{"ev":"storage","prog":"sub","name":"RETURN-CODE","data":"00000000"}
{"ev":"storage","prog":"sub","name":"WS-CALLS","data":"303031"}
{"ev":"display","to":"stdout","data":"544f54414c3d30303035360a","text":"TOTAL=00056\n"}
{"ev":"storage","prog":"prog","name":"RETURN-CODE","data":"00000000"}
{"ev":"storage","prog":"prog","name":"OUT-FILE_record","data":"30303035352020202020"}
{"ev":"storage","prog":"prog","name":"WS-FS","data":"3030"}
{"ev":"storage","prog":"prog","name":"WS-CNT","data":"303131"}
{"ev":"storage","prog":"prog","name":"WS-TOTAL","data":"3030303536"}
{"ev":"storage","prog":"prog","name":"WS-DATE","data":"3230323631323134"}
{"ev":"stop","code":0}
```

CALLで呼び出されたプログラムでSTOP RUNを実行した場合は、呼び出されたプログラムの記憶域が呼び出し元より先に記録されます。

## ACCEPTの再生

`COB_BEHAVIOR_REPLAY`にトレースファイルを指定すると、ACCEPT文は標準入力、時計、環境変数、
コマンドラインを読む代わりに、そのトレースの`accept`イベントを記録された順に1件ずつ取り出し、
そのデータを受け取り側のデータ項目に格納します。記録時のACCEPT文が例外を発生させていた場合(`exc`が0以外)は、
その例外コードも設定し直すため、ACCEPT文のON EXCEPTION/NOT ON EXCEPTION指定は記録時と同じ側が実行されます。それ以前の文が残した例外コードには触れず、検証対象の実行のものをそのまま残します。
これにより、日付や時刻のように実行ごとに変わる入力が2つの実行で揃います。

- 次に再生するイベントの入力元または受け取り側データ項目の長さが、実行中のACCEPT文と一致しない場合は、
  標準エラー出力に警告を出して再生を止め、そのACCEPT文以降は実際の入力を読みます。
  記録されたイベントを使い切った場合も同様です。
- 再生するのはACCEPT文だけです。`FUNCTION CURRENT-DATE`や`FUNCTION RANDOM`などの組み込み関数は再生せず、実際の値を返します。

## cobj-tracediff

```
Usage: cobj-tracediff [--ignore=KIND,...] [--ignore-storage=PROG.NAME,...] [--strict-storage] EXPECTED_TRACE ACTUAL_TRACE
```

`cobj-tracediff`は`cobj`と一緒にインストールされます。`libcobj.jar`をクラスパスに含めて
`java org.haganecobol.libcobj.trace.BehaviorTraceDiff`を実行するのと同じです。

- `storage`以外のイベント(`enter`、`display`、`accept`、`file`、`stop`、`end`)は、記録された順に1件ずつ比較します。最初に食い違ったイベントで比較を打ち切ります。
  一方のトレースが他方の途中で終わっている場合は、最初の不足または余分なイベントを報告します。
- `storage`イベントは、プログラム名とデータ項目名の組ごとに、記録された順に比較します。
  片方のトレースにしか無いデータ項目(書き換えたプログラムで変数を削除・統合した場合など)は、
  `--strict-storage`を指定しない限り、注記として表示するだけで不一致には数えません。
  ただし、あるプログラムの記憶域が片方のトレースに1件も記録されていない場合(その実装を`-fbehavior-trace`なしでコンパイルした場合など)は、
  `No storage of program sub was recorded in the actual trace`のように不一致として報告します。
- `display`イベントの`text`は比較しません。

| オプション | 説明 |
| -- | -- |
| `--ignore=種類[,種類...]` | 指定した種類のイベントを比較しない(例: `--ignore=enter`) |
| `--ignore-storage=プログラム名.項目名[,...]` | 指定したデータ項目の記憶域を比較しない(例: `--ignore-storage=prog.WS-CNT`) |
| `--strict-storage` | 片方のトレースにしか無いデータ項目も不一致とする |

2つのトレースを指定せずに`cobj-tracediff`を実行すると、[README](../README_JP.md#cobj-tracediff)に示した使い方とオプションの一覧を表示します。

終了コードは、一致すれば0、不一致があれば1、比較できなければ(引数の誤り、トレースを読めないなど)2です。

## 制限事項

- 次の振る舞いはまだ記録しません。
  - SORTとMERGEのRELEASE、RETURN
  - 埋め込みSQL(`EXEC SQL`)
  - 呼び出し時点のCALLの引数(記録するのはプログラム終了時の記憶域のみ)
  - 画面入出力
- USINGやGIVINGを指定したSORTとMERGEは内部でファイルを読み書きし、その操作は`file`イベントとして記録されます。
  そのため、このようなSORTをメモリ上のソートに置き換えた実装とはトレースが一致しません。
- 再生するのはACCEPT文だけです。`FUNCTION CURRENT-DATE`、`FUNCTION RANDOM`などの組み込み関数は再生しません。
- 01レベルのFILLER項目はコンパイラが生成した名前(`WORK$n`)で記録され、データ部を変更すると番号がずれることがあります。
- トレースはスレッドを区別しません(トレースファイルと再生キューはプロセスに1つずつ)。
  並行して動かした実行単位のイベントは混ざるため、実行単位は1つずつ動かしてください。

カバレッジの報告や入力データの生成の機能はありません。
