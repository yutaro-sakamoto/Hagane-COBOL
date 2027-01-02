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

リポジトリルートの`./test-all`は、CIのLinuxジョブ(`.github/workflows/test-all.yml`)が実行しているスクリプトで、
同じテスト一式を手元で並列に回せる。push前に変更に関係するタスクだけを先に流すのに使う。**sandbox無効で実行すること。**

- 作業ツリー(未コミットの変更を含む)を`.test-all/tree-{sjis,utf8}`に複製してビルドするので、in-treeのビルドや`local/`には触れない。
- タスクは`test:{sjis,utf8}:<スイート>`(長いスイートは番号順に分割され、`run`は`run.1`と`run.2`になる)、`nist:{sjis,utf8}:<モジュール>`、
  `esql:*`(専用のPostgreSQLを起動する)、`unit:libcobj`、`smoke:spring-boot`。依存するビルドやDB起動は自動で追加される。
- 終了コードは全タスク成功で0、それ以外は1、オプションの誤りは2。詳細は`./test-all -h`。

```bash
./test-all -l                            # タスクの一覧
./test-all 'test:sjis:run.*' 'nist:*:NC' # パターン(bashのglob)で選んで実行
./test-all -x 'esql:*' -x 'pg:*'         # ESQLタスクとPostgreSQLの起動を外す
./test-all -f 'test:sjis:*'              # 最初の失敗で全体を止める
```

- ログは`.test-all/logs/`、autotestの失敗の詳細は`.test-all/tree-*/tests/<スイート>.dir/`(分割したK番目は`tests/<スイート>.p<K>/<スイート>.dir/`)。
  `.test-all/`は実行中でなければ消してよい。
- Docker、`nkf`、PostgreSQLが無いと、それぞれ`unit:libcobj`、`test:utf8:cobol_utf8`、`esql:*`はSKIPになる。

### テストランナー自体のテスト(ci-tests/)

**`test-all`か`win/run-tests.sh`、`.github/workflows/`のジョブの構成を変更したら`ci-tests/`のテストを回し、変更した振る舞いのテストを追加すること。**
ビルドは不要で、両方で2分20秒ほどかかる。

```bash
bash ci-tests/test-all.test.sh                 # Linuxのみ。/tmpを使うのでsandbox無効で実行
bash ci-tests/run-tests.test.sh
T_FILTER='l_shard*' bash ci-tests/test-all.test.sh   # テスト関数名のパターンで一部だけ実行
```

### CIの構成と既知のフレーク

- Linuxのテストは`test-all (ubuntu:26.04, sjis, 1/3) / test`のようなOS × 文字コード × シャードのジョブ、Windowsのテストは`windows-test (1)`〜`(4)`(`win/run-tests.sh`、ログは`tests/win-logs/`)で走る。失敗したジョブはログをアーティファクトに残す。
- pull requestが開いているブランチへのpushでは、`test on push`のrunはskipされる。結果は`test on pull request`のrunで見る。
- Amazon Linux 2023のテスト(`test-all (amazonlinux:2023, ...)`)は、リリース用のPRと、`test on pull request`の手動実行(`workflow_dispatch`)でだけ走る。リリース用のPRかどうかは、タイトルが`Release Hagane COBOL `で始まるか(例: `Release Hagane COBOL 3.1.0`)で決まるので、**リリース用のPRのタイトルは必ずこの形にする**。タイトルを後から直したときは、次のpushから効く(runの再実行では効かない)。
- mainで必須のチェックは`pull-request.yml`の集約ジョブ`pr-checks`だけ。**`pull-request.yml`にジョブを追加したら`pr-checks`の`needs`にも追加すること。**また`pull-request.yml`のトリガには`paths-ignore`などのパスの絞り込みを付けない(ドキュメントだけのPRでも`pr-checks`が要る。`push.yml`の`paths-ignore`はそのまま)。
- Linuxのテストと静的解析は、パッケージをインストール済みのイメージ(`ci/images/`、GitHub Container Registry)の中で動く。パッケージは`ci/images/*/install-deps.sh`に追加する。詳細は`ci/images/README.md`。
- AlmaLinux 9の`test:*:file-lock*`が`COB4J_REAL_JAVA does not point at a real java`を大量に出して落ちることがある。既存の問題なので`gh run rerun <run-id> --failed`する。
- GradleがMaven Centralから`429 Too Many Requests`を受けて落ちることがある(ランナーのIPを共有する他の利用者の分も数えられる)。コードの問題ではないので`gh run rerun <run-id> --failed`する。
  - 対策として、シードジョブ`gradle-seed`(`.github/workflows/gradle-seed.yml`、`pull-request.yml`と`push.yml`の両方から毎回呼ぶ)が全ての依存を集めてGradleのキャッシュを保存する。`test-all`のジョブはそれを読むだけ(`GRADLE_BUILD_ACTION_CACHE_KEY_JOB: gradle-seed`、`cache-read-only: true`)。PRでは集めた依存をアーティファクト`gradle-deps`で`docker-image`のDockerビルドにも渡す(`GRADLE_RO_DEP_CACHE`)。依存の解決は`ci/gradle/resolve-dependencies.gradle`の`resolveAllDependencies`。
  - シードジョブは依存が揃わなくても警告(`::warning::`)を出すだけで成功する。429が出たら、シードジョブのログかSummaryの`Gradle dependencies: ...`(`all in the cache (offline)`/`downloaded (online, attempt N)`/`could not be resolved`)と、`test-all`のステップ「Setup Gradle」の「Restore Gradle state from cache」で`gradle-seed`のキーを復元したかを見て切り分ける。実際に復元したエントリは`Cache hit for restore-key: …`の行に出る(`Restored cache entry with key …`の行は要求したキーを出すだけで、別のエントリにフォールバックしても`gradle-seed`のキーが出る)。`docker-image`はステップ`Build a docker image`の`Gradle dependencies: ...`で依存を受け取ったかが分かる。シードジョブが`could not be resolved`なら、`--failed`ではシードジョブが再実行されないので、`gh run rerun <run-id>`で全体を再実行する(キーにrunのattemptが入るので、取り直したキャッシュが新しいエントリとして保存される)。
