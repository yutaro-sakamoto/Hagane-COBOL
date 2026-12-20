これはHagane COBOLと呼ばれるCOBOLからJavaへのトランスパイラのリポジトリである。

# 開発方法

## 作業用ディレクトリ

**Claudeの作業用ディレクトリはリポジトリルート直下の `.claude-work/` である。** 絶対パスは `$(git rev-parse --show-toplevel)/.claude-work`。
`.claude/settings.json`の`env`で`CLAUDE_WORK_DIR`として宣言してあり、`.gitignore`で除外している。

- タスク定義(`.claude-work/task.md`)、調査メモ、一時スクリプト、CIログやアーティファクトの退避、
  ESQLテスト用のPostgreSQLクラスタ、動作確認用に書き捨てるCOBOLソースなど、
  **成果物ではない一時ファイルは全てこの下に置く**。リポジトリのルートや`/tmp`に散らかさない。
- **この配下は中身がいつ消えてもよい前提で使う**。逆に言えば、ここに残した情報を長期的な記録として当てにしない。
- worktreeで作業する場合、`.claude-work/`はworktreeごとに独立する（本体とは共有しない）。

一方、以下の2つは`.gitignore`で除外しているが**作業用ディレクトリではない。Claudeが勝手に消してはいけない**。

| ディレクトリ | 中身 | 消すとどうなるか |
|---|---|---|
| `local/` | `make install`のインストール先。`bin/cobjrun`が実行時にこの下のjarを探す | 再ビルドが必要になる |
| `wt/` | `git worktree`の実体。**未コミットの変更を含む本物のチェックアウト** | 作業が失われ、取り返しがつかない |

なお、autotestが作る`tests/{テスト名}.dir/`は生成場所をautotestが決めるため移動できない。
ESQLテストのUnix socketも、パスの107バイト制限を超えるおそれがあるため`.claude-work/`配下には置かない。

## ビルド方法

トップディレクトリのconfigure.acや各フォルダのMakefile.amを修正したときは、トップディレクトリで以下のコマンドを実行する

```bash
autoreconf && ./configure --prefix=local/ && make && make install
```

それ以外のコードを修正したときは、以下のコマンドを実行する

```bash
./configure --prefix=/local/ && make && make install
```

インストール先はlocal/であることに注意。

### ビルド時の落とし穴

- **sandboxを無効にする**: `make` / `make install` / `./format` / `./test-all` / `tests/`配下のテスト実行は、libcobjのビルドでGradle wrapperが`~/.gradle/`に書き込むため(`./test-all`はさらにESQLテスト用のPostgreSQLとSpring Bootのsmoke testがポートを開くため)、デフォルトのsandboxでは`Read-only file system`で失敗する。これらは最初から`dangerouslyDisableSandbox: true`で実行する（`configure`と`autom4te`はsandbox内で動く）。
- **UTF-8ビルドは`touch cobj/*.m4`が必須**: `./configure --enable-utf8`の後は必ず`touch cobj/*.m4 && make`する。`cobj/scanner.l`と`cobj/pplex.l`はm4生成物だがgitにコミットされており、checkout直後は`.l`と`.l.m4`のmtimeが同じでmakeが再生成しない。結果、Cコードは`I18N_UTF8`定義済みなのにレキサーはShift_JIS版という混成ビルドができ、日本語の利用者定義語が全滅する。`tests/cobol_utf8`が大量に「syntax error」で落ちたらまずこれを疑う（コードの不具合ではない）。SJIS版に戻すときも同様。
- **`Makefile.in`と`configure`は手で編集しない**: これらは`Makefile.am`と`configure.ac`からautoreconfが自動生成するファイル。編集するのは常に`.am`/`.ac`のほうで、生成物はautoreconfで作り直す。
- **autoreconfの出力は確認してからコミットする**: この環境で実行するとaclocal.m4からgettext/libtoolのm4マクロが脱落するなど、意図しない環境差分が混ざることがある(2026-08-05に15000行超の差分を確認)。CIはチェックイン済みのconfigure/Makefile.inをそのまま使うため、壊れた再生成ファイルをコミットするとビルドが壊れる。コミット前に`git diff --stat`で変更が意図した範囲に収まっているか確認すること。

