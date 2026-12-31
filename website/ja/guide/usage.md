# 使い方

## コンパイルと実行

```bash
cobj [COBOLソースファイル]
java [PROGRAM-ID]
```

`cobj`はCOBOLプログラムを`[PROGRAM-ID].java`に変換し、カレントディレクトリに`[PROGRAM-ID].class`を作ります。

たとえば、次のプログラムを`HELLO.cbl`として保存します。

```cobol
       IDENTIFICATION              DIVISION.
       PROGRAM-ID.                 HELLO.
       PROCEDURE                   DIVISION.
       MAIN-RTN.
           DISPLAY "HELLO WORLD!".
           STOP RUN.
```

コンパイルして実行します。

```bash
cobj HELLO.cbl
java HELLO
# HELLO WORLD!
```

::: tip 複数のファイルはまとめてコンパイルする
複数のソースファイルをコンパイルするときは、1回の`cobj`コマンドにまとめて渡してください。ファイルごとに`cobj`を実行するよりずっと速くなります。

```bash
cobj *.cbl
```
:::

## 機械可読な診断出力 (SARIF)

`cobj`は、エラーと警告を[SARIF 2.1.0](https://docs.oasis-open.org/sarif/sarif/v2.1.0/sarif-v2.1.0.html)形式で出力できます。
CIやエディタなどのツールが、テキストを解析せずに診断を読み取れます。

```bash
# テキストの代わりにSARIFを標準エラー出力に書き出す
cobj -fdiagnostics-format=sarif PAYROLL.cbl

# テキストの出力はそのままに、SARIFをファイルにも書き出す
cobj -fdiagnostics-sarif-file=PAYROLL.sarif PAYROLL.cbl
```

たとえば、次の`PAYROLL.cbl`は、定義されていない`WS-GROS`を参照しています(正しくは`WS-GROSS`)。

```cobol
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PAYROLL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 WS-GROSS PIC 9(5).
       PROCEDURE DIVISION.
       CALC-PAY.
           MOVE 100 TO WS-GROS.
           STOP RUN.
```

`cobj -fdiagnostics-format=sarif PAYROLL.cbl`は、次の内容を出力します。

```json
{
  "$schema": "https://json.schemastore.org/sarif-2.1.0.json",
  "version": "2.1.0",
  "runs": [
    {
      "tool": {
        "driver": {
          "name": "cobj",
          "fullName": "Hagane COBOL compiler",
          "version": "3.1.0",
          "informationUri": "https://github.com/yutaro-sakamoto/Hagane-COBOL",
          "rules": [
            {
              "id": "HGC4001",
              "name": "undefined-name",
              "shortDescription": {
                "text": "A name is used but not defined"
              },
              "defaultConfiguration": {
                "level": "error"
              }
            }
          ]
        }
      },
      "invocations": [
        {
          "executionSuccessful": true,
          "exitCode": 1
        }
      ],
      "results": [
        {
          "ruleId": "HGC4001",
          "ruleIndex": 0,
          "level": "error",
          "message": {
            "text": "'WS-GROS' undefined"
          },
          "locations": [
            {
              "physicalLocation": {
                "artifactLocation": {
                  "uri": "PAYROLL.cbl"
                },
                "region": {
                  "startLine": 8
                }
              },
              "logicalLocations": [
                {
                  "name": "CALC-PAY",
                  "fullyQualifiedName": "PAYROLL.CALC-PAY",
                  "kind": "function"
                }
              ]
            }
          ]
        }
      ]
    }
  ]
}
```

- `ruleId`は、バージョンが変わっても変わらない固定のIDです。一覧は[cobj/diagnostic.def](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/cobj/diagnostic.def)にあります。
- COBOLソースがShift_JISの場合も、出力は常にUTF-8です。
- `executionSuccessful`は、`cobj`自体が正常に動作したかどうかを表します。コンパイルエラーがあっても`true`で、入力ファイルが存在しない場合や`javac`が失敗した場合などに`false`になります。`exitCode`が`0`で、かつ`executionSuccessful`が`true`であれば、コンパイルは成功しています。
- 不明なオプションや、読み込めない設定ファイルなど、コマンドラインの処理中に見つかった誤りは、`-fdiagnostics-format=sarif`を指定していても標準エラー出力にテキストで報告します。その誤りで`cobj`が終了した場合は、`-fdiagnostics-sarif-file`のファイルも作成しません。

## MavenやGradleからlibcobjを使う

ランタイムライブラリlibcobjは、`org.haganecobol:libcobj`として[Maven Central](https://central.sonatype.com/artifact/org.haganecobol/libcobj)に公開しています。
MavenやGradleのプロジェクトは、Hagane COBOLをインストールしなくても、これを依存関係に加えることで`cobj`が生成したJavaプログラムをビルド・実行できます。
バージョンは、プログラムを変換した`cobj`(`cobj --version`で確認できます)と揃えてください。
Maven Centralにあるのは3.0.0以降です。公開済みのバージョンは[バージョン一覧](https://central.sonatype.com/artifact/org.haganecobol/libcobj/versions)で確認できます。

```kotlin
dependencies {
    implementation("org.haganecobol:libcobj:<version>")
}
```

`make install`でインストールされる`libcobj.jar`と異なり、Maven Centralのものは依存ライブラリを同梱していません。依存ライブラリはMavenやGradleが自動的にダウンロードします。

## さらに詳しく

- [APIリファレンス (libcobj.jarのJavadoc)](../javadoc/libcobj/index.html){target="_self"}
- [埋め込みSQL (EXEC SQL)ガイド](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/esql-guide_JP.md)
- [環境変数](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/environment_variables_JP.md)
- [マルチスレッドのJavaアプリケーションから生成プログラムを呼び出す](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/multithreading_JP.md)
- [cobj-apiを使ったSpring Bootアプリケーションの作成](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/cobj-api_SpringBoot_JP.md)
- [CHANGELOG](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/CHANGELOG.md)
