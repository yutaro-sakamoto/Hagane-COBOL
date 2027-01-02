package com.example.orderbatch;

import io.github.cdklabs.cdknag.AwsSolutionsChecks;
import java.util.Objects;
import software.amazon.awscdk.App;
import software.amazon.awscdk.Environment;
import software.amazon.awscdk.StackProps;
import software.amazon.awscdk.Tags;
import software.amazon.awscdk.Validations;

/** The CDK app: the batch itself, and the role that lets GitHub Actions deploy it. */
public final class OrderBatchApp {
    private OrderBatchApp() {}

    public static void main(String[] args) {
        App app = new App();
        addStacks(app);
        app.synth();
    }

    /** Only this method reads the settings (cdk.json, -c) and the environment. */
    static void addStacks(App app) {
        StackProps props =
                StackProps.builder()
                        .env(
                                Environment.builder()
                                        .account(System.getenv("CDK_DEFAULT_ACCOUNT"))
                                        .region(System.getenv("CDK_DEFAULT_REGION"))
                                        .build())
                        .build();

        new OrderBatchStack(
                app,
                "OrderBatch",
                props,
                new OrderBatchStack.Settings(
                        "on".equals(setting(app, "schedule")), setting(app, "alarmEmail")));

        // Deployed once by hand: cdk deploy GitHubOidc -c githubRepo=OWNER/REPO ...
        String repo = setting(app, "githubRepo");
        if (!repo.isEmpty()) {
            new GitHubOidcStack(
                    app,
                    "GitHubOidc",
                    props,
                    GitHubOidcStack.Repository.of(
                            repo, setting(app, "githubOwnerId"), setting(app, "githubRepoId")));
        }

        Tags.of(app).add("Project", "order-batch");
        // cdk-nag: "cdk synth" and "cdk deploy" stop if a rule of AWS Solutions is broken
        Validations.of(app).addPlugins(new AwsSolutionsChecks(app));
    }

    private static String setting(App app, String name) {
        return Objects.toString(app.getNode().tryGetContext(name), "");
    }
}
