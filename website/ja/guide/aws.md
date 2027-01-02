# AWSで動かす

`cobj`はCOBOLプログラムを通常のJARファイルに変換するので、Javaが動く環境ならどこでも実行できます。
サンプル[`samples/aws-ecs-fargate`](https://github.com/yutaro-sakamoto/Hagane-COBOL/tree/main/samples/aws-ecs-fargate)は、COBOLの夜間バッチをAmazon ECSとAWS Fargateで動かす、AWSでの一通りの構成例です。

- **COBOLプログラムはCOBOLのまま。** ファイルの読み書きも埋め込みSQL(`EXEC SQL`)もそのまま使えます。JCLのDD文の代わりに、`DD_ORDERS`のような環境変数を使います。
- **テストが先にある。** 現行システムの出力などの期待値と出力が一致したときだけ、変更を受け入れます。
- **インフラはJavaのコード。** AWS CDKで記述します。ジョブの実行はStep FunctionsとEventBridge Scheduler、ファイルの保管はS3、表の管理はAurora PostgreSQLが担います。
- **本番のコードと同じように検査。** 単体テスト、静的解析、cdk-nagのセキュリティルールを、変更のたびに実行します。
- **CI/CD付き。** GitHub Actionsがテスト、デプロイ、実行まで行います。各手順は単なるコマンドなので、他のサービスにも簡単に移せます。
- **バッチの中が見える。** プログラム、SQL文、ファイル、リターンコードをOpenTelemetryで記録し、AWS X-Rayで表示します。`DISPLAY`の出力はCloudWatchのメトリクスになります。

## 1. ブラウザでトレースを見る

AWSアカウントは不要です。[codespaceを開いて](./codespaces)、次のコマンドを実行します。

```bash
cd samples/playground/telemetry
./run.sh
```

トレースには、3.1.0より新しいバージョンのHagane COBOLが必要です。

## 2. コンテナでバッチを動かす

手元のDockerで実行します。

```bash
git clone https://github.com/yutaro-sakamoto/Hagane-COBOL.git
cd Hagane-COBOL/samples/aws-ecs-fargate
scripts/test.sh
```

## 3. デプロイする

[サンプルのREADME](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/samples/aws-ecs-fargate/README_JP.md)の手順に従ってください。
パイプラインの設定方法と、自分のプログラムへの置き換え方も説明しています。

トレースの全ての設定は[トレース(OpenTelemetry)](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/environment_variables_JP.md#トレースopentelemetry)をご覧ください。
