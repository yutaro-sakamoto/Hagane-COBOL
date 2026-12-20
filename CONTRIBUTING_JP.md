Hagane COBOLへのコントリビュートを検討頂きありがとうございます。
下記にコントリビュートの手順を示します。

# Issues

Hagane COBOLに関するトピックは[Issues](https://github.com/yutaro-sakamoto/Hagane-COBOL/issues)に投稿してください。ただし、英語か日本語での記載をお願いします。

# Pull Requests
CIはテストとコードの静的解析を実行します。
CIの静的解析はCとJavaのソースコードがそれぞれ[clang-format](https://clang.llvm.org/docs/ClangFormat.html) and [google-java-format](https://github.com/google/google-java-format)で整形されているか、
[PMD](https://pmd.github.io/)によるJavaソースコードの静的解析でエラーや警告が表示されないかをチェックします。

Pull Request提出時には、./formatを実行してリポジトリ内のコードをフォーマットしてください。

下記にそれぞれのツールのセットアップと使用方法を説明します。

## 開発環境のセットアップ

一貫した開発環境を確保するために、[Visual Studio Code with Dev Containers](https://code.visualstudio.com/docs/devcontainers/containers)の使用を強く推奨します。以下の手順に従って開発環境をセットアップしてください。

1. [Docker](https://www.docker.com/get-started)をインストールします。
1. [Visual Studio Code](https://code.visualstudio.com/)をインストールします。
1. Visual Studio Codeに[Remote - Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers)拡張機能をインストールします。
1. リポジトリをクローンします。
1. Visual Studio Codeでリポジトリを開きます。
1. `Ctrl+Shift+P`を押して、`Dev Containers: Reopen in Container`を選択します。
1. DevContainerの起動とビルドが完了するまで待ちます。このプロセスは数分かかることがあります。
1. （オプション）`Ctrl+Shift+@`を押して、Visual Studio Codeの新しいターミナルを開きます。
1. （オプション）[gitの認証情報を設定](https://code.visualstudio.com/remote/advancedcontainers/sharing-git-credentials)します。


## テストの実行

CIはトップディレクトリの[`./test-all`](test-all)でHagane COBOLをビルドしてLinux向けのテストを実行しています。手元のLinux環境でも同じテストを実行できます。
作業ツリーの内容(未コミットの変更と、無視されていない未追跡ファイルを含む)を`.test-all/`以下に複製し、そこでShift_JIS版とUTF-8版のコンパイラをビルドして、選択したタスクを並列に実行します。そのため作業ツリー内のビルド結果や`local/`には影響しません。
タスクには、autotestの各スイート(`test:sjis:*`、`test:utf8:*`)、NIST COBOL85(`nist:*`)、ESQLのテスト(`esql:*`)、libcobjの単体テスト(`unit:libcobj`)、Spring Bootのsmoke test(`smoke:spring-boot`)があります。静的解析は含まれません(それぞれのCIワークフローで実行されます)。
長いスイートは、テストを分担する複数のタスクに分けて実行します。`run`は`test:sjis:run.1`と`test:sjis:run.2`(`utf8`も同様)になるので、両方を選ぶには`'test:sjis:run.*'`と指定します。`'test:sjis:run'`はどのタスクにも一致しません。

```
./test-all -l                            # タスクの一覧を表示する
./test-all 'test:sjis:run.*' 'nist:*:NC' # パターンに一致するタスクを実行する
./test-all -x 'nist:*'                   # パターンに一致するタスクを除いて実行する
./test-all -f 'test:sjis:*'              # 最初にタスクが失敗した時点で全体を止める
```

全タスクの実行には時間がかかるため、push前には変更に関係するタスクだけを実行し、全体はCIに任せるのが現実的です。
`-j`、`-t`、`--shard`、`-f`/`--fail-fast`などすべてのオプションはスクリプト冒頭のコメント(`./test-all -h`)を参照してください。
どのタスクにも一致しないパターンはエラーになります。終了コードは、全タスクが成功すれば0、そうでなければ1(実行できなかったタスクも失敗に数えます)、オプションの誤りは2です。
`-f`/`--fail-fast`を指定すると、どれか1つのタスクが失敗した時点(`TEST_ALL_STRICT=1`ではSKIPになった時点も)で走っているタスクを止め、終了コード1で終了します。summaryでは止めたタスクを`stopped (--fail-fast)`、始めなかったタスクを`did not run (pending)`と表示し、どちらも失敗に数えます。止めたタスクのログの末尾には`=== stopped by --fail-fast`が付きます。CIは、失敗したジョブで失敗したタスクをすべて表示するため、このオプションを使いません。
各タスクのログは`.test-all/logs/<タスク名の':'を'_'に置き換えた名前>.log`に出力され、失敗したautotestの詳細は`.test-all/tree-{sjis,utf8}/tests/<スイート名>.dir/`に残ります(分割したスイートのK番目は`.test-all/tree-{sjis,utf8}/tests/<スイート名>.pK/<スイート名>.dir/`)。
実行中でなければ、`.test-all/`は`rm -rf .test-all`で削除できます。

注意点:

* ESQLのテストは`initdb`と`pg_ctl`で専用のPostgreSQLサーバを起動するため、PostgreSQLのサーバのバイナリが必要です。自動で見つからない場合は`TEST_ALL_PG_BIN`で場所を指定してください。
  PostgreSQLが無い場合、`./test-all`は起動時に警告を出し、`esql:*`タスクを`SKIP`として扱います(`TEST_ALL_STRICT=1`のとき以外は全体の結果を失敗にしません。CIでは`TEST_ALL_STRICT=1`を設定しています)。ESQLのタスクとPostgreSQLの起動を明示的に省くには`-x 'esql:*' -x 'pg:*'`を指定してください(例: `./test-all -x 'esql:*' -x 'pg:*' -x 'nist:*'`)。
* Dockerが無い環境では、`unit:libcobj`は`SKIP`になります(一部のテストがTestcontainersを使うため)。
* `nkf`がインストールされていない場合、`test:utf8:cobol_utf8`はスキップされます。
* `localhost:5432`で何かが待ち受けていると、`esql:sjis:esql-sqlca`は失敗します。

LinuxのCIのジョブは、ビルド、テスト、静的解析に必要なパッケージをインストール済みのコンテナイメージの中で動きます。イメージは[`ci/images/`](ci/images)から作られ、パッケージの一覧は各ディレクトリにある`install-deps.sh`です(静的解析は`ci/images/static-analysis/install-deps.sh`)。パッケージを追加するときはこのスクリプトを変更してください。次のCIの実行で新しいイメージが作られます。詳細は[ci/images/README.md](ci/images/README.md)を参照してください。

WindowsのCIは4つのジョブ(`windows-test (1)`〜`windows-test (4)`)でテストを実行し、各ジョブは[`win/run-tests.sh`](win/run-tests.sh)を使います。手元のWindows環境でも、Git Bashから同じスクリプトでテストを実行できます。手順は[tests/README_JP.md](tests/README_JP.md#windowsでテストを実行する)を参照してください。

`test-all`や`win/run-tests.sh`を変更した場合は、[`ci-tests/`](ci-tests)にあるそれらのテストを実行し、変更した振る舞いのテストを追加してください。`bash ci-tests/test-all.test.sh`(Linuxのみ)と`bash ci-tests/run-tests.test.sh`(LinuxまたはWindowsのGit Bash)で実行できます。本物のスクリプトを偽のタスクやスイートで動かすもので、ビルドは不要で、2分半ほどで終わります。`T_FILTER='<パターン>'`を指定すると、名前が一致するテスト関数だけを実行します。CIでは`test-runners`ジョブ(`.github/workflows/test-runners.yml`)が、スクリプトへの`shellcheck --severity=error`とあわせてこれらを実行します。

## 静的解析の実行

> [!CAUTION]
> これらのツールの動作は他のオペレーティングシステムとは異なる場合があります。上記のVisual Studio Code with Dev Containersの環境でフォーマッタを実行することを推奨します。

### clang-formatとgoogle-java-format

Hagane COBOLのトップディレクトリで`./format`を実行してください。
`./check-format`を実行することで、フォーマットが完了したかを確認できます。

### PMD

Hagane COBOLのlibcobj/ディレクトリで下記のコマンドを実行してください。
```
./gradlew pmdMain
```

## Webサイト

[Webサイト](https://haganecobol.org/ja/)のソースは`website/`にあり、[VitePress](https://vitepress.dev/)でビルドします(英語版は`website/`直下、日本語版は`website/ja/`)。
CIがPull Requestとpushのたびにビルドし、`main`が更新されるとGitHub Pagesに公開します。
ローカルで確認するには、Node.jsをインストールした環境(CIではNode.js 22を使用)で下記のコマンドを実行してください。
```
cd website
npm ci
npm run dev
```

`npm run build`を実行すると`website/.vitepress/dist/`に静的サイトが生成され、`npm run preview`でビルド結果を確認できます。
libcobjのJavadocはCIでのみサイトに追加されるため、ローカルのビルドには含まれません。
英語版は`/javadoc/libcobj/`以下、日本語版は`/ja/javadoc/libcobj/`以下で公開されます。

言語の扱いは、WebサイトとJavadocの両方が読み込む`website/public/language.js`が担います。
訪問者が切り替えた言語を記憶します(`localStorage`のキー`hagane-cobol-language`)。サイトの外から英語版のトップページ(`/`または`/javadoc/libcobj/`)に来た訪問者は、以前に日本語を選んでいた場合、または選んでいなくてもブラウザが日本語を優先している場合に、日本語のトップページへ移動します。それ以外のページは移動させません。検索結果や共有されたリンクから開いたページはその言語のまま表示し、検索エンジンが両方の言語を登録できるようにするためです(VitePressのページは`hreflang`でも互いを示しています)。
もう一方の言語のページは、パスの先頭の`/ja`を付け外しして求めます(`/x`と`/ja/x`)。そのため、すべてのページを両方の言語で、対応するパスに置く必要があります。
`website/`のページを追加・移動・削除したときは、`website/ja/`でも同じようにしてください。

ロゴとアイコン(favicon、ロゴ、SNS用の画像)は`website/public/brand/`にあります。リポジトリの他の部分とは異なりCC BY 4.0でライセンスされています。ファイルの一覧、配色、利用ガイドラインは`website/public/brand/README.md`を参照してください。
`website/public/`以下のファイルはページとしてビルドされず、そのまま配信されます。VitePressのデフォルトテーマに追加したスタイルは`website/.vitepress/theme/custom.css`にあります。

## libcobjのJavadoc

libcobjのソースのJavadocコメントは日本語で書きます。
英語版のJavadocは、日本語の原文をキーとする`libcobj/javadoc-i18n/en/`以下の翻訳から生成されます。
Hagane COBOLのlibcobj/ディレクトリで下記のコマンドを実行してください。
```
./gradlew javadoc                   # 日本語版Javadoc (app/build/docs/javadoc/)
./gradlew javadocEn                 # 英語版Javadoc (app/build/docs/javadoc-en/)
./gradlew syncJavadocTranslations   # 追加・変更されたJavadocの文言を翻訳ファイルに反映
./gradlew checkJavadocTranslations  # 未翻訳の文言と、ソースと食い違っている翻訳ファイルを一覧表示
./gradlew testJavadocI18n           # 翻訳ツールの単体テストを実行
```

Javadocコメントを追加・変更したときは、`./gradlew syncJavadocTranslations`を実行して空の`en`を埋め、もう一度`./gradlew syncJavadocTranslations`を実行してください。
Javadocの日本語に英訳が無いものが1つでもあるか、翻訳ファイルがソースと食い違っていると、CIは失敗します。
同じ検査をローカルで行うには`./gradlew checkJavadocTranslations -PfailOnMissingTranslation`を実行してください。
詳細は[libcobj/javadoc-i18n/README.md](./libcobj/javadoc-i18n/README.md)を参照してください。
