# configuration-params-JP
## 概要
Hagane COBOL のコンフィグファイルに記載されているパラメータについて説明する。

Hagane COBOL をインストールすると、デフォルトの設定ファイルが `<prefix>/share/hagane-cobol-3.1.0/config/default.conf` (`<prefix>` は `configure --prefix` で指定したディレクトリで、省略時は `/usr/local`)に配置され、コンパイル時に参照されるようになっている。また、`-conf=<ファイル>` で別の設定ファイルを使用することも、`-std=<名前>` でインストール済みの方言の設定ファイル(同じディレクトリの `<名前>.conf`)を選ぶこともできる。

次のファイルはインストールされるので、`-std` で選択できる。
* `default.conf`
* `bs2000.conf`
* `cobol85.conf`
* `cobol2002.conf`
* `ibm.conf`
* `mf.conf`
* `mvs.conf`

次のファイルはソースコードの `config` ディレクトリにだけあり、インストールされない。使用する場合は `-conf=<ファイル>` で指定する。
* `boundary-limit.conf`
* `default-en.conf`
* `default-jp.conf`
* `jp-compat.conf`

これらの設定ファイルにあるほとんどのパラメータは `default.conf` のものと同じで値が異なる（`mvs.conf` に `not-reserved` というパラメータがあり、それは `default.conf` にはない）。パラメータ一覧の表にあるデフォルト値は `default.conf` のものである。

## 構文のサポートレベルについて
いくつかのパラメータは、値として `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` が選択できる。これにより、いくつかの構文をコンパイラが受理するか、警告するか、拒否するかを選択することができる。表示の `xxx` は該当構文、`〇〇〇` はパラメータ一覧No.1の `name` で設定した値である。

| レベル | 構文の扱い | 表示 |
| --- | --- | --- |
| ok | 受理する | なし |
| warning | 受理する | なし(`ok` と同じ) |
| archaic | 受理する | `-Warchaic` か `-W` を指定したときだけ、警告 `xxx is archaic in 〇〇〇` |
| obsolete | 受理する | `-Wobsolete` か `-W` を指定したときだけ、警告 `xxx is obsolete in 〇〇〇` |
| skip | 受理しない | なし |
| ignore | 受理しない | 警告 `xxx ignored` |
| error | 受理しない | なし(`skip` と同じ) |
| unconformable | 受理しない | エラー `xxx does not conform to 〇〇〇`。コンパイルは失敗する |

受理しない場合の動作は、構文によって異なる。
* `MEMORY SIZE` など多くの句は、どのレベルでもプログラムの動作に影響しない。そのため `skip`, `ignore`, `error` ではコンパイルが通る。
* `synchronized-clause` では、項目の境界調整が行われない。
* `author-paragraph` と `next-sentence-phrase`、`top-level-occurs-clause` では、続けて別のエラーが発生するため、コンパイルが失敗する。

`move-noninteger-to-alphanumeric` はこの表に従わない。パラメータ一覧の説明を参照。

## パラメータ一覧

