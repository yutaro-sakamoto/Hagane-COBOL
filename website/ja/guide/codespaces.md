# ブラウザで試す

GitHubのアカウントがあれば、[GitHub Codespaces](https://github.com/features/codespaces)を使って、
ブラウザ上でHagane COBOLを動かせます。インストールは不要です。

## 1. codespaceを作成する

下のボタンをクリックし、必要ならGitHubにサインインして、codespaceを作成します。

[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground%2Fdevcontainer.json)

`cobj`とJavaをインストールしたVisual Studio Codeがブラウザで開きます。
初回は環境をビルドするため、起動に数分かかります。

## 2. サンプルプログラムを動かす

ターミナルで次のコマンドを実行します。ターミナルが表示されていなければ、メニューの**ターミナル** > **新しいターミナル**から開きます。

```bash
cd samples/playground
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

## 3. 自分のプログラムを書く

`HELLO.cbl`を編集するか、`samples/playground`に自分のCOBOLファイルを追加して、同じようにコンパイルします。
ファイルエクスプローラーにドラッグすれば、手元のファイルをアップロードできます。

::: info
この環境のコンパイラはUTF-8のソースコード用です。Shift_JISのプログラムは、先にUTF-8に変換するか、
[Docker](./docker)でShift_JIS用のイメージを使ってください。
:::

## 無料枠と後片付け

GitHubの個人アカウントには[毎月の無料枠](https://docs.github.com/ja/billing/concepts/product-billing/github-codespaces)があります。
超えた分が請求されるのは、アカウントに支払い方法を登録している場合だけです。登録していなければ、翌月に枠が戻るまで利用が止まります。

codespaceは使っていないと自動で停止しますが、削除するまでストレージを使います。
不要になったら、残したいファイルをダウンロードしてから、[codespaceの一覧](https://github.com/codespaces)で削除してください。

続けて[使い方](./usage)をご覧ください。手元の環境には[Linux](./linux)と[Windows](./windows)の手順でインストールできます。
