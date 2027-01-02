package com.example.orderbatch;

import java.util.List;
import java.util.Map;
import software.amazon.awscdk.Duration;
import software.amazon.awscdk.Stack;
import software.amazon.awscdk.services.cloudwatch.Alarm;
import software.amazon.awscdk.services.cloudwatch.ComparisonOperator;
import software.amazon.awscdk.services.cloudwatch.Dashboard;
import software.amazon.awscdk.services.cloudwatch.GraphWidget;
import software.amazon.awscdk.services.cloudwatch.IMetric;
import software.amazon.awscdk.services.cloudwatch.LogQueryWidget;
import software.amazon.awscdk.services.cloudwatch.Metric;
import software.amazon.awscdk.services.cloudwatch.MetricOptions;
import software.amazon.awscdk.services.cloudwatch.TreatMissingData;
import software.amazon.awscdk.services.cloudwatch.actions.SnsAction;
import software.amazon.awscdk.services.iam.PolicyStatement;
import software.amazon.awscdk.services.iam.ServicePrincipal;
import software.amazon.awscdk.services.logs.FilterPattern;
import software.amazon.awscdk.services.logs.LogGroup;
import software.amazon.awscdk.services.logs.MetricFilterOptions;
import software.amazon.awscdk.services.sns.Topic;
import software.amazon.awscdk.services.sns.subscriptions.EmailSubscription;
import software.amazon.awscdk.services.stepfunctions.StateMachine;
import software.constructs.Construct;

/** The dashboard of a job, and an alarm that sends a mail when a run fails. */
public final class BatchMonitoring extends Construct {
    private static final String METRIC_NAMESPACE = "OrderBatch";

    private static final MetricOptions FIVE_MINUTES =
            MetricOptions.builder().period(Duration.minutes(5)).build();

    private final Dashboard dashboard;

    /**
     * Creates the monitoring of a job.
     *
     * @param scope the parent of this construct
     * @param id the ID of this construct
     * @param job the job to monitor
     * @param alarmEmail the address to mail when a run fails, or an empty string
     */
    public BatchMonitoring(Construct scope, String id, BatchJob job, String alarmEmail) {
        super(scope, id);
        StateMachine stateMachine = job.getStateMachine();
        LogGroup jobLog = job.getLog();

        // ORDERJOB displays lines such as "ORDERS-VALID 9". CloudWatch Logs turns
        // them into metrics, without a change to the COBOL programs.
        IMetric valid = displayedNumber(jobLog, "ORDERS-VALID");
        IMetric rejected = displayedNumber(jobLog, "ORDERS-REJECTED");
        IMetric amount = displayedNumber(jobLog, "SALES-AMOUNT");

        Topic alerts = Topic.Builder.create(this, "Alerts").enforceSsl(true).build();
        // enforceSsl() adds a topic policy, which replaces the default one: without
        // this statement, the alarms could not publish
        alerts.addToResourcePolicy(
                PolicyStatement.Builder.create()
                        .principals(List.of(new ServicePrincipal("cloudwatch.amazonaws.com")))
                        .actions(List.of("sns:Publish"))
                        .resources(List.of(alerts.getTopicArn()))
                        .conditions(
                                Map.of(
                                        "StringEquals",
                                        Map.of("aws:SourceAccount", Stack.of(this).getAccount())))
                        .build());
        alarm("Failed", stateMachine.metricFailed(FIVE_MINUTES), alerts);
        alarm("TimedOut", stateMachine.metricTimedOut(FIVE_MINUTES), alerts);
        if (!alarmEmail.isEmpty()) {
            alerts.addSubscription(new EmailSubscription(alarmEmail));
        }

        dashboard = Dashboard.Builder.create(this, "Dashboard").build();
        dashboard.addWidgets(
                graph("Orders", List.of(valid, rejected)),
                graph("Sales amount", List.of(amount)),
                graph("Runs", List.of(stateMachine.metricSucceeded(), stateMachine.metricFailed())),
                graph("Run time", List.of(stateMachine.metricTime())));
        dashboard.addWidgets(
                LogQueryWidget.Builder.create()
                        .title("Job log")
                        .logGroupNames(List.of(jobLog.getLogGroupName()))
                        .queryLines(
                                List.of(
                                        "fields @timestamp, @message",
                                        "sort @timestamp desc",
                                        "limit 50"))
                        .width(24)
                        .height(8)
                        .build());
    }

    private void alarm(String id, IMetric metric, Topic alerts) {
        Alarm.Builder.create(this, id)
                .metric(metric)
                .threshold(1)
                .evaluationPeriods(1)
                .comparisonOperator(ComparisonOperator.GREATER_THAN_OR_EQUAL_TO_THRESHOLD)
                .treatMissingData(TreatMissingData.NOT_BREACHING)
                .build()
                .addAlarmAction(new SnsAction(alerts));
    }

    public Dashboard getDashboard() {
        return dashboard;
    }

    private static Metric displayedNumber(LogGroup log, String label) {
        return log.addMetricFilter(
                        label,
                        MetricFilterOptions.builder()
                                .filterPattern(
                                        FilterPattern.spaceDelimited("label", "value")
                                                .whereString("label", "=", label))
                                .metricNamespace(METRIC_NAMESPACE)
                                .metricName(label)
                                .metricValue("$value")
                                .build())
                .metric(MetricOptions.builder().statistic("Sum").build());
    }

    private static GraphWidget graph(String title, List<? extends IMetric> metrics) {
        return GraphWidget.Builder.create().title(title).left(metrics).width(6).build();
    }
}