## テスト方法

**テストの全体はCIで回す。** ローカルでスイート全体を流すと時間がかかりすぎるため、
一通り修正したらpushしてCIに任せ、結果は`gh`で確認するのが基本の流れ。

ただし、**変更箇所に対応するテストケースだけをローカルで先に回してからpushする**のは、状況に応じて選んでよい。
不具合の修正中で同じテストを何度も回す場合や、CIの1往復が惜しい小さな変更では、そのほうが速い。
逆に、複数OSでの差異が問われる場合は、ローカルで確かめても意味が薄いのでCIに任せる。
ローカルで先に回すときは、後述の`./test-all`でタスクを選んで実行するのが手軽(Shift_JIS版とUTF-8版の両方をCIと同じ手順でビルドする)。

tests/以下の構成:

- cobol85/ - COBOL 85の文法に基づくテストコード
- \*.at - たとえばmisc.atであれば、misc.src/以下のどのテストスクリプトを参照するかを定義する。command-line-options.at等も同じ規則。
  - makeを実行するとテストスクリプトが生成される。`make misc`とすればmisc.atに基づいて生成され、tests/で`./misc`を実行すれば走る。

ローカルで一部だけ回すときは、関係ない部分を`#`でコメントアウトしてから`make`でスクリプトを再生成する
(COBOL85以外はテストが長くなることがあるため)。実行は`{テスト名}.dir/`で行われ、失敗の記録はテスト終了後もそこに残る。

### test-all: CIのテスト一式を手元で回す

リポジトリルートの`./test-all`は、CIのLinuxジョブ(`.github/workflows/test-all.yml`)が実際に実行しているスクリプトで、
同じテスト一式を1台のマシンで並列に回せる。push前に変更に関係するタスクだけを先に流す用途に使う
(全タスクの実行は重いので、基本は上のとおりCIに任せる)。**sandbox無効で実行すること。**

- 作業ツリー(未コミットの変更と、無視されていない未追跡ファイルを含む)を`.test-all/tree-*`に複製し、
  そこでShift_JIS版とUTF-8版のコンパイラをビルドする。in-treeのビルド結果や`local/`には触れない。UTF-8版の`touch cobj/*.m4`も自動で行う。
- タスクはautotestの各スイート(`test:{sjis,utf8}:<スイート>`。長いスイートは`SPLIT_TESTS`の指定で番号順に分割され、`run`は`test:{sjis,utf8}:run.1`と`run.2`の2タスクになる)、NIST COBOL85(`nist:{sjis,utf8}:<モジュール>`)、
  ESQL(`esql:*`。`initdb`/`pg_ctl`で専用のPostgreSQLを起動するのでPostgreSQLのサーバーバイナリが要る)、
  libcobjの単体テスト(`unit:libcobj`)、Spring Bootのsmoke test(`smoke:spring-boot`)。
  静的解析(linter)は含まない(それぞれのCIワークフローで走る)。
  選んだタスクが依存するビルドやDB起動は自動で追加される。どのタスクにも一致しないパターンはエラー(終了コード2)。
- 終了コードは全タスク成功で0、それ以外は1(オプションの誤りは2)。実行されなかったタスクも失敗に数える。
- `-f`/`--fail-fast`を付けると、最初のタスクが失敗した時点(`TEST_ALL_STRICT=1`ではSKIPも失敗扱い)で走っているタスクを止めて終了コード1で終わる。
  summaryでは、止めたタスクは`FAIL <タスク名> stopped (--fail-fast)`、始めなかったタスクは`did not run (pending)`と表示され、どちらも失敗に数える。止めたタスクのログ末尾には`=== stopped by --fail-fast (<理由>)`が付く。CIはこのオプションを使わない(全部の失敗を見るため)。
- 使い方の詳細はスクリプト冒頭のコメント(`./test-all -h`)。よく使うのは次のとおり。

