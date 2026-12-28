# COBOLバッチをAmazon ECSとAWS Fargateで動かす

[English](README.md)

埋め込みSQLを使う6本のCOBOLプログラムからなる夜間バッチを、Hagane COBOLでAWSに移したサンプルです。受注ファイルを読み、マスタ表と照合し、表に登録して、店舗別の売上を印刷します。プログラムは`EXEC SQL`を使うごく普通のCOBOLで、AWSやコンテナ、OpenTelemetryを意識したコードは含まれていません。

```text
GitHub Actions --(テスト、cdk deploy)--> AWS

EventBridge Scheduler --> Step Functions --> FargateのECSタスク
                                              |- job:       COBOLプログラム <--> S3(ファイル)
                                              |                              <--> Aurora PostgreSQL(EXEC SQL)
                                              `- collector: OpenTelemetry   --> X-Ray
                          CloudWatch: ログ、メトリクス、ダッシュボード、アラーム
```

## 何が何に置き換わるか

| メインフレーム | このサンプル |
| -- | -- |
| ロードモジュール | `cobj`が作る1つのJARファイル([Dockerfile](Dockerfile)) |
| `EXEC PGM=ORDERJOB` | [scripts/job-entrypoint.sh](scripts/job-entrypoint.sh)の`java ... ORDERJOB` |
| `//ORDERS DD DSN=...` | 環境変数`DD_ORDERS` |
| データセット | S3のオブジェクト。タスクにコピーし、結果を書き戻す |
| Db2、`EXEC SQL` | Aurora PostgreSQL。ホスト変数、カーソル、`SQLCODE`、`COMMIT`、`ROLLBACK`などの埋め込みSQLは`cobj`がコンパイルする |
| Db2の認可 | AWS Secrets Managerのユーザーとパスワード。`OCDB_DB_USER`と`OCDB_DB_PASS`で渡す |
| VSAM KSDS | このサンプルでは使わないが、`INDEXED`ファイルになる |
| `PARM`、日付カード | 環境変数`ORDER_DATE` |
| `COND`、アベンド | `JOB_OK_RCS`。リターンコード0と4を正常終了とみなす。SQLエラーは12、実行時エラーは1で終わり、どちらもジョブは失敗になる |
| ジョブネット、スケジューラ | Step Functions、EventBridge Scheduler |
| SYSOUT | CloudWatch Logs。`ORDERS-VALID 9`のような行はメトリクスにもなる |
| アベンドの調査 | X-Rayのトレース。プログラム、SQL文、ファイル、ファイル状態が分かる |

バッチ全体が1つのトランザクションです。プログラムやSQL文が失敗したときは、データベースに何も残りません。同じ日付で再実行すると、その日の受注を置き換えます。そのため、帳票をS3にコピーする処理だけが失敗した場合も含めて、復旧は「もう一度実行する」だけです。

Db2にしかないSQLは、PostgreSQL向けに書き換える必要があります。対応範囲は[ESQLガイド](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/esql-guide_JP.md)にあります。どの移行でも問題になる違いが1つあります。PostgreSQLはエラーが起きると、`ROLLBACK`するまで次のSQL文を受け付けません。キーの重複を`SQLCODE -803`の代わりに`ON CONFLICT`で扱う例が[ORDLOAD.cbl](cobol/ORDLOAD.cbl)にあります。

## 手元で試す

必要なのはDockerだけです。イメージをビルドし、PostgreSQLのコンテナを使ってバッチを2回実行して、出力を`tests/expected/`と比較します。

```bash
scripts/test.sh
```

実際の移行では、現行システムの出力を`tests/expected/`に置きます。同じ比較が、pull requestのたびに、さらにデプロイ後のAWS上でも毎回行われます。

