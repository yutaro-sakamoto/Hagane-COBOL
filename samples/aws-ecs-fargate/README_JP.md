# COBOLバッチをAmazon ECSとAWS Fargateで動かす

[English](README.md)

4本のCOBOLプログラムからなる夜間バッチを、Hagane COBOLでAWSに移したサンプルです。プログラムはごく普通のCOBOLで、AWSやコンテナ、OpenTelemetryを意識したコードは含まれていません。

```text
GitHub Actions --(テスト、cdk deploy)--> AWS

EventBridge Scheduler --> Step Functions --> FargateのECSタスク
                                              |- job:       COBOLプログラム <--> S3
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
| VSAM KSDS | `INDEXED`ファイル |
| `COND`、アベンド | `JOB_OK_RCS`。リターンコード0と4を正常終了とみなす。実行時エラーは1で終わり、ジョブは失敗になる |
| ジョブネット、スケジューラ | Step Functions、EventBridge Scheduler |
| SYSOUT | CloudWatch Logs。`ORDERS-VALID 9`のような行はメトリクスにもなる |
| アベンドの調査 | X-Rayのトレース。プログラム、ファイル、ファイル状態が分かる |

## 手元で試す

必要なのはDockerだけです。イメージをビルドしてバッチを実行し、出力を`tests/expected/`と比較します。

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

- `schedule`: `on`にすると、毎晩1:00(日本時間)に、バケットの`input/orders.txt`を入力としてバッチを実行する。先にファイルを置いておくこと
- `alarmEmail`: 実行が失敗したときの通知先メールアドレス

バッチの実行中以外は何も動かないため、かかる費用はタスクの実行時間分と、ストレージ、ログ、メトリクス、ダッシュボード、アラームのわずかな料金です。`scripts/cdk.sh destroy OrderBatch`で全て削除できます。**バケット内のファイルも削除されます。**

## チェック

| コマンド | 確認する内容 |
| -- | -- |
| `scripts/test.sh` | バッチの出力と、プログラムが失敗したときにジョブも失敗すること |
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
3. 入力データを`data/`に、現行システムの出力を`tests/expected/`に置きます。
4. 複数ステップのジョブにするには、[BatchJob.java](infra/src/main/java/com/example/orderbatch/BatchJob.java)のステートマシンにステップを足します。

これはサンプルです。本番で使う前に、少なくともネットワーク(タスクはパブリックIPアドレスを持つ。外からの接続は受け付けない)、バケットの削除ポリシー、ログの保存期間を見直してください。
