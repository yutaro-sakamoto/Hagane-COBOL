---
paths:
  - "libcobj/**"
---

# libcobj (Java) を編集するときの注意

- **CIのPMDはコメントのみのcatchブロックを弾く**: static-analysisジョブのPMD `EmptyCatchBlock`は`allowCommentedBlocks`が無効なため、`catch (E e) { /* コメント */ }`はビルド失敗になる。意図的に例外を握りつぶすcatchには既存スタイルに合わせて`System.err.println("Failed to ...")`を入れる（例: `CobolIndexedFile.commitJdbcTransaction`）か、出力も不要なら例外の変数名を`ignored`にして理由をコメントに書く（例: `FileIO.close`）。
- **ローカルでの静的解析**: `cd libcobj && ./gradlew pmdMain spotbugsMain spotlessCheck`（sandbox無効化が必要）。
- **単体テストはJUnit 5と6の両方で動くように書く**: 通常はJUnit 6(Java 17向けにコンパイル)を使うが、`-PtestJavaHome`(test-allでは`TEST_ALL_TEST_JAVA_HOME`)を付けるとJUnit 5とJava 11向けのコンパイルになり、CIの`unit:libcobj`はこちらで動く。片方のJUnitにしかないAPIや、Java 12以降の構文・APIは使わない。バージョンは`libcobj/app/build.gradle.kts`で指定している。
- **Javadocを編集したら英訳も更新する**: ソースのJavadocは日本語で書き、英語版は`libcobj/javadoc-i18n/en/*.yaml`の訳(日本語の原文がキー)から`./gradlew javadocEn`で生成する。Javadocの文言を追加・変更したら`cd libcobj && ./gradlew syncJavadocTranslations`でYAMLを更新し、空の`en`を埋める。未翻訳とsyncの結果と食い違うYAML(不足・古い・不要なファイル)は`./gradlew checkJavadocTranslations`で一覧できる(CIは`-PfailOnMissingTranslation`付きで実行するため、どちらかが1つでもあると失敗する。ローカルで再現するには同じオプションを付ける)。訳文はソースファイルに対応するYAMLからのみ探し、コメントを別ファイルへ移した場合はsyncが訳文をコピーする。翻訳ツール自体を変更したら`./gradlew testJavadocI18n`で単体テストを回す。詳細は`libcobj/javadoc-i18n/README.md`。
- **フォーマット**: トップディレクトリの`./format`が`./gradlew spotlessApply`を呼ぶ。Stopフックで自動実行される。