- `pull-request.yml`の全ジョブが`pr-checks`の`needs`にあることと、トリガにパスの絞り込みが無いこと、Gradleを使うジョブが`gradle-seed`を`needs`に持つことは、ci-testsの`l_ci_pr_checks_needs_every_job`と`l_ci_pull_request_runs_for_every_change`、`l_ci_gradle_seed_runs_before_the_gradle_jobs`が検査する。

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
- .devcontainer/ - 開発用のDev Container(パッケージは`ci/images/`の`install-deps.sh`を使う)。`playground/`(Shift_JIS版)と`playground-utf8/`(UTF-8版)はGitHub Codespacesで試すためのもので、リリース済みのイメージを使い(Dockerfileは共通)、`samples/playground/{sjis,utf8}/`のサンプルを開く。`sjis/HELLO.cbl`はShift_JISなのでEdit/Writeで編集しない。全て`check-dev-container.yml`が検査する
- samples/ - サンプル。`playground/`はCodespaces用(`telemetry/`はトレースをJaegerで見るサンプル)、`aws-ecs-fargate/`はESQLを使うCOBOLバッチをECS+FargateとAurora PostgreSQLで動かすCDK(Java)のサンプルで、利用者がディレクトリごとコピーして自分のリポジトリにする前提。両者は`aws-ecs-fargate/cobol/`のCOBOLプログラムを共有し、Shift_JIS版とUTF-8版の両方でコンパイルするためASCIIだけで書く。CIでは`docker-image.yml`(このコミットのコンパイラで実行)と`aws-sample.yml`(`scripts/lint.sh`と`scripts/check-infra.sh`。CDKの単体テスト、cdk-nag、Spotless、SpotBugs、cfn-lintなど)が検査する
- test-all - CIのLinuxテスト一式をローカルで並列実行するスクリプト。CIのテストジョブもこれを使う。「test-all: CIのテスト一式を手元で回す」の節を参照
- win/run-tests.sh - WindowsのCIがテストの項目を並列に実行するスクリプト(Git Bash用)。使い方はスクリプト冒頭のコメントと`tests/README.md`の「Running tests on Windows」
- ci-tests/ - `test-all`と`win/run-tests.sh`自体のテスト。「テストランナー自体のテスト(ci-tests/)」の節を参照
- .claude-work/ - Claudeの作業用ディレクトリ(git管理外)。「作業用ディレクトリ」の節を参照
- .test-all/ - `./test-all`の作業ディレクトリ(git管理外)。複製したソースツリー、ログ、PostgreSQLのデータが入る。実行中でなければ`rm -rf .test-all`で消してよい
- local/ - `make install`のインストール先(git管理外)
- wt/ - `git worktree`の置き場(git管理外)

# ファイル種別ごとの注意事項

対象ファイルを読んだときだけ読み込まれるルールを`.claude/rules/`に置いている（CRLF改行、Shift_JISの.atファイル、PMDの制約など）。全部を常時読む必要はない。
