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
1. Visual Studio Codeに[Dev Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers)拡張機能をインストールします。
1. リポジトリをクローンします。
1. Visual Studio Codeでリポジトリを開きます。
1. `Ctrl+Shift+P`を押して、`Dev Containers: Reopen in Container`を選択します。
1. `Hagane COBOL development`を選択します。（`Hagane COBOL playground`で始まる2つはリリース済みのバージョンを試すためのものです。）
1. Dev Containerのビルドと起動が完了するまで待ちます。このプロセスは数分かかることがあります。
1. （オプション）`Ctrl+Shift+@`を押して、Visual Studio Codeの新しいターミナルを開きます。
1. （オプション）[gitの認証情報を設定](https://code.visualstudio.com/remote/advancedcontainers/sharing-git-credentials)します。

同じ環境は、GitHub Codespacesを使ってブラウザ上でも動かせます。このリポジトリの[codespaceを作成](<https://codespaces.new/yutaro-sakamoto/Hagane-COBOL>)するか、`https://codespaces.new/<自分のアカウント>/Hagane-COBOL`で自分のフォークのcodespaceを作成し、Dev Containerの構成に`Hagane COBOL development`を選んでください。

Dev Containerの中では、次のコマンドでHagane COBOLをビルドしてインストールします。`CLASSPATH`には、インストールされる`libcobj.jar`が設定済みです。

```
./configure
make
make install
```


## テストの実行

CIはトップディレクトリの[`./test-all`](test-all)でLinux向けのテストを実行しています。手元のLinux環境でも同じテストを実行できます。
作業ツリーの内容(未コミットの変更を含む)を`.test-all/`以下に複製し、そこでShift_JIS版とUTF-8版のコンパイラをビルドして、選択したタスクを並列に実行します。そのため作業ツリーや`local/`には影響しません。

```
./test-all -l                            # タスクの一覧
./test-all 'test:sjis:run.*' 'nist:*:NC' # パターンに一致するタスクを実行
./test-all -x 'esql:*' -x 'pg:*'         # ESQLのテスト以外の全タスクを実行
./test-all -f 'test:sjis:*'              # 最初に失敗したタスクで止める
```

全タスクの実行には時間がかかるので、変更に関係するタスクを実行し、全体はCIに任せてください。オプションの一覧は`./test-all -h`を参照してください。
ログは`.test-all/logs/`に出力されます。ESQLのテストにはPostgreSQLのサーバーバイナリ(`initdb`、`pg_ctl`)が、`unit:libcobj`にはDockerが必要で、無い場合はスキップされます。
test-allは、`JAVA_HOME`(または`PATH`)のJDKでHagane COBOLのビルドとGradleの実行を行うため、このJDKは17以降である必要があります。CIがJava 11で実行しているように別のJavaでテストを実行するには、`TEST_ALL_TEST_JAVA_HOME`にそのホームディレクトリを指定してください。切り替わるのはテストを実行するJVMだけで(`unit:libcobj`の単体テストを含む)、Gradle自体はJDK 17以降のまま動きます。単体テストは通常JUnit 6(Java 17以降が必要)を使いますが、この変数を指定するとJava 11向けにJUnit 5でコンパイルされるため、Java 11のAPIと、JUnitの両方のバージョンにあるAPIだけを使って書いてください。

LinuxのCIジョブは[`ci/images/`](ci/images)から作るコンテナイメージの中で動きます。パッケージを追加するときはそこの`install-deps.sh`を変更してください。詳細は[ci/images/README.md](ci/images/README.md)を参照してください。
CIは、libcobjの単体テストのカバレッジが行(C0)の80%、分岐(C1)の70%、またはパッケージごとの下限を下回った場合も失敗します。下限は[`libcobj/app/build.gradle.kts`](libcobj/app/build.gradle.kts)の`jacocoTestCoverageVerification`にあります。手元で確認するには、`libcobj/`で`./gradlew test jacocoTestCoverageVerification`を実行してください(Dockerが必要です)。レポートは`app/build/reports/jacoco/test/html/index.html`です。
Windowsでは[`win/run-tests.sh`](win/run-tests.sh)でテストを実行します。[tests/README_JP.md](tests/README_JP.md#windowsでテストを実行する)を参照してください。

`test-all`か`win/run-tests.sh`を変更したときは、`bash ci-tests/test-all.test.sh`と`bash ci-tests/run-tests.test.sh`を実行し、変更した振る舞いのテストを追加してください。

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
