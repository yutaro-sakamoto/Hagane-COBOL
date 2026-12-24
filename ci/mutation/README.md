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

The scheduled run writes the undetected mutants to issues with the label
[`mutation-testing`](https://github.com/yutaro-sakamoto/Hagane-COBOL/issues?q=label%3Amutation-testing):

```
[Epic] Mutation testing of libcobj
└─ [Epic] Mutation testing of the package data of libcobj
   └─ Mutation testing: strengthen the unit tests of CobolDecimal
```

- An issue is updated, not created again, while it has undetected mutants. It
  is closed when none is left, and reopened if one appears again. The epics
  are closed and reopened with their sub-issues.
- At most 10 issues of classes are created in one run, the classes with the
  most undetected mutants first. The epics show the numbers of all classes
  from the first run on.
- Close the issue of a class as "not planned" (or "duplicate") if its
  remaining mutants cannot or need not be detected. The workflow then leaves it
  alone. Below the epic of a package closed like this, no new issues are
  created; with the top epic closed like this, issues are only closed.
- The workflow overwrites the text of the issues, so write notes in comments.
  It does not change the title and the labels of an issue again, and leaves an
  issue that you moved to another parent there (without any parent, it is put
  back). It finds its issues by the label and the comment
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
    python3 ci/mutation/mutation.py sync --dry-run --expect 4 reports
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

定期実行では、検出されなかったミュータントを、ラベル
[`mutation-testing`](https://github.com/yutaro-sakamoto/Hagane-COBOL/issues?q=label%3Amutation-testing)
の付いたIssueに書き込みます。

```
[Epic] Mutation testing of libcobj
└─ [Epic] Mutation testing of the package data of libcobj
   └─ Mutation testing: strengthen the unit tests of CobolDecimal
```

- 検出されないミュータントがある間は、Issueを作り直さずに更新します。無くなると
  閉じ、再び現れると開き直します。EpicもSub-issueに合わせて開閉します。
- 1回の実行で作るクラスのIssueは最大10件で、検出されないミュータントが多いクラスから
  作ります。全クラスの件数は、最初の実行からEpicに載ります。
- 残りのミュータントが検出できない、または検出する必要がない場合は、クラスのIssueを
  「not planned」(または「duplicate」)で閉じてください。以後ワークフローはそのIssueに
  触れません。パッケージのEpicをこのように閉じると、その下に新しいIssueは作られません。
  最上位のEpicをこのように閉じると、Issueを閉じる処理だけが行われます。
- Issueの本文はワークフローが上書きするので、メモはコメントに書いてください。タイトルと
  ラベルは作成後に変更しません。別の親に移したIssueもそのままにします(親を外した場合は
  元に戻します)。ワークフローはラベルと本文中の
  コメント`<!-- mutation-testing ... -->`でIssueを見つけるので、この2つは残してください。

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
    python3 ci/mutation/mutation.py sync --dry-run --expect 4 reports
  ```

- `test_mutation.py`: そのテストです(`python3 -m unittest discover ci/mutation`)。
  CIでは`test-runners.yml`が実行します。