| No | パラメータ名 | 設定できる値 | デフォルト値 | パラメータの説明 | 備考 |
|----|--------------|--------------|--------------|------------------|------|
| 1  | name | 任意の文字列 | OpenCOBOL | 設定ファイル名 | |
| 2  | tab-width | 整数 | 8 | タブ文字を何文字分のスペースとして扱うかを決める | 動作が安定しない |
| 3  | text-column | 整数 | 72 | コードを何桁目まで記述できるかを決める | |
| 4  | default-organization | `record-sequential`, `line-sequential` | `record-sequential` | `SELECT`で`ORGANIZATION`が定義されていない場合に、ここにセットされている値を`ORGANIZATION`として扱う | |
| 5  | assign-clause | `mf`, `ibm`, `jph1` | `mf` | `SELECT`文の`ASSIGN`の書き方で、IBMやMFの書き方が使えるようになる | 動作が安定しない。`cobol2002`は未対応で、指定するとエラーになる |
| 6  | filename-mapping | `yes`, `no` | `yes` | ファイル名を環境変数から取得することができる | |
| 7  | pretty-display | `yes`, `no` | `yes` | `USAGE BINARY`で定義したデータ項目の表示を設定する | 未実装。設定しても動作は変わらない |
| 8  | auto-initialize | `yes`, `no` | `yes` | `WORKING-STORAGE SECTION`で`VALUE`を使って初期化していなくても自動で初期値を付与する | |
| 9  | complex-odo | `yes`, `no` | `no` | yesの場合は、集団項目の中（先頭や末尾ではなく）に`OCCURS ~ DEPENDING ON`があってもコンパイルが通る | |
| 10 | indirect-redefines | `yes`, `no` | `no` | `REDEFINES`を多段階で定義できるようにする | |
| 11 | binary-size | `2-4-8`, `1-2-4-8`, `1--8` | `1-2-4-8` | `PIC 9(n) BINARY`の変数が確保するバイト数を設定する | |
| 12 | binary-truncate | `yes`, `no` | `yes` | `yes`の場合は、2進項目に格納する値を`PICTURE`の桁数に切り捨てる。`no`の場合は、項目のバイト数に収まる範囲で、より大きい値を保持できる | 動作が安定しない。`-fnotrunc`を指定すると`no`になる。リテラルの`MOVE`では、`yes`でも桁数を超える値が切り捨てられないことがある |
| 13 | binary-byteorder | `big-endian`, `little-endian` | `big-endian` | バイトの並びを設定する | `little-endian`も指定できるが、データはビッグエンディアンのままになる |
| 14 | abort-on-io-exception | `any`, `fatal`, `never` | `any` | ファイル操作のエラーハンドリングのレベルを設定する。ハンドリングのレベルによって、出力されるJavaのコードが違う。 | |
| 15 | larger-redefines-ok | `yes`, `no` | `no` | `REDEFINES`で定義した集団項目のサイズが元の集団項目のサイズを上回っている場合でもコンパイルできるようにする | |
| 16 | relaxed-syntax-check | `yes`, `no` | `no` | 以下のMFの書き方を許容できるようにする<br>・`INPUT-OUTPUT SECTION`という記述がなくてもよい<br>・`FILE SECTION`という記述がなくてもよい<br>・`REDEFINES`を書くときに、`PIC X(n) REDEFINES`のような書き方を許容する | |
| 17 | perform-osvs | `yes`, `no` | `no` | IBM OS/VS COBOLの方言を使えるようにする（PERFORMの扱い方が違う） | 未実装。設定しても動作は変わらない |
| 18 | sticky-linkage | `yes`, `no` | `no` | `LINKAGE SECTION`にあるデータが`CALL`の呼び出しごとに初期化されずに保持されるようになる | 未実装。2回目以降の`CALL`で省略した引数のデータは保持されない |
| 19 | assign_external | `yes`, `no` | `no` | 対象のCOBOLプログラムの`SELECT`文のすべての`ASSIGN`句に`EXTERNAL`が指定されているものとして扱うことができる | コンパイルオプションの`-assign_external`と同じ |
| 20 | relax-level-hierarchy | `yes`, `no` | `no` | データ項目の階層の数字の大小が不揃いでもコンパイルが通るようにする | |
| 21 | author-paragraph | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `AUTHOR`パラグラフを有効にするか決める | `DATE-WRITTEN`、`DATE-MODIFIED`、`DATE-COMPILED`、`INSTALLATION`、`REMARKS`、`SECURITY`にも適用される |
| 22 | memory-size-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `OBJECT-COMPUTER`節の`MEMORY SIZE`指定を有効にするか決める |  |
| 23 | multiple-file-tape-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `I-O CONTROL`の`MULTIPLE FILE TAPE`指定を有効にするか決める |  |
| 24 | label-records-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `FILE CONTROL`の`FD`句で`LABEL RECORDS`の指定を有効にするか決める |  |
| 25 | value-of-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `FILE CONTROL`の`FD`句で`VALUE OF {WORD}`を有効にするか決める |  |
| 26 | data-records-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `FILE CONTROL`の`FD`句で`DATA RECORD`を有効にするか決める |  |
| 27 | top-level-occurs-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `skip` | 01および77のデータ項目に`OCCURS`を使えるか決める | デフォルトではエラーになる。使用する場合は`ok`にする |
| 28 | synchronized-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `ok` | データ定義において`SYNCHRONIZED`を有効にするか決める |  |
| 29 | goto-statement-without-name | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `GO TO`のあとに何も指定しない書き方を有効にするか決める |  |
| 30 | stop-literal-statement | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `STOP LITERAL`を有効にするかを設定する | 文が未実装。コンパイルは通るが、何も行わない |
| 31 | debugging-line | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `CONFIGURATION SECTION`の`SOURCE-COMPUTER`の指定で、`WITH DEBUGGING MODE`の記述を有効にするか決める |  |
| 32 | padding-character-clause | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `SELECT`文で`PADDING CHARACTER`の記述を有効にするか決める |  |
| 33 | next-sentence-phrase | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `archaic` | `NEXT SENTENCE`を使えるかを決める |  |
| 34 | eject-statement | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `skip` | `EJECT`を使えるか決める | コメントとして扱う。`SKIP1`、`SKIP2`、`SKIP3`にも適用される |
| 35 | entry-statement | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `obsolete` | `ENTRY`を使えるか決める | 文が未実装。コンパイルは通るが、エントリ名を`CALL`すると実行時にエラーになる |
| 36 | move-noninteger-to-alphanumeric | 同上 | `error` | 小数などの非整数を文字列型に`MOVE`できるか決める | `error`の場合はコンパイルエラーになる。それ以外のレベルでは警告を出して受理する |
| 37 | odo-without-to | `ok`, `warning`, `archaic`, `obsolete`, `skip`, `ignore`, `error`, `unconformable` | `ok` | `OCCURS ~ DEPENDING ON`で`TO`を使って配列のサイズの最大値を定義していないときにエラーを出すようにする |  |
| 38 | default-currency-symbol | 任意の1文字 | `$` | デフォルトの通貨記号（`$`、`\`など）を設定できる | |
| 39 | max-alpha-character-data-size | 整数 | 2147483647 | `PIC X`の最大サイズを設定する | |
| 40 | max-sjis-character-data-size | 整数 | 1073741823 | `PIC N`の最大サイズを設定する | |
| 41 | max-utf8-character-data-size | 整数 | 715827882 | `PIC N`の最大サイズを設定する |  |
| 42 | c89-identifier-length-check | `yes`, `no` | `no` | `PROGRAM-ID`が31文字より多い場合に警告を出す | ほとんど効果がない。32文字以上の`PROGRAM-ID`は、設定に関係なくエラーになる |
| 43 | allow-end-program-with-wrong-name | `yes`, `no` | `no` | `PROGRAM-ID`に書いてある単語と`END PROGRAM`に書いてある単語が異なるような記述を許容する | |
| 44 | allow-missing-also-clause-in-evaluate | `yes`, `no` | `no` | `EVALUATE`の条件式で`ALSO`が省略する記述を許容する | |
| 45 | allow-empty-imperative-statement | `yes`, `no` | `no` | `IF`や`EVALUATE`で空の無条件文を許容する | |
| 46 | enable-program-status-register | `yes`, `no` | `no` | `PROGRAM-STATUS`という特殊レジスタを使用できるようにする | |
| 47 | enable-sort-status-register | `yes`, `no` | `no` | `SORT-STATUS`という特殊レジスタを使用できるようにする | |
| 48 | enable-special-names-argument-clause | `yes`, `no` | `no` | `SPECIAL-NAMES`で`ARGUMENT-NUMBER`と`ARGUMENT-VALUE`を使えるようにする | |
| 49 | enable-special-names-environment-clause | `yes`, `no` | `no` | `SPECIAL-NAMES`で`ENVIRONMENT-NAME`と`ENVIRONMENT-VALUE`を使えるようにする | |
| 50 | enable-leng-intrinsic-function | `yes`, `no` | `no` | 組み込み関数`FUNCTION LENG`を使えるようにする | |
| 51 | enable-length-an-intrinsic-function | `yes`, `no` | `no` | 組み込み関数`FUNCTION LENGTH-AN`を使えるようにする | |
| 52 | enable-national-intrinsic-function | `yes`, `no` | `no` | 組み込み関数`FUNCTION NATIONAL`を使えるようにする | |
| 53 | use-invalidkey-handler-on-status34 | `yes`, `no` | `no` | SAMファイルの`READ/WRITE`で`INVALID KEY`の指定を可能にする | |
| 54 | cobol68-copy-in-data-description | `yes`, `no` | `no` | `DATA DIVISION`において、COBOL68スタイルの`COPY`を使えるか決める | [参考ページ](https://www.microfocus.com/documentation/visual-cobol/vc50all/DevHub/HRLHLHEXAM06.html) |
| 55 | switch-no-mnemonic | `yes`, `no` | `no` | `SPECIAL-NAMES`で設定するスイッチ名を別名がなくても参照可能にする | |
| 56 | allow-is-in-sort-key-spec | `yes`, `no` | `no` |`SORT`の`KEY`指定で`KEY IS`と書けるようにする | |
| 57 | allow-search-key-in-rhs | `yes`, `no` | `no` | `SEARCH ALL`文の検索条件の右辺にキー項目を記述できるようにする | |
| 58 | ignore-invalid-record-contains | `yes`, `no` | `no` | `FD`句の`RECORD CONTAINS`によるレコードのバイト数の制限を無視することができる | |
| 59 | enable-zero-division-error | `yes`, `no` | `no` | ゼロ除算をエラーにする。除数がリテラルのゼロの場合はコンパイル時にエラーを出し、それ以外の場合は実行時にエラーを出してプログラムを終了する | 実行時の検査は、`ON SIZE ERROR`のない`DIVIDE`と`COMPUTE`だけが対象 |
| 60 | enable-check-subscript-out-of-bounds | `yes`, `no` | `no` | 実行時に添字を検査し、`OCCURS`の範囲(`DEPENDING ON`がある場合は現在の要素数)を超えていればエラーを出してプログラムを終了する | |
| 61 | enable-expect-numeric-error | `yes`, `no` | `no` | 数値でないデータを数値型へ`MOVE`したときにエラーを出す。リテラルの場合はコンパイル時、データ項目の場合は実行時にエラーになる | |
| 62 | enable-expect-compute-string-error | `yes`, `no` | `no` | 計算に使う項目に数値でないデータが入っている場合、実行時にエラーを出してプログラムを終了する | 動作が安定しない |
| 63 | not-reserved | 任意の文字列 | `CYCLE`, `NORMAL` | 指定した文字列を予約語から一時的に除外する | mvs.confにあるパラメータでdefault.confにはない |