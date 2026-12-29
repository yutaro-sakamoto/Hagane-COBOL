# Windowsへのインストール

Windowsでは、Visual Studioで`cobj.exe`を、JDKで`libcobj.jar`をビルドします。
`libcobj.jar`のビルドにはJDK 17以降が必要で、`libcobj.jar`と変換したプログラムはJava 11以降で動作します。
OpenJDK 21でビルドし、変換したプログラムをJava 11で実行してテストしています。

## 1. ツールの準備

1. [Visual Studio](https://visualstudio.microsoft.com/)を、**C++によるデスクトップ開発**のワークロードを含めてインストールします。
2. [JDK](https://adoptium.net/) 17以降をインストールします。
3. [最新のリリース](https://github.com/yutaro-sakamoto/Hagane-COBOL/releases)のソースコードをダウンロードして展開します。

## 2. cobj.exeのビルド

1. `win/hagane-cobol.sln`をVisual Studioで開きます。
2. 構成で**Release**を選びます。
3. **ビルド** → **ソリューションのビルド**をクリックします。

`win/x64/Release`に`cobj.exe`ができます。

## 3. libcobj.jarのビルド

ソースコードのディレクトリでPowerShellを開き、次を実行します。

```powershell
cd libcobj
.\gradlew shadowJar
```

`libcobj\app\build\libs\`に`libcobj.jar`ができます。

## 4. ファイルの配置

`win`ディレクトリで`make-install.ps1`を実行します。

```powershell
cd win
.\make-install.ps1
```

各ファイルは次の場所に配置されます。

| ファイル | 配置先 |
| -- | -- |
| cobj.exe | `C:\hagane-cobol\bin` |
| libcobj.jar | `C:\hagane-cobol\lib` |
| configファイル | `C:\hagane-cobol\config` |
| copyファイル | `C:\hagane-cobol\copy` |

::: tip
Debug構成でビルドした場合は、`win/make-install.ps1`の`\x64\Release\cobj.exe`を`\x64\Debug\cobj.exe`に書き換えてください。
:::

## 5. 環境変数の設定

1. `C:\hagane-cobol\bin`を環境変数`PATH`に追加します。
2. 環境変数`CLASSPATH`を`.;C:\hagane-cobol\lib\libcobj.jar`にします。カレントディレクトリのプログラムを実行するため、先頭の`.`が必要です。

2.0.0から移行する場合は、COBOLプログラムの変換とコンパイルをやり直してください。

::: warning 1.0.0からの移行
Hagane COBOL 1.0.0のインストール先は`C:\opensourcecobol4j`でした。`PATH`と`CLASSPATH`のこのディレクトリを
`C:\hagane-cobol`に置き換え、COBOLプログラムの変換とコンパイルをやり直してください。
`make-install.ps1`は`C:\opensourcecobol4j`を削除しないため、不要であれば手動で削除してください。
:::

新しいターミナルを開いて、インストールを確認します。

```powershell
cobj --version
```

最初のプログラムのコンパイルと実行は、[使い方](./usage)をご覧ください。
