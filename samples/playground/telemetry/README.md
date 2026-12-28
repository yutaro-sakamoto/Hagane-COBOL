# See what a COBOL batch does

This sample runs a small COBOL batch that uses PostgreSQL through embedded SQL (`EXEC SQL`), records it with [OpenTelemetry](https://opentelemetry.io/) and shows the result in [Jaeger](https://www.jaegertracing.io/), a trace viewer. The COBOL programs contain no code for this.

It needs a version of Hagane COBOL newer than 3.1.0.

```bash
cd samples/playground/telemetry
./run.sh
```

The first run downloads the OpenTelemetry Java agent and Jaeger (about 90 MB). Open the link printed last.

What to look at:

| In the trace | Meaning |
| -- | -- |
| `ORDERJOB` > `ORDLOAD` > `ORDCHECK` | Which program called which, and how long each took |
| `INSERT` and `SELECT` below `ORDLOAD` and `ORDCHECK`, attribute `db.statement` | Which program ran which SQL statement, and how long the database took. Values are replaced by `?` |
| `CLOSE ORDERS`, attribute `cobol.file.records_read` | How many records were read from the file |
| `ORDERJOB`, attribute `cobol.return_code` | The return code: 4, because four orders were rejected |

Then try these:

```bash
./run.sh --missing-file  # the input file is missing: the trace shows where and why the batch failed
./run.sh --bad-date      # an SQL statement fails: the batch rolls back and ends with return code 12
./run.sh --all-files     # also records every READ and WRITE
./run.sh --stop          # stops Jaeger and PostgreSQL
```

The report is in `build/report.txt`. To look at the tables, run `psql -h localhost -U batch postgres` and then, for example, `SELECT * FROM orders;`. The programs are in [../../aws-ecs-fargate/cobol](../../aws-ecs-fargate/cobol): change them and run the script again. [The ECS sample](../../aws-ecs-fargate/README.md) runs the same programs on AWS.

---

# COBOLバッチの動きを見る

埋め込みSQL(`EXEC SQL`)でPostgreSQLを使う小さなCOBOLバッチを実行し、その様子を[OpenTelemetry](https://opentelemetry.io/)で記録して、トレースビューアの[Jaeger](https://www.jaegertracing.io/)で表示するサンプルです。COBOLプログラムには、そのためのコードを一切書いていません。

3.1.0より新しいバージョンのHagane COBOLが必要です。

```bash
cd samples/playground/telemetry
./run.sh
```

初回はOpenTelemetry Java agentとJaegerをダウンロードします(約90MB)。最後に表示されるリンクを開いてください。

見どころは次のとおりです。

| トレースの項目 | 分かること |
| -- | -- |
| `ORDERJOB` > `ORDLOAD` > `ORDCHECK` | プログラムの呼び出し関係と、それぞれの所要時間 |
| `ORDLOAD`と`ORDCHECK`の下の`INSERT`と`SELECT`、属性`db.statement` | どのプログラムがどのSQL文を実行し、データベースの処理に何秒かかったか。値は`?`に置き換わる |
| `CLOSE ORDERS`の属性`cobol.file.records_read` | ファイルから読み込んだレコード数 |
| `ORDERJOB`の属性`cobol.return_code` | リターンコード。受注4件を却下したため4になる |

続けて、次のコマンドも試してください。

```bash
./run.sh --missing-file  # 入力ファイルが無い場合。どこでなぜ失敗したかがトレースに出る
./run.sh --bad-date      # SQL文が失敗する場合。バッチはロールバックし、リターンコード12で終わる
./run.sh --all-files     # READとWRITEも1件ずつ記録する
./run.sh --stop          # JaegerとPostgreSQLを止める
```

帳票は`build/report.txt`に出力されます。表の中身は、`psql -h localhost -U batch postgres`を起動して`SELECT * FROM orders;`などで確認できます。プログラムは[../../aws-ecs-fargate/cobol](../../aws-ecs-fargate/cobol)にあるので、書き換えて実行し直してみてください。同じプログラムをAWSで動かすのが[ECSのサンプル](../../aws-ecs-fargate/README_JP.md)です。
