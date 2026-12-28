---
paths:
  - "tests/cobol85/**"
---

# COBOL85 テストを扱うときの注意

- **`tests/cobol85/summary.txt`は実際の実行結果と一致させておく**: 標準モジュール(NC SM IC SQ RL IX ST SG OB IF)を`make test`で回した`summary.log`と同じ内容(現在は372プログラム、9084テスト)。`make test`の後で`diff summary.txt summary.log`(`make diff`の最終行と同じ)をすれば結果の変化を確認できる。
- **skipを変えたら関連ファイルをまとめて更新する**: `report.sh`の`is_skipped`を変更してプログラム数・テスト数が変わったら、`summary.txt`(`make save`で`summary.log`からコピーできる)、README.md/README_JP.mdのNIST結果の表、`tests/cobol85/README.md`の「Skipped Programs」節を揃えて更新する。
- **CIの判定方法**: CIは`summary.txt`との比較ではなく、各モジュールの`report.txt`の`Successfully executed: (100.00%)`のチェックとsummary.logの最終行のawk検査だけを使っている。
- **CIと同じ条件で回すには**: `./test-all 'nist:sjis:NC'`のように`nist:{sjis,utf8}:<モジュール>`タスクを指定する（sandbox無効）。CM/DB/RWはShift_JIS版のみで、結果の検査をしない。