```bash
./test-all -l                            # タスクの一覧
./test-all 'test:sjis:run.*' 'nist:*:NC' # パターン(bashのglob)で選んで実行
./test-all -x 'nist:*'                   # 除外して実行
./test-all -j 8 -t 4 'test:utf8:*'       # 同時タスク数 / autotestの-j
./test-all -x 'esql:*' -x 'pg:*'         # ESQLタスクとPostgreSQLの起動を外す
./test-all -f 'test:sjis:*'              # 最初の失敗で全体を止める(--fail-fast)
```

- 分割したスイートには`test:sjis:run`のような元の名前のタスクは無い(このパターンはどのタスクにも一致せずエラーになる)。
  まとめて選ぶときは`'test:sjis:run.*'`とする。
- ログは`.test-all/logs/<タスク名の:を_に置換>.log`(例: `test_sjis_run.1.log`)。autotestの失敗の詳細は
  `.test-all/tree-{sjis,utf8}/tests/<スイート>.dir/`に残る。分割したスイートのK番目は`tests/<スイート>.p<K>/`の中で
  実行されるので、`.test-all/tree-{sjis,utf8}/tests/<スイート>.p<K>/<スイート>.dir/`に残る。
  `.test-all/`は実行中でなければ`rm -rf .test-all`で消してよい。
- 環境によって手元の結果がCIと変わるもの(コードの問題ではない):
  - Dockerが無いと、`unit:libcobj`はSKIPになる(Testcontainersを使うテストがあるため。一部だけ実行することはしない)。
  - `nkf`が無いと`test:utf8:cobol_utf8`はskipになる。
  - PostgreSQL(`initdb`/`pg_ctl`)が無いと、起動時に警告が出て`esql:*`はSKIPになる(rcは0のまま。CIが設定する`TEST_ALL_STRICT=1`のときだけ失敗扱い)。PostgreSQLの無い環境では`./test-all -x 'esql:*' -x 'pg:*'`でESQLタスクとDB起動を明示的に外す。
  - localhost:5432で何かが待ち受けていると、`esql:sjis:esql-sqlca`のconnect-disconnectが落ちる(起動時に警告が出る)。

### テストランナー自体のテスト(ci-tests/)

`test-all`と`win/run-tests.sh`はテストを回す側のスクリプトなので、不具合があると落ちたテストを見逃す。
**どちらかを変更したら`ci-tests/`のテストを回し、変更した振る舞いのテストを追加すること。**
本物のスクリプトを偽のタスク・スイートで動かすもので、ビルドは不要。両方で2分20秒ほどかかる。

```bash
bash ci-tests/test-all.test.sh                 # test-allのテスト(Linuxのみ。flockとGNU timeoutが要る。/tmpを使うのでsandbox無効で実行)
bash ci-tests/run-tests.test.sh                # win/run-tests.shのテスト(LinuxとWindowsのGit Bash)
T_FILTER='l_shard*' bash ci-tests/test-all.test.sh   # テスト関数名のパターンで一部だけ実行
```

`test-all.test.sh`は一時的なgitリポジトリで`test-all`を実行し、環境変数`TEST_ALL_TASK_DEFS`で
タスク定義を偽のものに差し替える(このテスト専用。説明はスクリプト冒頭のコメント)。
CIでは`.github/workflows/test-runners.yml`(`pull-request.yml`/`push.yml`のジョブ`test-runners`)が、
Linuxで`shellcheck --severity=error`(`test-all`、`win/run-tests.sh`、`ci-tests/*.sh`)と両方のテストを、
WindowsのGit Bashで`run-tests.test.sh`を実行する。

### CIの既知のフレーク

