package com.example.orderbatch;

import java.util.List;
import java.util.Map;
import software.amazon.awscdk.CfnOutput;
import software.amazon.awscdk.Duration;
import software.amazon.awscdk.RemovalPolicy;
import software.amazon.awscdk.Stack;
import software.amazon.awscdk.StackProps;
import software.amazon.awscdk.TimeZone;
import software.amazon.awscdk.services.ec2.FlowLogDestination;
import software.amazon.awscdk.services.ec2.FlowLogOptions;
import software.amazon.awscdk.services.ec2.FlowLogTrafficType;
import software.amazon.awscdk.services.ec2.GatewayVpcEndpointAwsService;
import software.amazon.awscdk.services.ec2.GatewayVpcEndpointOptions;
import software.amazon.awscdk.services.ec2.SubnetConfiguration;
import software.amazon.awscdk.services.ec2.SubnetType;
import software.amazon.awscdk.services.ec2.Vpc;
import software.amazon.awscdk.services.logs.LogGroup;
import software.amazon.awscdk.services.logs.RetentionDays;
import software.amazon.awscdk.services.s3.BlockPublicAccess;
import software.amazon.awscdk.services.s3.Bucket;
import software.amazon.awscdk.services.s3.LifecycleRule;
import software.amazon.awscdk.services.scheduler.ContextAttribute;
import software.amazon.awscdk.services.scheduler.CronOptionsWithTimezone;
import software.amazon.awscdk.services.scheduler.Schedule;
import software.amazon.awscdk.services.scheduler.ScheduleExpression;
import software.amazon.awscdk.services.scheduler.ScheduleTargetInput;
import software.amazon.awscdk.services.scheduler.targets.StepFunctionsStartExecution;
import software.amazon.awscdk.services.stepfunctions.StateMachine;
import software.constructs.Construct;

/**
 * A nightly COBOL batch on ECS and Fargate.
 *
 * <pre>
 * EventBridge Scheduler -> Step Functions -> ECS task on Fargate
 *                                             |- job:       the COBOL programs <-> S3, Aurora PostgreSQL
 *                                             `- collector: OpenTelemetry -> X-Ray
 * </pre>
 *
 * Nothing runs, and no compute is billed, between the runs of the batch.
 */
public final class OrderBatchStack extends Stack {
    /**
     * What differs between deployments.
     *
     * @param scheduled whether the batch runs every night
     * @param alarmEmail the address to mail when a run fails, or an empty string
     */
    public record Settings(boolean scheduled, String alarmEmail) {}

    public OrderBatchStack(Construct scope, String id, StackProps props, Settings settings) {
        super(scope, id, props);

        Bucket data = bucket();
        Vpc vpc = vpc();
        BatchDatabase database = new BatchDatabase(this, "Database", vpc);
        BatchJob job = new BatchJob(this, "Job", vpc, data, database);
        schedule(job.getStateMachine(), data, settings.scheduled());
        BatchMonitoring monitoring =
                new BatchMonitoring(this, "Monitoring", job, settings.alarmEmail());

        output("BucketName", data.getBucketName());
        output("StateMachineArn", job.getStateMachine().getStateMachineArn());
        output("DashboardName", monitoring.getDashboard().getDashboardName());
    }

    /**
     * The order files and the reports. "cdk destroy" deletes them with the bucket: use
     * RemovalPolicy.RETAIN for data that matters.
     */
    private Bucket bucket() {
        Bucket accessLogs =
                Bucket.Builder.create(this, "AccessLogs")
                        .blockPublicAccess(BlockPublicAccess.BLOCK_ALL)
                        .enforceSsl(true)
                        .lifecycleRules(
                                List.of(
                                        LifecycleRule.builder()
                                                .expiration(Duration.days(90))
                                                .build()))
                        .removalPolicy(RemovalPolicy.DESTROY)
                        .autoDeleteObjects(true)
                        .build();
        return Bucket.Builder.create(this, "Data")
                .serverAccessLogsBucket(accessLogs)
                .blockPublicAccess(BlockPublicAccess.BLOCK_ALL)
                .enforceSsl(true)
                .removalPolicy(RemovalPolicy.DESTROY)
                .autoDeleteObjects(true)
                .build();
    }

    private Vpc vpc() {
        LogGroup rejected =
                LogGroup.Builder.create(this, "RejectedTraffic")
                        .retention(RetentionDays.ONE_MONTH)
                        .removalPolicy(RemovalPolicy.DESTROY)
                        .build();
        // Public subnets without a NAT gateway: the task can reach AWS, and no
        // inbound connection is allowed. The database has no way to the internet.
        return Vpc.Builder.create(this, "Vpc")
                .maxAzs(2)
                .natGateways(0)
                .subnetConfiguration(
                        List.of(
                                SubnetConfiguration.builder()
                                        .name("public")
                                        .subnetType(SubnetType.PUBLIC)
                                        .build(),
                                SubnetConfiguration.builder()
                                        .name("database")
                                        .subnetType(SubnetType.PRIVATE_ISOLATED)
                                        .build()))
                .gatewayEndpoints(
                        Map.of(
                                "S3",
                                GatewayVpcEndpointOptions.builder()
                                        .service(GatewayVpcEndpointAwsService.S3)
                                        .build()))
                .flowLogs(
                        Map.of(
                                "Rejected",
                                FlowLogOptions.builder()
                                        .trafficType(FlowLogTrafficType.REJECT)
                                        .destination(FlowLogDestination.toCloudWatchLogs(rejected))
                                        .build()))
                .build();
    }

    /** Every night at 1:00, Tokyo time. Off until "schedule" is "on" in cdk.json. */
    private void schedule(StateMachine stateMachine, Bucket bucket, boolean enabled) {
        Schedule.Builder.create(this, "Nightly")
                .schedule(
                        ScheduleExpression.cron(
                                CronOptionsWithTimezone.builder()
                                        .hour("1")
                                        .minute("0")
                                        .timeZone(TimeZone.ASIA_TOKYO)
                                        .build()))
                .enabled(enabled)
                .target(
                        StepFunctionsStartExecution.Builder.create(stateMachine)
                                .input(
                                        ScheduleTargetInput.fromObject(
                                                Map.of(
                                                        // In UTC: at 1:00 in Tokyo, the date of
                                                        // the day that has just ended
                                                        "orderDate",
                                                        ContextAttribute.getScheduledTime(),
                                                        "input",
                                                        bucket.s3UrlForObject("input/orders.txt"),
                                                        "output",
                                                        bucket.s3UrlForObject("output"))))
                                .build())
                .build();
    }

    private void output(String name, String value) {
        CfnOutput.Builder.create(this, name).value(value).build();
    }
}
