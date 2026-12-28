# A COBOL batch on Amazon ECS and AWS Fargate

[日本語](README_JP.md)

A nightly batch of six COBOL programs with embedded SQL, moved to AWS with Hagane COBOL. It reads an order file, checks the orders against a master table, inserts them into a table and prints the sales of each store. The programs are ordinary COBOL with `EXEC SQL`: nothing in them knows about AWS, containers or OpenTelemetry.

```text
GitHub Actions --(test, cdk deploy)--> AWS

EventBridge Scheduler --> Step Functions --> ECS task on Fargate
                                              |- job:       COBOL programs <--> S3 (files)
                                              |                            <--> Aurora PostgreSQL (EXEC SQL)
                                              `- collector: OpenTelemetry   --> X-Ray
                          CloudWatch: logs, metrics, dashboard, alarm
```

## What replaces what

| On the mainframe | Here |
| -- | -- |
| Load module | One JAR file, made by `cobj` ([Dockerfile](Dockerfile)) |
| `EXEC PGM=ORDERJOB` | `java ... ORDERJOB` in [scripts/job-entrypoint.sh](scripts/job-entrypoint.sh) |
| `//ORDERS DD DSN=...` | The environment variable `DD_ORDERS` |
| Data sets | Objects in S3, copied to the task and back |
| Db2, `EXEC SQL` | Aurora PostgreSQL. `cobj` compiles the embedded SQL: host variables, cursors, `SQLCODE`, `COMMIT` and `ROLLBACK` |
| Db2 authorization | The user and the password in AWS Secrets Manager, passed as `OCDB_DB_USER` and `OCDB_DB_PASS` |
| VSAM KSDS | Not used here: an `INDEXED` file |
| `PARM`, the date card | The environment variable `ORDER_DATE` |
| `COND`, abends | `JOB_OK_RCS`: return codes 0 and 4 count as success. An SQL error ends with 12, a runtime error with 1, and both fail the job |
| Job net, scheduler | Step Functions, EventBridge Scheduler |
| SYSOUT | CloudWatch Logs. Lines such as `ORDERS-VALID 9` also become metrics |
| Abend investigation | The trace in X-Ray: the program, the SQL statement, the file and the file status |

The whole batch is one transaction. If a program or an SQL statement fails, nothing changes in the database. If the batch runs again for the same date, it replaces the orders of that date. So the recovery is to run it again, also when only the copy of the report to S3 failed.

SQL that only Db2 has must be changed for PostgreSQL. The [ESQL guide](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/esql-guide.md) lists what is supported. One difference matters in every migration: after an error, PostgreSQL accepts no more statements until `ROLLBACK`. [ORDLOAD.cbl](cobol/ORDLOAD.cbl) shows how to handle duplicate keys with `ON CONFLICT` instead of `SQLCODE -803`.

## Try it on your computer

You need Docker only. This builds the image, runs the batch twice with a PostgreSQL container and compares its output with `tests/expected/`:

```bash
scripts/test.sh
```

In a migration, put the output of the current system in `tests/expected/`. The same check then runs for every pull request, and once more on AWS after every deployment.