LinuxのテストはOS × 文字コード(sjis, utf8) × シャード(1/3, 2/3, 3/3)のmatrixで`test-all`を呼ぶジョブに集約されており、ジョブ名は`test-all (ubuntu:26.04, sjis, 1/3) / test`のような形になる(AlmaLinux 9のジョブはpull_requestでのみ走る)。同じリポジトリに開いたpull requestがあるブランチへのpushでは、`test on push`(`push.yml`)のrunは最初のジョブ`open-pull-request`のあと全ジョブがskippedになる。同じジョブ(とAlmaLinux 9など)をベースブランチとのマージで走らせる`test on pull request`(`pull-request.yml`)のrunを見ること。デフォルトブランチと`develop`へのpush、手動実行(workflow_dispatch)はskipせず、pull requestにコンフリクトがあるとき(pull requestのrunが起動しないため)や、マージ可能かが未計算のとき、pull requestの検索に失敗したときも全部走る。pull requestを開く前にpushしたコミットは両方で1回ずつ走る。`pull-request.yml`の最後のジョブ`pr-checks`は他の全ジョブを`needs`に持つ集約ジョブで(`if: always()`)、全ジョブがsuccessのときだけ成功する(failure・cancelled・skippedがあると失敗)。mainのルールセットで必須にするステータスチェックはこれ1つ。**`pull-request.yml`にジョブを追加したら`pr-checks`の`needs`にも追加すること**(漏れたジョブは落ちてもマージを止めない)。`push.yml`には同じ名前のジョブを置かない。paths-ignoreのファイル(`*.md`、`ChangeLog`、`NEWS`、`README`、`COPYING`)だけを変えたpull requestではrunが起動しないので、`pr-checks`も報告されない。失敗したジョブは失敗タスクのログを折りたたみグループで出力し、`.test-all/logs/`とautotestの`.dir/`(分割したスイートの`tests/*.p<K>/*.dir/`を含む)を`test-all-ubuntu-26.04-sjis-1-3`のような名前のアーティファクトにアップロードする。

`test-all`と`windows-generate-test-scripts`のジョブは、必要なパッケージをインストール済みのCI用イメージ(`ghcr.io/<owner>/hagane-cobol-ci:<OS>-<ハッシュ>`、元は`ci/images/{ubuntu-26.04,almalinux-9}/`の`Dockerfile`と`install-deps.sh`)の中で動く。静的解析の`static-analysis`ジョブも同様に、`ci/images/static-analysis/`から作るイメージ(`hagane-cobol-ci:static-analysis-<ハッシュ>`、ベースは`almalinux:9`)の中で動く。テストジョブと静的解析ジョブの前に`.github/workflows/ci-image.yml`(ジョブ`ci-image / image`)が、ディレクトリの中身のハッシュをタグにしたイメージをGitHub Container Registryで探し、無ければビルドしてpushする(`ci/images/`を変えた直後の1回は数分長くなる)。`.github/workflows/ci-image-refresh.yml`が毎日同じタグで作り直してパッケージの更新を取り込む。通常のrunはイメージを削除しない。削除するのはscheduleの`ci-image-refresh.yml`(手動実行はデフォルトブランチのときだけ)が`ci-image.yml`の入力`prune`ですべてのイメージを作り直したあとだけで、作り直したイメージとそのタグが以前指していたイメージ、各ブランチの`ci/images/`に一致するイメージ(ブランチがある限り残る)、直近7日以内にpush・更新されたバージョン、残すイメージが参照するmanifestを残し、それ以外(削除されたブランチや古いコミットのイメージ、作り直しで残る7日より古いタグ無しのイメージ)を削除する(削除の失敗は警告のみ)。ジョブはイメージをdigestではなくタグで指定して開始時にpullするので、`--failed`での再実行でもその時点のイメージを使う。どのブランチにも無くなった`ci/images/`のrunを、そのイメージの最後のpush・作り直しから7日以上たってから再実行したとき(と、タグで指定するようになる前のdigestで指定したrunの再実行)だけ、コンテナの初期化時にpullが`manifest unknown`/`not found`で失敗することがある。その場合は`--failed`を付けずに`gh run rerun <run-id>`でrun全体を再実行すると、イメージがビルドし直される。イメージが無くpushもできないとき(forkからのpull requestなど)は`ci-image`が警告を出し、ジョブはベースのイメージ(`ubuntu:26.04`/`almalinux:9`)で自分でインストールする(`test-all`と`static-analysis`はそれぞれの`install-deps.sh`を実行し、`windows-generate-test-scripts`はautotestのスクリプト生成に要る数個のパッケージだけを入れる)。パッケージを追加するときは`install-deps.sh`を変更する(`test-all.yml`や`static-analysis.yml`には書かない。静的解析のツールは`ci/images/static-analysis/install-deps.sh`)。詳細は`ci/images/README.md`。

