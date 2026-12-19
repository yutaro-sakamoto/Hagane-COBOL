makeコマンドを実行すると,下記のテストスクリプトが生成される

* cobj-idx
* cobol\_utf8
* command-line-options
* data-rep
* file-lock
* file-lock2
* file-lock3
* file-lock4
* file-lock5
* i18n\_sjis
* i18n\_utf8
* jp-compat
* misc
* multithread
* run
* syntax

例えば./command-line-options を実行すればコマンドラインオプションに関するテストが実行される.

multithreadは,1つのJVM内の複数のスレッドから変換後のプログラムを同時に実行するテストである.
テストプログラムは`multithread.src/harness/`にある小さなJavaのハーネスから起動され,
スレッドの生成と同期はこのハーネスが行う.
このテストが検証している実行単位のモデルについては,
[マルチスレッドのJavaアプリケーションから変換後のプログラムを呼び出す](../doc/multithreading_JP.md)を参照.

## test-allでCIのテスト一式を実行する

トップディレクトリの`../test-all`は,LinuxのCIジョブが実行しているスクリプトである.
作業ツリーを`.test-all/`以下に複製し,そこでShift_JIS版とUTF-8版のコンパイラをビルドしたうえで,
このディレクトリのテストスイート,NIST COBOL85,ESQLのテスト(`initdb`/`pg_ctl`で専用のPostgreSQLサーバを起動する),
libcobjの単体テスト,Spring Bootのsmoke testを並列に実行する.
自分の作業ツリーのビルド結果には影響しない.

```
cd ..
./test-all -l                          # タスクの一覧を表示する
./test-all 'test:sjis:*'               # Shift_JIS版のコンパイラで全スイートを実行する
./test-all test:utf8:misc 'esql:*'     # タスク名かglobパターンで選んで実行する
./test-all -x 'esql:*' -x 'pg:*'       # ESQL以外の全タスクを実行する
./test-all -f 'test:sjis:*'            # 最初にタスクが失敗した時点で全体を止める
```

PostgreSQLのサーバのバイナリ(`initdb`/`pg_ctl`)が無い場合,`test-all`は起動時に警告を出し,
`esql:*`タスクを`SKIP`として扱う.`TEST_ALL_STRICT=1`(CIでは設定している)のとき以外は,これで全体が失敗になることはない.
`-x 'esql:*' -x 'pg:*'`を指定するとESQLのタスクとPostgreSQLの起動を明示的に省く.

このディレクトリのスイートのタスク名は`test:sjis:<スイート名>`と`test:utf8:<スイート名>`,
ESQLのスイートは`esql:sjis:<スイート名>`と`esql:utf8:esql-utf8`である.
`test-all`の`SPLIT_TESTS`にある長いスイートは,テストの番号で複数のタスクに分ける.
`run`は`test:sjis:run.1`と`test:sjis:run.2`(`utf8`も同様)になり,`'test:sjis:run.*'`でまとめて選べる.
K番目は,このディレクトリのファイルへのシンボリックリンクを置いた`<スイート名>.pK/`の中で(`-C`で)実行する.
各タスクのログは`.test-all/logs/<タスク名の':'を'_'に置き換えた名前>.log`に出力され,
失敗したテストグループの詳細は`.test-all/tree-{sjis,utf8}/tests/<スイート名>.dir/`
(分割したスイートでは`.test-all/tree-{sjis,utf8}/tests/<スイート名>.pK/<スイート名>.dir/`)に残る.
`-f`/`--fail-fast`(CIでは使っていない)を指定すると,最初に失敗したタスクの時点で全体を止める.
止めたタスクと始めなかったタスクは,summaryで失敗として表示される(`stopped (--fail-fast)`,`did not run (pending)`).
すべてのオプションは`./test-all -h`で確認できる.
[CONTRIBUTING_JP.md](../CONTRIBUTING_JP.md)の「テストの実行」も参照.

## Windowsでテストを実行する

