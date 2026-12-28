# Hagane COBOL playground

`cobj`, the compiler of Hagane COBOL, is already installed here.
Open a terminal (menu: Terminal > New Terminal) and run the commands for the encoding you chose when you created this environment.

Shift_JIS:

```bash
cd samples/playground/sjis
cobj HELLO.cbl
java HELLO
```

UTF-8:

```bash
cd samples/playground/utf8
cobj HELLO.cbl
java HELLO
```

`cobj` translates `HELLO.cbl` to `HELLO.java` and compiles it to `HELLO.class`.
Edit `HELLO.cbl` and run the last two commands again, or add your own programs. The editor opens and saves COBOL files in the encoding you chose.

To see how a COBOL batch runs, program by program and file by file, try [telemetry](telemetry/README.md).

See [Try in your browser](https://haganecobol.org/guide/codespaces) to switch to the other encoding, and [Usage](https://haganecobol.org/guide/usage) for more.

---

Hagane COBOLのコンパイラ`cobj`は、この環境にインストール済みです。
ターミナルを開き(メニューの「ターミナル」>「新しいターミナル」)、環境を作成したときに選んだ文字コードのコマンドを実行します。

Shift_JISの場合:

```bash
cd samples/playground/sjis
cobj HELLO.cbl
java HELLO
```

UTF-8の場合:

```bash
cd samples/playground/utf8
cobj HELLO.cbl
java HELLO
```

`cobj`は`HELLO.cbl`を`HELLO.java`に変換し、`HELLO.class`にコンパイルします。
`HELLO.cbl`を編集して最後の2つのコマンドを実行し直したり、自分のプログラムを追加したりしてみてください。エディタはCOBOLファイルを、選んだ文字コードで開いて保存します。

COBOLのバッチの動きをプログラムやファイルごとに見るには、[telemetry](telemetry/README.md)を試してください。

もう一方の文字コードに切り替える方法は[ブラウザで試す](https://haganecobol.org/ja/guide/codespaces)を、使い方の詳細は[使い方](https://haganecobol.org/ja/guide/usage)をご覧ください。