WindowsのテストはWindowsのビルドとテストスクリプト生成のあと、`.github/workflows/windows-test.yml`を4グループのmatrixで呼ぶジョブ(`windows-test (1)`〜`windows-test (4)`)で走る。各ジョブは`win/run-tests.sh -P 2 -j 4 -t 1200 <項目...>`を実行する(項目はautotestのスイート名、`nist:<モジュール>`、スイートを番号順にN分割したK番目の`<スイート>@K/N`、同じ枠で順に流す`A+B`形式。詳細はスクリプト冒頭のコメント)。`run`は`run@1/2`と`run@2/2`に分割し、`run@1/2`はグループ4、`run@2/2`はグループ2で走る。分割した部分は`tests/<スイート>.p<K>/`(`tests/`のファイルへのリンク。Git Bashではコピー)の中で実行される。NISTのモジュールとESQLスイートは分割できない。ESQLスイートは`test-all`と同じ名前の専用DB(`esql-basic`→`t_basic`)を`createdb`で作り`ESQL_TEST_DB_NAME`を渡して実行するので並列に走り、グループ3・4に分散している(ESQLを含むグループだけがPostgreSQLを起動する)。項目ごとのログは`tests/win-logs/<項目>.log`(`:`と`@`は`_`、`+`と`/`は`-`に置換。`run@1/2`は`run_1-2.log`)、失敗した項目はログ末尾に`FAIL`で並び折りたたみグループでログが出る。`-t`は項目ごとの制限時間(秒)で、これを超えた項目は`TIMEOUT <項目> (1200s)`の行を出して失敗し(ログ末尾は`=== <項目> timed out after 1200s`)、他の項目はそのまま続く。失敗時のアーティファクトは`windows-test-<グループ>-log`(`tests/win-logs/`、`tests/*.dir/`、分割した部分の`tests/*.p<K>/*.dir/`、NISTの`report.txt`)。

AlmaLinux 9のfile-lock系スイート(`test-all (almalinux:9, ...)`ジョブ内の`test:*:file-lock*`タスク)が`COB4J_REAL_JAVA does not point at a real java`を大量に出して落ちることがある。コード変更なしの再実行で成功するリポジトリ全体の既存問題。自分の変更を疑う前に失敗ログ(またはアーティファクトを`gh run download`したもの)で確認し、該当すれば`gh run rerun <run-id> --failed`する。なお`test-all`のmatrixは`fail-fast: false`なので、1ジョブが落ちても他のジョブはcancelされない。

Gradleを使うジョブ・タスク(`test-all`のビルド・`unit:libcobj`・`smoke:spring-boot`のほか、libcobjの単体テスト、Javadoc、静的解析、Webサイト、Windowsのビルド、Dockerイメージのビルドなど)が、Maven Centralからの依存ライブラリの取得で`429 ... Too Many Requests`を受けて落ちることがある。多数のジョブが同時にダウンロードするためで、`libcobj/gradle.properties`と`samples/spring-boot-smoke/gradle.properties`の`systemProp.org.gradle.internal.repository.*`でGradleの試行回数を増やして(最大6回、待ちは5秒から倍々)緩和している(ローカルのビルドにも効く)。また、Gradleを使うCIのジョブ(`test-all`、unit-test、website、windows-build、javadoc、check-missing-javadoc、static-analysis)は`gradle/actions/setup-gradle`で依存ライブラリをキャッシュする。キャッシュを書くのはデフォルトブランチのrunだけで、他のrun(pull requestなど)は読むだけなので、ほとんどダウンロードしない。ただし、デフォルトブランチのrunがまだ今の依存ライブラリを含むキャッシュを書いていないとき(ジョブ構成を変えた直後など)、キャッシュが7日間使われず消えたとき、依存ライブラリを追加・更新したとき(Dependabotなど。新しいものは1回ダウンロードされる)は従来どおりダウンロードし、429を受けることがある。それでも落ちたらコードの問題ではないので`gh run rerun <run-id> --failed`する。