To see the traces without an AWS account, use [samples/playground/telemetry](https://github.com/yutaro-sakamoto/Hagane-COBOL/tree/main/samples/playground/telemetry).

## Deploy it to AWS

You need an AWS account, the AWS CLI, Docker, Java 17 or later, Maven and Node.js.

```bash
scripts/cdk.sh bootstrap   # once for each account and region
scripts/cdk.sh deploy OrderBatch
scripts/run-job.sh         # runs the batch once and checks its output
```

Then look at:

- **CloudWatch > Dashboards**: orders, sales, runs and the log. The name is the output `DashboardName`
- **CloudWatch > Traces**: search for `annotation[cobol.program.id] = "ORDERJOB"`. Traces need a version of Hagane COBOL newer than 3.1.0; with an older one, the batch runs without them

Settings in [infra/cdk.json](infra/cdk.json):

- `schedule`: `on` runs the batch every night at 1:00, Tokyo time, with `input/orders.txt` in the bucket, as the orders of the day that has just ended. Put the file there first
- `alarmEmail`: the address to mail when a run fails

Nothing runs between the batches: the database pauses after five idle minutes, and the batch waits while it starts again. So you pay for the run time of the tasks and the database, and small amounts for storage, the secret, logs, metrics, the dashboard and the alarms. `scripts/cdk.sh destroy OrderBatch` removes everything, **including the database and the files in the bucket**.

Each SQL statement becomes a span. For a batch with very many statements, set `OTEL_INSTRUMENTATION_JDBC_ENABLED` to `false` in [BatchJob.java](infra/src/main/java/com/example/orderbatch/BatchJob.java) to keep only the spans of the programs and files.

## Checks

| Command | What it checks |
| -- | -- |
| `scripts/test.sh` | The output of the batch, that it can run again, that the job fails after an SQL error or a crash, and that a failed run leaves the database as it was |
| `scripts/check-infra.sh` | The infrastructure code: compiler warnings, unit tests, format (Spotless), static analysis (SpotBugs), security rules ([cdk-nag](https://github.com/cdklabs/cdk-nag), AWS Solutions) and the CloudFormation templates (cfn-lint) |
| `scripts/lint.sh` | The scripts (ShellCheck), the Dockerfile (hadolint) and the workflows (actionlint) |

The pipeline runs all of them. `cdk synth` and `cdk deploy` also stop if a rule of cdk-nag is broken. A rule that does not fit is acknowledged in the code, on one construct and with the reason. Dependabot proposes updates of the libraries, the images and the actions.

The CDK code follows the [best practices of AWS](https://docs.aws.amazon.com/cdk/v2/guide/best-practices.html): constructs for the parts and stacks only for the deployment, settings passed as properties, generated resource names, least privilege, and explicit removal policies and log retention.

## CI/CD with GitHub Actions

1. Copy the contents of this directory to the top of a new repository of yours.
2. Create the role that the pipeline uses. It works without AWS access keys, and only for the environment `production` of your repository:

   ```bash
   repo=OWNER/REPO
   scripts/cdk.sh deploy GitHubOidc -c githubRepo=$repo \
     -c githubOwnerId=$(gh api repos/$repo --jq .owner.id) \
     -c githubRepoId=$(gh api repos/$repo --jq .id)
   ```

   An account can have only one OIDC provider for GitHub. If yours has one already, use it in [GitHubOidcStack.java](infra/src/main/java/com/example/orderbatch/GitHubOidcStack.java) instead of creating it.
3. In the settings of the repository, create the environment `production` and **allow only the branch `main` to use it**. Add reviewers if a person must approve each deployment.
4. Set the repository variables `AWS_REGION` and `AWS_DEPLOY_ROLE_ARN` (the output `DeployRoleArn` of step 2).

From then on, [deploy.yml](.github/workflows/deploy.yml) tests every pull request, and every push to `main` is tested, deployed and run once on AWS.

### Another CI/CD service

The pipeline is deliberately thin: only the sign-in to AWS belongs to GitHub. In GitLab CI/CD, Jenkins, AWS CodePipeline or others, run the same commands:

| Stage | Commands |
| -- | -- |
| Test | `scripts/lint.sh`, `scripts/test.sh` and `scripts/check-infra.sh` |
| Sign in to AWS | Specific to the service: a role that may assume the `cdk-*` roles and run `scripts/run-job.sh` ([GitHubOidcStack.java](infra/src/main/java/com/example/orderbatch/GitHubOidcStack.java) shows the permissions) |
| Deploy | `scripts/cdk.sh deploy OrderBatch --require-approval never` |
| Check | `scripts/run-job.sh` |

## Use your own programs

1. Replace the programs in `cobol/`. For Shift_JIS source code use the image `hagane-cobol:latest`, for UTF-8 `hagane-cobol:latest-utf8` (`HAGANE_COBOL_IMAGE` in the [Dockerfile](Dockerfile)). Pin a version for production.
2. In `scripts/job-entrypoint.sh`, set a `DD_...` variable for each file and name the main program.
3. Create your tables with a migration tool instead of [ORDINIT.cbl](cobol/ORDINIT.cbl), and give the batch a database user with only the rights it needs: the sample uses the administrator.
4. Put input data in `data/` and the output of the current system in `tests/expected/`.
5. To make a job of several steps, add steps to the state machine in [BatchJob.java](infra/src/main/java/com/example/orderbatch/BatchJob.java).

This is a sample. Before production, review at least the network (the task has a public IP address, without inbound access), the deletion policies of the database and the bucket, and how long the logs are kept.
