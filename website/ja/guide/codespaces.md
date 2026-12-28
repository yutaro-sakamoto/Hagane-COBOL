# ブラウザで試す

GitHubのアカウントがあれば、[GitHub Codespaces](https://github.com/features/codespaces)を使って、
ブラウザ上でHagane COBOLを動かせます。インストールは不要です。

## 1. codespaceを作成する

使いたいCOBOLソースコードの文字コードのボタンをクリックし、必要ならGitHubにサインインして、codespaceを作成します。
サンプルを試すだけなら、どちらでも構いません。

| COBOLソースコードの文字コード | |
| -- | -- |
| Shift_JIS | [![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground%2Fdevcontainer.json) |
| UTF-8 | [![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground-utf8%2Fdevcontainer.json) |

`cobj`とJavaをインストールしたVisual Studio Codeがブラウザで開きます。
初回は環境をビルドするため、起動に数分かかります。

## 2. サンプルプログラムを動かす

ターミナルで次のコマンドを実行します。ターミナルが表示されていなければ、メニューの**ターミナル** > **新しいターミナル**から開きます。

```bash
cd samples/playground/sjis # UTF-8の場合は samples/playground/utf8
cobj HELLO.cbl
java HELLO
# HELLO WORLD!
# こんにちは、Hagane COBOL!
# COUNT: 1
# COUNT: 2
# COUNT: 3
```

`cobj`は`HELLO.cbl`を`HELLO.java`に変換し、`HELLO.class`にコンパイルします。
生成されたJavaプログラムは、`HELLO.java`を開くと確認できます。

## 3. COBOLバッチのトレースを見る

`samples/playground/telemetry`は、埋め込みSQLでPostgreSQLを使う6本のCOBOLプログラムからなる小さなバッチを実行し、その様子を[OpenTelemetry](https://opentelemetry.io/)で記録するサンプルです。
3.1.0より新しいバージョンのHagane COBOLが必要です。

```bash
cd samples/playground/telemetry # リポジトリのトップディレクトリから
./run.sh
```

最後に表示されるリンクを開くと、トレースビューアのJaegerで、プログラムの呼び出し関係、それぞれの所要時間、発行したSQL文、ファイルごとの処理件数を確認できます。
続けて`./run.sh --missing-file`を実行すると、異常終了したときの見え方も確認できます。

同じバッチをAWSで動かす手順は[AWSで動かす](./aws)にあります。

## 4. 自分のプログラムを書く

`HELLO.cbl`を編集するか、同じディレクトリに自分のCOBOLファイルを追加して、同じようにコンパイルします。
ファイルエクスプローラーにドラッグすれば、手元のファイルをアップロードできます。

::: info Shift_JISとUTF-8の切り替え
codespaceには、選んだ文字コード用のコンパイラが入っています。エディタもCOBOLファイルをその文字コードで開いて保存します。
もう一方の文字コードを使うには、もう一方のボタンで別のcodespaceを作成してください。作成したファイルは引き継がれません。
:::

## 無料枠と後片付け

GitHubの個人アカウントには[毎月の無料枠](https://docs.github.com/ja/billing/concepts/product-billing/github-codespaces)があります。
超えた分が請求されるのは、アカウントに支払い方法を登録している場合だけです。登録していなければ、翌月に枠が戻るまで利用が止まります。

codespaceは使っていないと自動で停止しますが、削除するまでストレージを使います。
不要になったら、残したいファイルをダウンロードしてから、[codespaceの一覧](https://github.com/codespaces)で削除してください。

続けて[使い方](./usage)をご覧ください。手元の環境には[Linux](./linux)と[Windows](./windows)の手順でインストールできます。