AWSアカウントなしでトレースを見るには、[samples/playground/telemetry](https://github.com/yutaro-sakamoto/Hagane-COBOL/tree/main/samples/playground/telemetry)を使ってください。

## AWSにデプロイする

AWSアカウント、AWS CLI、Docker、Java 17以降、Maven、Node.jsが必要です。

```bash
scripts/cdk.sh bootstrap   # アカウントとリージョンごとに1回
scripts/cdk.sh deploy OrderBatch
scripts/run-job.sh         # バッチを1回実行し、出力を確認する
```

結果は次の場所で確認できます。

- **CloudWatch > ダッシュボード**: 受注件数、売上、実行結果、ログ。名前は出力`DashboardName`
- **CloudWatch > トレース**: `annotation[cobol.program.id] = "ORDERJOB"`で検索。トレースには3.1.0より新しいHagane COBOLが必要で、それより古い場合はトレースなしでバッチが動く

設定は[infra/cdk.json](infra/cdk.json)にあります。

- `schedule`: `on`にすると、毎晩1:00(日本時間)に、バケットの`input/orders.txt`を、終わったばかりの日の受注としてバッチを実行する。先にファイルを置いておくこと
- `alarmEmail`: 実行が失敗したときの通知先メールアドレス

バッチの実行中以外は何も動きません。データベースは5分間使われないと停止し、次のバッチは起動を待ってから処理を始めます。かかる費用は、タスクとデータベースの実行時間分と、ストレージ、シークレット、ログ、メトリクス、ダッシュボード、アラームのわずかな料金です。`scripts/cdk.sh destroy OrderBatch`で全て削除できます。**データベースとバケット内のファイルも削除されます。**

SQL文は1つごとにスパンになります。SQL文が非常に多いバッチでは、[BatchJob.java](infra/src/main/java/com/example/orderbatch/BatchJob.java)で`OTEL_INSTRUMENTATION_JDBC_ENABLED`を`false`にすると、プログラムとファイルのスパンだけを残せます。

## チェック

| コマンド | 確認する内容 |
| -- | -- |
| `scripts/test.sh` | バッチの出力、再実行できること、SQLエラーや異常終了のときにジョブが失敗すること、失敗した実行がデータベースに何も残さないこと |
| `scripts/check-infra.sh` | インフラのコード。コンパイラの警告、単体テスト、整形(Spotless)、静的解析(SpotBugs)、セキュリティのルール([cdk-nag](https://github.com/cdklabs/cdk-nag)のAWS Solutions)、CloudFormationテンプレート(cfn-lint) |
| `scripts/lint.sh` | スクリプト(ShellCheck)、Dockerfile(hadolint)、ワークフロー(actionlint) |

パイプラインはこの全てを実行します。cdk-nagのルールに違反すると、`cdk synth`と`cdk deploy`も止まります。当てはまらないルールは、対象のコンストラクトだけに、理由を添えてコードの中で承認しています。ライブラリ、イメージ、アクションの更新はDependabotが提案します。

CDKのコードは[AWSのベストプラクティス](https://docs.aws.amazon.com/cdk/v2/guide/best-practices.html)に従っています。部品はコンストラクトにまとめてスタックはデプロイの単位としてだけ使い、設定はプロパティで渡し、リソース名は自動生成に任せ、権限は最小限にし、削除ポリシーとログの保存期間を明示しています。

## GitHub ActionsによるCI/CD

1. このディレクトリの中身を、自分の新しいリポジトリのトップにコピーします。
2. パイプラインが使うロールを作ります。AWSのアクセスキーは不要で、自分のリポジトリの環境`production`からしか使えません。

   ```bash
   repo=OWNER/REPO
   scripts/cdk.sh deploy GitHubOidc -c githubRepo=$repo \
     -c githubOwnerId=$(gh api repos/$repo --jq .owner.id) \
     -c githubRepoId=$(gh api repos/$repo --jq .id)
   ```

   GitHub用のOIDCプロバイダーは、1つのアカウントに1つしか作れません。既にある場合は、[GitHubOidcStack.java](infra/src/main/java/com/example/orderbatch/GitHubOidcStack.java)で新しく作らずに、既存のものを使うように変更してください。
3. リポジトリの設定で環境`production`を作り、**使えるブランチを`main`だけに制限します**。デプロイのたびに人の承認が必要なら、レビュアーも設定します。
4. リポジトリの変数`AWS_REGION`と`AWS_DEPLOY_ROLE_ARN`(手順2の出力`DeployRoleArn`)を設定します。

以後は[deploy.yml](.github/workflows/deploy.yml)が、pull requestごとにテストを実行し、`main`へのpushごとにテスト、デプロイ、AWS上での1回の実行までを行います。

### 他のCI/CDサービスを使う場合

パイプラインは意図的に薄く作ってあり、GitHubに固有なのはAWSへのサインインだけです。GitLab CI/CD、Jenkins、AWS CodePipelineなどでも、同じコマンドを実行します。

| 段階 | コマンド |
| -- | -- |
| テスト | `scripts/lint.sh`、`scripts/test.sh`、`scripts/check-infra.sh` |
| AWSへのサインイン | サービスごとに異なる。`cdk-*`ロールを引き受けられ、`scripts/run-job.sh`を実行できるロールを使う(必要な権限は[GitHubOidcStack.java](infra/src/main/java/com/example/orderbatch/GitHubOidcStack.java)を参照) |
| デプロイ | `scripts/cdk.sh deploy OrderBatch --require-approval never` |
| 確認 | `scripts/run-job.sh` |

## 自分のプログラムに置き換える

1. `cobol/`のプログラムを置き換えます。イメージは、ソースコードがShift_JISなら`hagane-cobol:latest`、UTF-8なら`hagane-cobol:latest-utf8`を使います([Dockerfile](Dockerfile)の`HAGANE_COBOL_IMAGE`)。本番ではバージョンを固定してください。
2. `scripts/job-entrypoint.sh`で、ファイルごとに`DD_...`変数を設定し、主プログラムの名前を指定します。
3. 表は[ORDINIT.cbl](cobol/ORDINIT.cbl)ではなくマイグレーションツールで作り、バッチには必要な権限だけを持つデータベースユーザーを用意します。このサンプルは管理者ユーザーで接続しています。
4. 入力データを`data/`に、現行システムの出力を`tests/expected/`に置きます。
5. 複数ステップのジョブにするには、[BatchJob.java](infra/src/main/java/com/example/orderbatch/BatchJob.java)のステートマシンにステップを足します。

これはサンプルです。本番で使う前に、少なくともネットワーク(タスクはパブリックIPアドレスを持つ。外からの接続は受け付けない)、データベースとバケットの削除ポリシー、ログの保存期間を見直してください。
