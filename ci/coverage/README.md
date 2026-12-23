# Code coverage

The CI measures the line coverage of `cobj` (C, with gcov) and `libcobj` (Java,
with JaCoCo) and uploads it to
[GitHub Code Quality](https://docs.github.com/en/code-security/how-tos/maintain-quality-code/set-up-code-coverage),
so that the rule "Restrict code coverage" of the ruleset of `main` can block a
pull request whose coverage is too low. The thresholds are not in this
repository: they are set in the ruleset, and nothing is blocked until the rule
is added there.

1. The Shift_JIS jobs of `test-all` on `ubuntu:26.04` run with
   `TEST_ALL_COVERAGE=1`. The tests are not run a second time for the coverage.
   - `cobj` is built with `--coverage`.
   - `libcobj.jar` is replaced with one whose classes are instrumented
     beforehand (`./gradlew coverageJar`). The JaCoCo agent is not used, because
     the JVM prints "Picked up ..." when it gets options from an environment
     variable, and the tests compare the output.
   - The unit tests of libcobj (`unit:libcobj`) are counted as well.
2. `.github/workflows/coverage.yml` merges the results of the shards with
   `report.sh` and uploads one Cobertura report for each of `cobj` and
   `libcobj`. The HTML reports are in the artifact `coverage-report`.
3. It runs for pull requests and for pushes to the default branch, whose
   coverage the pull requests are compared with. The rule does not wait for the
   uploads, so `coverage` is one of the jobs that the required check `pr-checks`
   needs.

What is not counted: the C files that flex and bison generate (the lines of the
`.l` and `.y` files are counted instead), the `.def` tables, `lib/`, the UTF-8
build, the tests on Windows, and JVMs that are killed.

GitHub does not measure the coverage of pull requests from forks: the upload
needs a write permission that they do not have.

The tests run on the merge of the pull request with `main`. If `main` has
changes to a file that the branch does not have yet, the line numbers of that
file on the pull request can be shifted; update the branch then.

## Run it locally

It needs `gcovr`. The reports are written to `.test-all/coverage-report/`.
The CI also runs `esql:*`, `unit:libcobj` and `smoke:spring-boot`, so the
coverage of the tasks below alone is lower than that of the CI.

```bash
TEST_ALL_COVERAGE=1 ./test-all 'test:sjis:*' 'nist:sjis:*'
```

```bash
ci/coverage/report.sh
```

---

# コードカバレッジ

CIは`cobj`(C、gcov)と`libcobj`(Java、JaCoCo)の行カバレッジを計測し、
[GitHub Code Quality](https://docs.github.com/en/code-security/how-tos/maintain-quality-code/set-up-code-coverage)に
アップロードする。`main`のrulesetのルール「Restrict code coverage」は、これを使って
カバレッジの低いpull requestをマージ不可にできる。しきい値はこのリポジトリではなく
rulesetで設定し、ルールを追加するまでは何もマージ不可にならない。

1. `ubuntu:26.04`のShift_JIS版の`test-all`のジョブが、`TEST_ALL_COVERAGE=1`で動く。
   カバレッジのためにテストをもう一度流すことはしない。
   - `cobj`は`--coverage`を付けてビルドする。
   - `libcobj.jar`は、クラスに計測コードをあらかじめ埋め込んだもの(`./gradlew coverageJar`)に
     差し替える。JaCoCoのエージェントを使わないのは、環境変数でオプションを渡すとJVMが
     "Picked up ..."と表示し、出力を比較するテストが失敗するため。
   - libcobjの単体テスト(`unit:libcobj`)の分も数える。
2. `.github/workflows/coverage.yml`が、`report.sh`で各シャードの結果をまとめ、`cobj`と
   `libcobj`のCoberturaレポートを1つずつアップロードする。HTMLのレポートは
   アーティファクト`coverage-report`にある。
3. pull requestと、比較の基準になるデフォルトブランチへのpushで動く。ルールは
   アップロードの完了を待たないので、必須のチェック`pr-checks`の`needs`に`coverage`を入れている。

数えないもの: flexとbisonが生成するCのファイル(代わりに`.l`と`.y`の行を数える)、
`.def`の表、`lib/`、UTF-8版のビルド、Windowsのテスト、強制終了されたJVM。

forkからのpull requestのカバレッジは計測されない。アップロードに必要な書き込み権限が無いため。

テストはpull requestを`main`にマージした状態で動く。ブランチにまだ無い変更が`main`の
同じファイルにあると、pull request上でそのファイルの行番号がずれることがある。
そのときはブランチを更新する。

## 手元で実行する

`gcovr`が必要。レポートは`.test-all/coverage-report/`に出る。
CIは`esql:*`、`unit:libcobj`、`smoke:spring-boot`も流すので、次のタスクだけでは
CIより低い値になる。

```bash
TEST_ALL_COVERAGE=1 ./test-all 'test:sjis:*' 'nist:sjis:*'
```

```bash
ci/coverage/report.sh
```
