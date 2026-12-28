package com.example.orderbatch;

import java.io.IOException;
import java.io.UncheckedIOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.Map;
import software.amazon.awscdk.Acknowledgment;
import software.amazon.awscdk.Duration;
import software.amazon.awscdk.RemovalPolicy;
import software.amazon.awscdk.Validations;
import software.amazon.awscdk.services.ec2.SecurityGroup;
import software.amazon.awscdk.services.ec2.SubnetSelection;
import software.amazon.awscdk.services.ec2.SubnetType;
import software.amazon.awscdk.services.ec2.Vpc;
import software.amazon.awscdk.services.ecr.assets.Platform;
import software.amazon.awscdk.services.ecs.AssetImageProps;
import software.amazon.awscdk.services.ecs.AwsLogDriverProps;
import software.amazon.awscdk.services.ecs.Cluster;
import software.amazon.awscdk.services.ecs.ContainerDefinition;
import software.amazon.awscdk.services.ecs.ContainerDefinitionOptions;
import software.amazon.awscdk.services.ecs.ContainerDependency;
import software.amazon.awscdk.services.ecs.ContainerDependencyCondition;
import software.amazon.awscdk.services.ecs.ContainerImage;
import software.amazon.awscdk.services.ecs.ContainerInsights;
import software.amazon.awscdk.services.ecs.FargateTaskDefinition;
import software.amazon.awscdk.services.ecs.LogDriver;
import software.amazon.awscdk.services.iam.PolicyStatement;
import software.amazon.awscdk.services.logs.LogGroup;
import software.amazon.awscdk.services.logs.RetentionDays;
import software.amazon.awscdk.services.s3.Bucket;
import software.amazon.awscdk.services.stepfunctions.DefinitionBody;
import software.amazon.awscdk.services.stepfunctions.IntegrationPattern;
import software.amazon.awscdk.services.stepfunctions.JsonPath;
import software.amazon.awscdk.services.stepfunctions.LogLevel;
import software.amazon.awscdk.services.stepfunctions.LogOptions;
import software.amazon.awscdk.services.stepfunctions.StateMachine;
import software.amazon.awscdk.services.stepfunctions.Timeout;
import software.amazon.awscdk.services.stepfunctions.tasks.ContainerOverride;
import software.amazon.awscdk.services.stepfunctions.tasks.EcsFargateLaunchTarget;
import software.amazon.awscdk.services.stepfunctions.tasks.EcsRunTask;
import software.amazon.awscdk.services.stepfunctions.tasks.TaskEnvironmentVariable;
import software.constructs.Construct;

/**
 * A COBOL program that runs as a job: a state machine that starts an ECS task on Fargate. The input
 * of the state machine names the order date, the input file and the output directory of the job.
 */
public final class BatchJob extends Construct {
    private static final String COLLECTOR_IMAGE =
            "public.ecr.aws/aws-observability/aws-otel-collector:v0.52.0";

    private final LogGroup log;
    private final StateMachine stateMachine;

    /**
     * Creates the job.
     *
     * @param scope the parent of this construct
     * @param id the ID of this construct
     * @param vpc the network, which must have public subnets
     * @param data the bucket that the job reads and writes
     * @param database the database that the job uses
     */
    public BatchJob(Construct scope, String id, Vpc vpc, Bucket data, BatchDatabase database) {
        super(scope, id);
        log = logGroup("Log");
        FargateTaskDefinition task = taskDefinition(log, database);
        // Only what the job does: not grantReadWrite(), which also allows deleting
        task.addToTaskRolePolicy(
                PolicyStatement.Builder.create()
                        .actions(List.of("s3:GetObject"))
                        .resources(
                                List.of(
                                        data.arnForObjects("input/*"),
                                        data.arnForObjects("smoke-test/*")))
                        .build());
        task.addToTaskRolePolicy(
                PolicyStatement.Builder.create()
                        .actions(List.of("s3:PutObject"))
                        .resources(
                                List.of(
                                        data.arnForObjects("output/*"),
                                        data.arnForObjects("smoke-test/*")))
                        .build());
        SecurityGroup group =
                SecurityGroup.Builder.create(this, "TaskSecurityGroup")
                        .vpc(vpc)
                        .description("The tasks of the job: no inbound access")
                        .build();
        database.allowFrom(group);
        stateMachine = stateMachine(vpc, group, task);

        // The rules of cdk-nag that do not fit, each with the reason
        acknowledge(
                task,
                "AwsSolutions-ECS2",
                "The environment variables are settings. The password is a secret.");
        acknowledge(
                task,
                "AwsSolutions-IAM5",
                "The objects of a job have varying names below fixed prefixes. X-Ray and"
                        + " ecr:GetAuthorizationToken accept no resource other than *.");
        acknowledge(
                stateMachine,
                "AwsSolutions-IAM5",
                "X-Ray and the delivery of logs accept no resource other than *.");
    }

    /** Accepts that a construct breaks a rule of cdk-nag. */
    static void acknowledge(Construct construct, String rule, String reason) {
        Validations.of(construct)
                .acknowledge(Acknowledgment.builder().id(rule).reason(reason).build());
    }

