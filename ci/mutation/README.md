# Mutation tests of libcobj

`.github/workflows/mutation-test.yml` runs [PIT](https://pitest.org/) on
libcobj once a day, or by hand ("Run workflow" in the Actions tab). PIT makes
small changes to the bytecode (mutants) and runs the unit tests that cover
them. A mutant that no test detects shows a behavior that the tests do not
check, or a line that they do not run.

To run it for some classes on your machine (it needs Docker, like the unit
tests):

```
cd libcobj
./gradlew mutationTest -PmutationClasses='org.haganecobol.libcobj.data.CobolDecimal*'
```

The report is `libcobj/app/build/reports/mutation/index.html`.

## Issues

A scheduled run that finds undetected mutants creates one issue with all of
them. The issues have the label
[`mutation-testing`](https://github.com/yutaro-sakamoto/Hagane-COBOL/issues?q=label%3Amutation-testing)
and are sub-issues of an epic for the month:

```
[Epic] Mutation tests of libcobj in 2027-01
├─ Mutation tests of libcobj: 809 undetected mutants (2027-01-05)  (closed)
└─ Mutation tests of libcobj: 801 undetected mutants (2027-01-06)
```

- Only the issue of the newest run is open: a run closes the one before it as
  "not planned". If a run finds nothing, it closes the issues as "completed"
  and creates none.
- The first run of a month that finds something also creates the epic. GitHub
  allows 100 sub-issues for an issue, too few for a year.
- The classes whose lists do not fit in the issue are only listed with their
  numbers. The artifacts of the run have the full reports.
- The workflow finds its issues by the label and the comment
  `<!-- mutation-testing ... -->` in the text: keep both.

No issue is written when a job fails: a failure of the network, of Docker or
of a unit test that fails without any change says nothing about the mutants.
A run by hand does not write issues either: see its summary and artifacts. An
old scheduled run that is run again does not write them if a newer one
succeeded.

The schedule runs only in `yutaro-sakamoto/Hagane-COBOL`, not in its forks.

## Files

- `mutation.py`: divides the classes among the jobs, and writes the summary
  and the issues. To see what it would do to the issues, download the
  artifacts of a run (`gh run download <run-id> -D reports`) and run:

  ```
  GITHUB_REPOSITORY=yutaro-sakamoto/Hagane-COBOL GITHUB_SHA=$(git rev-parse HEAD) \
    GITHUB_RUN_ID=<run-id> python3 ci/mutation/mutation.py sync --dry-run --expect 4 reports
  ```

- `test_mutation.py`: its tests, `python3 -m unittest discover ci/mutation`.
  The CI runs them in `test-runners.yml`.

---

# libcobjのmutationテスト

`.github/workflows/mutation-test.yml`は、libcobjに対する
[PIT](https://pitest.org/)を1日1回、または手動(Actionsタブの「Run workflow」)で
実行します。PITはバイトコードを少しずつ書き換え(ミュータント)、その箇所を通る
単体テストを実行します。どのテストでも検出されないミュータントは、テストが確認して
いない挙動か、テストが実行していない行を表します。

一部のクラスだけを手元で実行するには、次のようにします(単体テストと同じくDockerが
必要です)。

```
cd libcobj
./gradlew mutationTest -PmutationClasses='org.haganecobol.libcobj.data.CobolDecimal*'
```

レポートは`libcobj/app/build/reports/mutation/index.html`です。

## Issue

定期実行で検出されないミュータントが見つかると、その全てを載せたIssueを1つ作ります。
Issueにはラベル
[`mutation-testing`](https://github.com/yutaro-sakamoto/Hagane-COBOL/issues?q=label%3Amutation-testing)
が付き、月ごとのEpicのSub-issueになります。

```
[Epic] Mutation tests of libcobj in 2027-01
├─ Mutation tests of libcobj: 809 undetected mutants (2027-01-05)  (closed)
└─ Mutation tests of libcobj: 801 undetected mutants (2027-01-06)
```

- 開いているのは最新の実行のIssueだけです。前回のIssueは、次の実行が「not planned」で
  閉じます。何も見つからなければ「completed」で閉じ、新しいIssueは作りません。
- その月に初めて何かが見つかった実行は、Epicも作ります。GitHubのSub-issueは1つの
  Issueにつき100件までで、1年分には足りないためです。
- 一覧がIssueに収まらないクラスは、件数だけを載せます。全体のレポートは実行の
  アーティファクトにあります。
- ワークフローはラベルと本文中のコメント`<!-- mutation-testing ... -->`でIssueを
  見つけるので、この2つは残してください。

ジョブが失敗したときはIssueに書き込みません。ネットワークやDockerの失敗、書き換えなしで
失敗する単体テストからは、ミュータントについて何も分からないためです。手動実行でも
書き込まないので、結果は実行のサマリとアーティファクトで確認してください。古い定期実行を
再実行した場合も、より新しい定期実行が成功していれば書き込みません。

定期実行は`yutaro-sakamoto/Hagane-COBOL`だけで動き、フォークでは動きません。

## ファイル

- `mutation.py`: クラスを各ジョブに分け、サマリとIssueを書きます。Issueに何をするかを
  確認するには、実行のアーティファクトをダウンロードして
  (`gh run download <run-id> -D reports`)、次を実行します。

  ```
  GITHUB_REPOSITORY=yutaro-sakamoto/Hagane-COBOL GITHUB_SHA=$(git rev-parse HEAD) \
    GITHUB_RUN_ID=<run-id> python3 ci/mutation/mutation.py sync --dry-run --expect 4 reports
  ```

- `test_mutation.py`: そのテストです(`python3 -m unittest discover ci/mutation`)。
  CIでは`test-runners.yml`が実行します。
