---
layout: home

hero:
  name: Hagane COBOL
  text: COBOLからJavaへのコンパイラ
  image:
    src: /brand/icon.svg
    alt: Hagane COBOL
  tagline: COBOLプログラムをJavaプログラムに変換し、JVMの上で動かします。
  actions:
    - theme: brand
      text: ブラウザで試す
      link: /ja/guide/codespaces
    - theme: alt
      text: Linux
      link: /ja/guide/linux
    - theme: alt
      text: Windows
      link: /ja/guide/windows
    - theme: alt
      text: Docker
      link: /ja/guide/docker
    - theme: alt
      text: APIリファレンス (Javadoc)
      link: /ja/javadoc/libcobj/index.html
      target: _self

features:
  - icon: 🌐
    title: GitHub Codespaces
    details: GitHubのアカウントがあれば、何もインストールせずにブラウザ上で動かせます。
    link: /ja/guide/codespaces
    linkText: ブラウザで試す
  - icon: 🐧
    title: Linux
    details: UbuntuやAlmaLinuxでリリースのソースコードをビルドし、cobjとlibcobj.jarをインストールします。
    link: /ja/guide/linux
    linkText: Linuxへのインストール
  - icon: 🪟
    title: Windows
    details: Visual Studioでcobj.exeを、Gradleでlibcobj.jarをビルドします。
    link: /ja/guide/windows
    linkText: Windowsへのインストール
  - icon: 🐳
    title: Docker
    details: GitHub Container Registryのイメージを取得して、すぐに試せます。
    link: /ja/guide/docker
    linkText: Dockerで動かす
  - icon: 📖
    title: 使い方
    details: COBOLプログラムのコンパイルと実行、MavenやGradleからのlibcobjの利用を説明します。
    link: /ja/guide/usage
    linkText: ガイドを読む
  - icon: 📚
    title: APIリファレンス
    details: 生成されたJavaプログラムが使うランタイムライブラリlibcobj.jarのJavadocです。
    link: /ja/javadoc/libcobj/index.html
    target: _self
    linkText: Javadocを開く
---

## Hello World

```bash
# HELLO.cblをHELLO.javaに変換し、HELLO.classにコンパイルする
cobj HELLO.cbl

# 実行する
java HELLO
```

詳しくは[使い方](./guide/usage)をご覧ください。

---

<small>Hagane COBOLは[opensource COBOL 4J](https://github.com/opensourcecobol/opensourcecobol4j)のフォークとして開発されました。</small>
