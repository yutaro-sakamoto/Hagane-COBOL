package com.example.orderbatch;

import static org.junit.jupiter.api.Assertions.assertDoesNotThrow;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Map;
import org.junit.jupiter.api.Test;
import software.amazon.awscdk.App;
import software.amazon.awscdk.AppProps;
import software.amazon.awscdk.Stack;
import software.amazon.awscdk.assertions.Match;
import software.amazon.awscdk.assertions.Template;
import software.amazon.awscdk.services.s3.Bucket;

/** Tests of what matters in the templates; the details are left to the CDK. */
class OrderBatchAppTest {
    private static final Map<String, String> REPOSITORY =
            Map.of("githubRepo", "octo/batch", "githubOwnerId", "12", "githubRepoId", "34");

    private static App app(Map<String, String> settings) {
        App app = new App(AppProps.builder().context(settings).build());
        OrderBatchApp.addStacks(app);
        return app;
    }

    private static Template template(String stack, Map<String, String> settings) {
        return Template.fromStack((Stack) app(settings).getNode().findChild(stack));
    }

    private static Template batch(Map<String, String> settings) {
        return template("OrderBatch", settings);
    }

    /** synth() throws an exception if a rule of cdk-nag is broken. */
    @Test
    void theRulesOfCdkNagAreKept() {
        assertDoesNotThrow(() -> app(REPOSITORY).synth());
    }

    @Test
    void cdkNagFindsABrokenRule() {
        App app = app(Map.of());
        new Bucket((Stack) app.getNode().findChild("OrderBatch"), "WithoutAccessLog");
        RuntimeException e = assertThrows(RuntimeException.class, app::synth);
        assertTrue(e.getMessage().contains("ValidationFailed"), e.getMessage());
    }

    @Test
    void theJobIsTracedAndSurvivesTheCollector() {
        Object traced = Map.of("Name", "COB_OTEL_ENABLED", "Value", "Y");
        Object collector = Match.objectLike(Map.of("Name", "collector", "Essential", false));
        Object job =
                Match.objectLike(
                        Map.of(
                                "Name",
                                "job",
                                "Essential",
                                true,
                                "Environment",
                                Match.arrayWith(List.of(traced))));
        batch(Map.of())
                .hasResourceProperties(
                        "AWS::ECS::TaskDefinition",
                        Map.of("ContainerDefinitions", Match.arrayWith(List.of(collector, job))));
    }

    @Test
    void theDatabasePausesAndIsNotPublic() {
        Template template = batch(Map.of());
        template.hasResourceProperties(
                "AWS::RDS::DBCluster",
                Map.of(
                        "ManageMasterUserPassword",
                        true,
                        "ServerlessV2ScalingConfiguration",
                        Match.objectLike(Map.of("MinCapacity", 0, "SecondsUntilAutoPause", 300))));
        template.hasResourceProperties("AWS::RDS::DBInstance", Map.of("PubliclyAccessible", false));
        // Only the job can connect: one rule, from a security group and not from addresses
        template.resourceCountIs("AWS::EC2::SecurityGroupIngress", 1);
        template.hasResourceProperties(
                "AWS::EC2::SecurityGroupIngress",
                Map.of("SourceSecurityGroupId", Match.anyValue(), "CidrIp", Match.absent()));
    }

    @Test
    void theJobGetsThePasswordAsASecret() {
        Object password =
                Match.objectLike(Map.of("Name", "OCDB_DB_PASS", "ValueFrom", Match.anyValue()));
        Object job =
                Match.objectLike(
                        Map.of("Name", "job", "Secrets", Match.arrayWith(List.of(password))));
        batch(Map.of())
                .hasResourceProperties(
                        "AWS::ECS::TaskDefinition",
                        Map.of("ContainerDefinitions", Match.arrayWith(List.of(job))));
    }

    @Test
    void theJobCannotDeleteFiles() {
        String policies = batch(Map.of()).findResources("AWS::IAM::Policy").toString();
        assertTrue(policies.contains("s3:PutObject"), policies);
        assertFalse(policies.contains("s3:Delete"), policies);
    }

    @Test
    void theScheduleIsOffUnlessAskedFor() {
        batch(Map.of())
                .hasResourceProperties("AWS::Scheduler::Schedule", Map.of("State", "DISABLED"));
        batch(Map.of("schedule", "on"))
                .hasResourceProperties("AWS::Scheduler::Schedule", Map.of("State", "ENABLED"));
    }

    @Test
    void failuresAreMailedIfThereIsAnAddress() {
        batch(Map.of()).resourceCountIs("AWS::SNS::Subscription", 0);

        Template template = batch(Map.of("alarmEmail", "ops@example.com"));
        template.hasResourceProperties(
                "AWS::SNS::Subscription", Map.of("Endpoint", "ops@example.com"));
        for (String metric : List.of("ExecutionsFailed", "ExecutionsTimedOut")) {
            template.hasResourceProperties(
                    "AWS::CloudWatch::Alarm",
                    Map.of("MetricName", metric, "AlarmActions", Match.anyValue()));
        }
        // Without this statement the alarms could not publish to the topic
        Object publish =
                Match.objectLike(
                        Map.of(
                                "Effect", "Allow",
                                "Action", "sns:Publish",
                                "Principal", Map.of("Service", "cloudwatch.amazonaws.com")));
        template.hasResourceProperties(
                "AWS::SNS::TopicPolicy",
                Map.of(
                        "PolicyDocument",
                        Match.objectLike(Map.of("Statement", Match.arrayWith(List.of(publish))))));
    }

    @Test
    void onlyTheProductionEnvironmentOfTheRepositoryCanDeploy() {
        Object condition =
                Map.of(
                        "StringEquals",
                        Map.of(
                                "token.actions.githubusercontent.com:aud",
                                "sts.amazonaws.com",
                                "token.actions.githubusercontent.com:sub",
                                List.of(
                                        "repo:octo/batch:environment:production",
                                        "repo:octo@12/batch@34:environment:production")));
        Object statement = Match.objectLike(Map.of("Condition", condition));
        template("GitHubOidc", REPOSITORY)
                .hasResourceProperties(
                        "AWS::IAM::Role",
                        Map.of(
                                "AssumeRolePolicyDocument",
                                Match.objectLike(Map.of("Statement", List.of(statement)))));
    }

    @Test
    void theOidcStackNeedsTheIdsOfTheRepository() {
        assertThrows(IllegalArgumentException.class, () -> app(Map.of("githubRepo", "octo/batch")));
    }
}
