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
作業ツリーを`.test-all/`以下に複製し,そこでShift_JIS版とUTF-8版のコンパイラをビルドしてテストを並列に実行する.
使い方は[CONTRIBUTING_JP.md](../CONTRIBUTING_JP.md)の「テストの実行」を参照.
このディレクトリのスイートのタスク名は`test:sjis:<スイート名>`と`test:utf8:<スイート名>`,
ESQLのスイートは`esql:sjis:<スイート名>`と`esql:utf8:esql-utf8`である.
長いスイートはテストの番号で複数のタスクに分ける.`run`は`test:sjis:run.1`と`test:sjis:run.2`になり,`'test:sjis:run.*'`でまとめて選べる.

```
cd ..
./test-all 'test:sjis:*'               # Shift_JIS版のコンパイラで全スイートを実行する
./test-all test:utf8:misc 'esql:*'     # タスク名かglobパターンで選んで実行する
```

失敗したテストグループの詳細は`.test-all/tree-{sjis,utf8}/tests/<スイート名>.dir/`
(分割したスイートでは`.test-all/tree-{sjis,utf8}/tests/<スイート名>.pK/<スイート名>.dir/`)に残る.

## Windowsでテストを実行する

WindowsのCIは,`windows-test (1)`〜`windows-test (4)`のジョブ(`.github/workflows/windows-test.yml`)でテストを実行する.
各ジョブは`../win/run-tests.sh`に項目の一覧を渡し,いくつかずつ並列に実行する.項目には次のものを指定できる.

- `スイート名` -- このディレクトリのautotestスイート(`run`,`misc`,`esql-basic`など)
- `nist:モジュール名` -- `cobol85/`のNIST COBOL85のモジュール(`nist:NC`など)
- `スイート名@K/N` -- autotestスイートをテストの番号順にN分割したK番目(`run@1/2 run@2/2`).各部分は`スイート名.pK/`の中で実行する
- `A+B+...` -- 同じ枠の中で順に実行する項目

```
../win/run-tests.sh -P 4 -j 1 run misc esql-basic esql-sqlca nist:NC
```

`-P`は同時に実行する項目の数(既定は4),`-j`は各autotestスイートに渡す値(既定は1),`-t 秒数`は各項目の制限時間(既定は900)である.
`-s 秒数`は,出力にMSYSランタイムの致命的なエラー(`*** fatal error - `)が出た項目を,出力が増えなくなってからハングしたとみなして止めるまでの秒数(既定は120)である.
`-r 回数`は,この致命的なエラーでハングした項目(`-s`で止めたものと制限時間で止めたもの)を再実行する回数(既定は1)で,再実行は`RETRY`として報告され,結果は最後の実行のものになる.テストが失敗した項目と,致命的なエラーなしに制限時間を超えた項目は再実行しない.
CIは既定値で実行する.`-j`が2以上だとautotestはFIFOを通してテストを割り振り,その中でMSYSランタイムが異常終了してスイートがハングすることがあるためである.
ESQLの各スイートには,`win/start-test-postgresql.ps1`が起動したサーバ上に専用のデータベース(`esql-basic` -> `t_basic`)を作るので,同時に実行できる.
各項目のログは`win-logs/`に書かれ,失敗した項目は最後に一覧表示される.詳細はスクリプト冒頭のコメントを参照.

このスクリプトは手元のWindows環境のGit Bashでも使える.`win/make-install.ps1`でHagane COBOLをインストールし,
生成済みのテストスクリプトと`atconfig`をこのディレクトリに置き(Linux上でここで`make`すると生成される),
`.github/workflows/windows-test.yml`の「Set up test environment」ステップと同じようにテスト環境を整える.