## コード変更終了後

一通りコードの修正が完了したら、トップディレクトリで`./format`を実行してコードを整形すること。
(Stopフックの`.claude/hooks/format-on-stop.sh`が変更のあったC/Javaソースを検出して自動実行するが、手動で実行しても構わない)
また、`code-reviewer`と`docs-sync-inspector`のサブエージェントを**同一メッセージ内で同時に**呼び出して、コードレビューとドキュメントの更新を並行して実施すること。
コードレビューに組み込みの`/code-review`スキルを使ってはいけない(トークン消費が大きいため`.claude/settings.json`の`skillOverrides`で非表示化済み。ユーザが明示的に`/code-review`と打った場合のみ動く)。レビューは常に`code-reviewer`サブエージェントで行う。

## サブエージェントの使い分け

以下は`.claude/agents/`で定義している。`docs-sync-inspector`以外は**読み取り専用**で、報告するだけでコードは変更しない。調査やログ確認を自分の会話に抱え込まずに委譲することで、メインの文脈を実装そのものに使えるようにする。

| エージェント | 使う場面 |
|---|---|
| `cobj-explorer` | 「この構文/機能はどこで処理されている?」を調べるとき。cobj/の1万行級のCソースやlibcobjの104ファイルを横断する調査は、**自分でgrepせず必ずこれに投げる** |
| `ci-triage` | CIが失敗したとき。`gh`でログを取り、既知のフレークか本当の回帰かを判定する。**巨大なCIログを自分で読まない** |
| `commit-preflight` | コミット/PRの直前。生成物の混入、CRLF・Shift_JISの事故、フォーマット漏れ、PMD違反を検査する |
| `code-reviewer` | 実装が一段落したとき、コミット前 |
| `docs-sync-inspector` | コード変更後にドキュメントの整合を取るとき。**これだけはドキュメントを実際に編集する**(コードは変更しない) |

複数を同時に走らせられる場面(レビューとドキュメント更新など)では、1つのメッセージ内で複数のエージェントを呼び出して並行させること。

## IssueとPull Requestの書き方

ClaudeがIssueやPull Requestを作成・更新するときは、以下に従う(`/pr`・`/local-pr`スキルを使う場合も、使わずに作る場合も同じ)。

- **タイトルは英語**で書く。
- **本文は前半を英語、後半を同じ内容の日本語**で書く。両者の間は`---`の水平線で区切る。
  - 日本語の部分は英語の部分の翻訳であり、内容(見出し、箇条書き、リンク、注意書き)を揃える。片方にだけ情報を足さない。
  - PRテンプレートがある場合は、英語・日本語のそれぞれでテンプレートの見出しに従う。
- 後から本文を編集するときも、英語と日本語の両方を同じように更新する。

## git

- **リモート名は環境によって異なる**。`origin`が存在しない構成もあるので、pushや`gh`の操作の前に必ず`git remote -v`で宛先を確認すること。
  - 上流は opensourcecobol/opensourcecobol4j。PRは上流の**デフォルトブランチ**に出す(`/pr`)。
    ブランチ名を決め打ちにせず、`git remote show <リモート名>`の`HEAD branch`か`gh repo view <owner>/<repo> --json defaultBranchRef`で取得すること。
  - 自分のフォークは上流へ出す前の確認用に使う。PRのソースブランチはそちらにpushし、必要ならフォーク内でDraft PRを出してCIを回す(`/local-pr`)。