    /** The log of the COBOL programs, which SYSOUT was. */
    public LogGroup getLog() {
        return log;
    }

    public StateMachine getStateMachine() {
        return stateMachine;
    }

    private LogGroup logGroup(String id) {
        return LogGroup.Builder.create(this, id)
                .retention(RetentionDays.ONE_MONTH)
                .removalPolicy(RemovalPolicy.DESTROY)
                .build();
    }

    private FargateTaskDefinition taskDefinition(LogGroup jobLog, BatchDatabase database) {
        FargateTaskDefinition task =
                FargateTaskDefinition.Builder.create(this, "Task")
                        .cpu(512)
                        .memoryLimitMiB(1024)
                        .build();

        // Not essential: the batch goes on even if the collector fails.
        ContainerDefinition collector =
                task.addContainer(
                        "collector",
                        ContainerDefinitionOptions.builder()
                                .image(ContainerImage.fromRegistry(COLLECTOR_IMAGE))
                                .essential(false)
                                .environment(Map.of("AOT_CONFIG_CONTENT", collectorConfig()))
                                .logging(logs(logGroup("CollectorLog"), "collector"))
                                .build());
        task.addToTaskRolePolicy(
                PolicyStatement.Builder.create()
                        .actions(List.of("xray:PutTraceSegments", "xray:PutTelemetryRecords"))
                        .resources(List.of("*"))
                        .build());

        ContainerDefinition job =
                task.addContainer(
                        "job",
                        ContainerDefinitionOptions.builder()
                                // Built from the Dockerfile of the parent directory and pushed
                                // to ECR by "cdk deploy"
                                .image(
                                        ContainerImage.fromAsset(
                                                "..",
                                                AssetImageProps.builder()
                                                        .platform(Platform.LINUX_AMD64)
                                                        .build()))
                                .environment(
                                        Map.of(
                                                "COB_OTEL_ENABLED", "Y",
                                                "JAVA_TOOL_OPTIONS",
                                                        "-javaagent:/app/opentelemetry-javaagent.jar",
                                                "OTEL_SERVICE_NAME", "order-batch",
                                                "OTEL_EXPORTER_OTLP_ENDPOINT",
                                                        "http://localhost:4318",
                                                "OTEL_METRICS_EXPORTER", "none",
                                                "OTEL_LOGS_EXPORTER", "none",
                                                "OCDB_DB_NAME", database.getAddress()))
                                .secrets(
                                        Map.of(
                                                "OCDB_DB_USER", database.getSecret("username"),
                                                "OCDB_DB_PASS", database.getSecret("password")))
                                .logging(logs(jobLog, "job"))
                                .build());
        job.addContainerDependencies(
                ContainerDependency.builder()
                        .container(collector)
                        .condition(ContainerDependencyCondition.START)
                        .build());
        return task;
    }

    private static LogDriver logs(LogGroup group, String prefix) {
        return LogDriver.awsLogs(
                AwsLogDriverProps.builder().logGroup(group).streamPrefix(prefix).build());
    }

    private static String collectorConfig() {
        try {
            return Files.readString(Path.of("../otel/collector.yaml"));
        } catch (IOException e) {
            throw new UncheckedIOException(e);
        }
    }

    /** One step per job step; add more steps here to build a longer job. */
    private StateMachine stateMachine(Vpc vpc, SecurityGroup group, FargateTaskDefinition task) {
        Cluster cluster =
                Cluster.Builder.create(this, "Cluster")
                        .vpc(vpc)
                        .containerInsightsV2(ContainerInsights.ENABLED)
                        .build();

        EcsRunTask runOrderJob =
                EcsRunTask.Builder.create(this, "RunOrderJob")
                        .integrationPattern(IntegrationPattern.RUN_JOB)
                        .cluster(cluster)
                        .taskDefinition(task)
                        .launchTarget(new EcsFargateLaunchTarget())
                        .assignPublicIp(true)
                        .securityGroups(List.of(group))
                        .subnets(SubnetSelection.builder().subnetType(SubnetType.PUBLIC).build())
                        .containerOverrides(
                                List.of(
                                        ContainerOverride.builder()
                                                .containerDefinition(task.findContainer("job"))
                                                .environment(
                                                        List.of(
                                                                fromInput(
                                                                        "ORDER_DATE",
                                                                        "$.orderDate"),
                                                                fromInput("INPUT_FILE", "$.input"),
                                                                fromInput(
                                                                        "OUTPUT_DIR", "$.output")))
                                                .build()))
                        .taskTimeout(Timeout.duration(Duration.hours(1)))
                        .build();

        return StateMachine.Builder.create(this, "StateMachine")
                .tracingEnabled(true)
                .logs(
                        LogOptions.builder()
                                .destination(logGroup("StateMachineLog"))
                                .level(LogLevel.ALL)
                                .build())
                .definitionBody(DefinitionBody.fromChainable(runOrderJob))
                .build();
    }

    private static TaskEnvironmentVariable fromInput(String name, String path) {
        return TaskEnvironmentVariable.builder().name(name).value(JsonPath.stringAt(path)).build();
    }
}