WindowsのCIは,`windows-test (1)`〜`windows-test (4)`の4つのジョブでテストを実行する.
グループ分けは`.github/workflows/pull-request.yml`と`push.yml`のmatrixで定義し,ジョブの中身は`.github/workflows/windows-test.yml`である.
各ジョブは`../win/run-tests.sh`に項目の一覧を渡し,いくつかずつ並列に実行する.項目には次のものを指定できる.

- `スイート名` -- このディレクトリのautotestスイート(`run`,`misc`,`esql-basic`など)
- `nist:モジュール名` -- `cobol85/`のNIST COBOL85のモジュール(`nist:NC`など)
- `スイート名@K/N` -- autotestスイートのN分割のK番目.`../test-all`の分割したスイートと同じく,テストを番号順にN個に分ける(`run@1/2 run@2/2`).
  一部のテストが`../../スイート名.src/`を参照するので,各部分は`スイート名.pK/`の中で実行する.
  このディレクトリには,このディレクトリのファイルのうちスイートの実行結果と`cobol85/`以外へのリンク(`ln -s`がコピーになるGit Bashではコピー)を置く.
  CIでは`run`を2分割して実行する.NISTのモジュールとESQLのスイートには使えない.
  `K/N`の誤り,同じスイートの部分で異なるN,同じスイートの全体と部分の両方の指定は,何も実行する前にエラーになる
- `A+B+...` -- 同じ枠の中で順に実行する項目

ESQLの各スイート(`esql-*`)には専用のデータベースを用意するので,ESQLのスイート同士も同時に実行できる.
名前はLinuxの`../test-all`と同じである(`esql-basic` -> `t_basic`,`esql-cobol-data` -> `t_cobol_da`).
スクリプトは`win/start-test-postgresql.ps1`が起動したサーバ上で`dropdb`/`createdb`によってデータベースを作り直し,
`ESQL_TEST_DB_NAME`にその名前を設定してスイートを実行する.`embed_db_info_windows.sh`は`DB_NAME`の代わりにこの値を使う.
PostgreSQLのクライアントツールは`PG_BIN`,`PGBIN`,`PATH`,`C:/Program Files/PostgreSQL/<N>/bin`の順に探す.

```
../win/run-tests.sh -P 2 -j 4 run misc esql-basic esql-sqlca nist:NC
```

`-P`は同時に実行する項目の数,`-j`は各autotestスイートに渡す値である.
`-t 秒数`は各項目の制限時間(既定は1200で,CIも同じ値を使う)で,これを超えた項目は止められて`TIMEOUT <項目名> (<秒数>s)`と表示され,失敗として数えられる.
その項目のログは`=== <項目名> timed out after <秒数>s`で終わり,他の項目はそのまま実行を続ける.
各項目の出力は`win-logs/<項目名>.log`(名前の`:`と`@`は`_`に,`+`と`/`は`-`に置き換える.`run@1/2`は`win-logs/run_1-2.log`)に書かれ,失敗した項目は最後に一覧表示される.
GitHub Actionsでは失敗した項目のログが折りたたみグループでも出力され,失敗したジョブは`win-logs/`,`*.dir/`(スイートの部分の`*.pK/*.dir/`を含む),NISTの`report.txt`を
`windows-test-<グループ名>-log`という名前のアーティファクトにアップロードする.

このスクリプトは手元のWindows環境のGit Bashでも使える.`win/make-install.ps1`でHagane COBOLをインストールし,
生成済みのテストスクリプトと`atconfig`をこのディレクトリに置き(Linux上でここで`make`すると生成される.
`.github/workflows/windows-generate-test-scripts.yml`を参照),
`.github/workflows/windows-test.yml`の「Set up test environment」ステップと同じようにテスト環境を整える
(`atlocal-win.env`からの`atlocal`の作成,`atconfig`内のパス,`CLASSPATH`,ESQLのスイート用の`embed_db_info.sh`).
ESQLのスイートを実行する前には,`win/start-test-postgresql.ps1`でPostgreSQLを起動しておく.
ESQLのスイートを手で(`./esql-basic`のように)実行した場合はデータベース`testdb`を使う.
別のデータベースを使いたい場合だけ`ESQL_TEST_DB_NAME`を設定する(そのデータベースは作成済みである必要がある).
