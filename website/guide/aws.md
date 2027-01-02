# Run on AWS

`cobj` turns COBOL programs into an ordinary JAR file, so they run wherever Java runs.
The sample [`samples/aws-ecs-fargate`](https://github.com/yutaro-sakamoto/Hagane-COBOL/tree/main/samples/aws-ecs-fargate) shows a complete example on AWS: a nightly COBOL batch on Amazon ECS and AWS Fargate.

- **The COBOL programs stay COBOL.** They keep their files and their embedded SQL. `DD_ORDERS` and similar environment variables take the place of the DD statements of JCL.
- **Tests come first.** Each change is accepted only if the output is the same as the expected one, such as the output of your current system.
- **The infrastructure is Java code**, written with the AWS CDK: Step Functions and EventBridge Scheduler run the job, S3 holds its files, and Aurora PostgreSQL its tables.
- **It is checked like production code.** Unit tests, static analysis and the security rules of cdk-nag run for every change.
- **CI/CD is included.** GitHub Actions tests, deploys and runs the batch. The steps are plain commands, so they move easily to another service.
- **You can see inside the batch.** OpenTelemetry records each program, SQL statement, file and return code, and AWS X-Ray shows them. `DISPLAY` lines become CloudWatch metrics.

## 1. See the traces in your browser

You do not need an AWS account for this. [Open a codespace](./codespaces) and run:

```bash
cd samples/playground/telemetry
./run.sh
```

The traces need a version of Hagane COBOL newer than 3.1.0.

## 2. Run the batch in a container

With Docker on your computer:

```bash
git clone https://github.com/yutaro-sakamoto/Hagane-COBOL.git
cd Hagane-COBOL/samples/aws-ecs-fargate
scripts/test.sh
```

## 3. Deploy it

Follow the [README of the sample](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/samples/aws-ecs-fargate/README.md).
It also explains how to set up the pipeline and how to replace the programs with yours.

For all settings of the traces, see [Tracing (OpenTelemetry)](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/environment_variables.md#tracing-opentelemetry).