- **`git commit`は変更済みの追跡ファイルを全て巻き込む**: `.git/hooks/pre-commit`が`./format`を実行したあと`git add -u`をするため、明示的に`git add`したファイルだけをコミットすることはできない。生成物などを意図的に除外したい場合は`git commit --no-verify`を使う(この場合`./format`も走らないので必要なら手動で実行する)。またフックが`./format`経由でgradleを呼ぶため、**コミット自体もsandbox無効化が必要**。
- **`CLAUDE.md`と`.claude/`はgit管理下**。`git worktree add`で自動的にチェックアウトされるので、worktreeにリンクを張る必要はない。ただし`.claude/settings.local.json`（通知フックなどマシン固有の個人設定）は`.gitignore`で除外しているので、worktreeで使いたい場合は各自でコピーする。

# フォルダ構成

以下に主要なフォルダとファイルの説明を示す。

- cobj/ - COBOLからJavaへの変換のためのコードを格納
  - cobj.c - cobjコマンド(Hagane COBOLのメインコマンド)のコード
  - codegen.c - COBOLからJavaへのコード生成を行うコード
  - esql.c - EXEC SQL文の解析と処理を行うコード
  - esql-scanner.l - flex向けのEmbedded SQLレキサー定義
  - esql-parser.y - bison向けのEmbedded SQLパーサー定義
  - typeck.c - codegen.c実行前に型チェックなどの多様な処理を行うコード
  - parser.y - bison向けのCOBOLパーサー定義
  - scanner.l - flex向けのCOBOLレキサー定義
  - scanner.l.m4 - m4マクロで、scanner.lを生成するためのファイル
- libcobj/ - libcobj.jarのためのコードを格納する。libocobj.jarは、COBOLからJavaへの変換で生成されたJavaコードが依存するライブラリ
  - javadoc-i18n/ - libcobjのJavadocの英訳(`en/*.yaml`、日本語の原文をキーとする)。ソースのJavadocは日本語のまま書き、英語版は`./gradlew javadocEn`でこの訳を差し込んで生成する。詳細は同ディレクトリのREADME.md
- website/ - GitHub Pagesで公開するWebサイト(VitePress)のソース。英語版は直下、日本語版はja/以下。libcobjのJavadocはCIがビルド時に追加する(英語版は`/javadoc/libcobj/`、日本語版は`/ja/javadoc/libcobj/`)
  - public/language.js - サイトとJavadocが共有する言語処理。切り替えた言語を記憶し、外部から英語版トップページに来た訪問者だけを、記憶した言語(無ければブラウザの言語)で日本語版へ振り分ける。`/x`と`/ja/x`を対応づけるため、ページは両言語で同じパスに置く
  - public/brand/ - ロゴとアイコン(favicon、README・ナビゲーションバーのロゴ、SNS用画像)。画像はCC BY 4.0で、ファイル一覧・配色・利用ガイドラインは同ディレクトリのREADME.md。`public/`以下はページとしてビルドせずそのまま配信する(`srcExclude`)
  - .vitepress/theme/ - デフォルトテーマにCSS(`custom.css`)を足したカスタムテーマ
- test-all - CIのLinuxテスト一式をローカルで並列実行するスクリプト。CIのテストジョブもこれを使う。「test-all: CIのテスト一式を手元で回す」の節を参照
- win/run-tests.sh - WindowsのCIがテストの項目を並列に実行するスクリプト(Git Bash用)。使い方はスクリプト冒頭のコメントと`tests/README.md`の「Running tests on Windows」
- ci-tests/ - `test-all`と`win/run-tests.sh`自体のテスト。「テストランナー自体のテスト(ci-tests/)」の節を参照
- .claude-work/ - Claudeの作業用ディレクトリ(git管理外)。「作業用ディレクトリ」の節を参照
- .test-all/ - `./test-all`の作業ディレクトリ(git管理外)。複製したソースツリー、ログ、PostgreSQLのデータが入る。実行中でなければ`rm -rf .test-all`で消してよい
- local/ - `make install`のインストール先(git管理外)
- wt/ - `git worktree`の置き場(git管理外)

# ファイル種別ごとの注意事項

対象ファイルを読んだときだけ読み込まれるルールを`.claude/rules/`に置いている（CRLF改行、Shift_JISの.atファイル、PMDの制約など）。全部を常時読む必要はない。
