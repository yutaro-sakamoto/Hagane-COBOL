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

トレースが一致しない場合、`cobj-tracediff`は最初に食い違ったイベントを表示します。

```
$ cobj-tracediff expected.jsonl actual.jsonl
Event #4 differs (expected line 4, actual line 4):
  expected: {"ev":"file","op":"write","file":"OUT-FILE","status":"00","record":"30303035352020202020"}
  actual:   {"ev":"file","op":"write","file":"OUT-FILE","status":"00","record":"30303034352020202020"}
1 difference(s) found.
```

## トレースの形式

トレースは1行に1イベントの[JSON Lines](https://jsonlines.org/)形式のファイルです。
イベントの種類は`ev`に入ります。バイト列(`data`、`record`)は小文字の16進数で記録します。

| `ev` | 記録されるとき | メンバ |
| -- | -- | -- |
| `enter` | プログラムの開始(CALLで呼び出されたプログラムを含む) | `prog`: プログラム名 |
| `display` | DISPLAY文が出力したとき | `to`: `stdout`または`stderr`、`data`: 出力したバイト列、`text`: 同じ出力を読みやすいよう文字列にしたもの(比較しない) |
| `accept` | すべての形式のACCEPT文の実行後(`FROM DATE`、`TIME`、`DAY`、`DAY-OF-WEEK`、`ENVIRONMENT`、`COMMAND-LINE`、`ARGUMENT-NUMBER`/`ARGUMENT-VALUE`を含む) | `src`: 入力元(`stdin`、`date`、`date-yyyymmdd`、`day`、`day-yyyyddd`、`day-of-week`、`time`、`environment`、`command-line`、`argument-number`、`argument-value`)、`data`: ACCEPT後の受け取り側データ項目のバイト列 |
| `file` | OPEN、CLOSE、START、READ、WRITE、REWRITE、DELETE | `op`: 操作の種類、`file`: SELECT句の名前、`status`: 2バイトのFILE STATUS、`record`: レコードのバイト列(OPENとCLOSEには無い。READは成功したときのみ) |
| `storage` | プログラムの終了時(GOBACK、EXIT PROGRAM、STOP RUN)。`-fbehavior-trace`でコンパイルしたプログラムのみ | `prog`: プログラム名、`name`: データ項目名、`data`: データ項目のバイト列 |
| `stop` | STOP RUNで実行単位が終了したとき | `code`: 返り値 |

`storage`イベントは、プログラムが参照するWORKING-STORAGEの01/77レベルの記憶域ごとに記録します。
`RETURN-CODE`やファイルのレコード領域(例えば`OUT-FILE_record`)も含みます。EXTERNAL項目は記録しません。

記録例:

```
{"ev":"enter","prog":"prog"}
{"ev":"accept","src":"date-yyyymmdd","data":"3230323631323134"}
{"ev":"file","op":"open","file":"OUT-FILE","status":"00"}
{"ev":"file","op":"write","file":"OUT-FILE","status":"00","record":"30303035352020202020"}
{"ev":"display","to":"stdout","data":"544f54414c3d30303035360a","text":"TOTAL=00056\n"}
{"ev":"storage","prog":"prog","name":"WS-TOTAL","data":"3030303536"}
{"ev":"stop","code":0}
```

## ACCEPTの再生

`COB_BEHAVIOR_REPLAY`にトレースファイルを指定すると、ACCEPT文は標準入力、時計、環境変数、
コマンドラインを読む代わりに、そのトレースの`accept`イベントを記録された順に1件ずつ取り出し、
そのデータを受け取り側のデータ項目に格納します。これにより、日付や時刻のように実行ごとに変わる入力が
2つの実行で揃います。

- 次に再生するイベントの入力元または受け取り側データ項目の長さが、実行中のACCEPT文と一致しない場合は、
  標準エラー出力に警告を出して再生を止め、そのACCEPT文以降は実際の入力を読みます。
  記録されたイベントを使い切った場合も同様です。
- 再生するのは格納されるデータだけです。`COB_EC_IMP_ACCEPT`の例外状態のような、元のACCEPT文が起こした例外に関する副作用は再生しません。

## cobj-tracediff

```
Usage: cobj-tracediff [--ignore=KIND,...] [--ignore-storage=PROG.NAME,...] [--strict-storage] EXPECTED_TRACE ACTUAL_TRACE
```

`cobj-tracediff`は`cobj`と一緒にインストールされます。`libcobj.jar`をクラスパスに含めて
`java org.haganecobol.libcobj.trace.BehaviorTraceDiff`を実行するのと同じです。

- `storage`以外のイベントは、記録された順に1件ずつ比較します。最初に食い違ったイベントで比較を打ち切ります。
  一方のトレースが他方の途中で終わっている場合は、最初の不足または余分なイベントを報告します。
- `storage`イベントは、プログラム名とデータ項目名の組ごとに、記録された順に比較します。
  片方のトレースにしか無いデータ項目(書き換えたプログラムで変数を削除・統合した場合など)は、
  `--strict-storage`を指定しない限り、注記として表示するだけで不一致には数えません。
- `display`イベントの`text`は比較しません。

| オプション | 説明 |
| -- | -- |
| `--ignore=種類[,種類...]` | 指定した種類のイベントを比較しない(例: `--ignore=enter`) |
| `--ignore-storage=プログラム名.項目名[,...]` | 指定したデータ項目の記憶域を比較しない(例: `--ignore-storage=prog.WS-CNT`) |
| `--strict-storage` | 片方のトレースにしか無いデータ項目も不一致とする |

終了コードは、一致すれば0、不一致があれば1、比較できなければ(引数の誤り、トレースを読めないなど)2です。

## 制限事項

次の振る舞いはまだ記録しません。

- SORTとMERGE(RELEASE、RETURN)
- 埋め込みSQL(`EXEC SQL`)
- 呼び出し時点のCALLの引数(記録するのはプログラム終了時の記憶域のみ)
- 画面入出力

カバレッジの報告や入力データの生成の機能はありません。
