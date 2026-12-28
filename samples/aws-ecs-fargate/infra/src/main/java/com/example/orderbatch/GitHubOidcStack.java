package com.example.orderbatch;

import java.util.List;
import java.util.Map;
import software.amazon.awscdk.Acknowledgment;
import software.amazon.awscdk.CfnOutput;
import software.amazon.awscdk.Duration;
import software.amazon.awscdk.Stack;
import software.amazon.awscdk.StackProps;
import software.amazon.awscdk.Validations;
import software.amazon.awscdk.services.iam.OidcProviderNative;
import software.amazon.awscdk.services.iam.PolicyStatement;
import software.amazon.awscdk.services.iam.Role;
import software.amazon.awscdk.services.iam.WebIdentityPrincipal;
import software.constructs.Construct;

/**
 * The role that GitHub Actions uses to deploy, without AWS access keys: only the jobs of the
 * environment "production" of one repository can assume it. For another CI/CD service, replace this
 * stack and keep the rest.
 */
public final class GitHubOidcStack extends Stack {
    private static final String ISSUER = "token.actions.githubusercontent.com";

    /**
     * The repository that may deploy.
     *
     * @param owner the owner
     * @param name the name of the repository
     * @param ownerId the number that GitHub gave the owner
     * @param id the number that GitHub gave the repository
     */
    public record Repository(String owner, String name, String ownerId, String id) {
        static Repository of(String ownerAndName, String ownerId, String id) {
            String[] parts = ownerAndName.split("/", -1);
            if (parts.length != 2 || ownerId.isEmpty() || id.isEmpty()) {
                throw new IllegalArgumentException(
                        "Needed: -c githubRepo=OWNER/REPO -c githubOwnerId=... -c githubRepoId=...");
            }
            return new Repository(parts[0], parts[1], ownerId, id);
        }

        /**
         * GitHub names the repository in one of two forms: the one with the IDs is the default for
         * repositories created since July 2026.
         */
        List<String> subjects(String environment) {
            String suffix = ":environment:" + environment;
            return List.of(
                    "repo:" + owner + "/" + name + suffix,
                    "repo:" + owner + "@" + ownerId + "/" + name + "@" + id + suffix);
        }
    }

    public GitHubOidcStack(Construct scope, String id, StackProps props, Repository repository) {
        super(scope, id, props);

        OidcProviderNative provider =
                OidcProviderNative.Builder.create(this, "GitHub")
                        .url("https://" + ISSUER)
                        .clientIds(List.of("sts.amazonaws.com"))
                        .build();
        Role role =
                Role.Builder.create(this, "DeployRole")
                        .maxSessionDuration(Duration.hours(1))
                        .assumedBy(
                                new WebIdentityPrincipal(
                                        provider.getOidcProviderArn(),
                                        Map.of(
                                                "StringEquals",
                                                Map.of(
                                                        ISSUER + ":aud",
                                                        "sts.amazonaws.com",
                                                        ISSUER + ":sub",
                                                        repository.subjects("production")))))
                        .build();

        // cdk deploy: the roles that "cdk bootstrap" created do the actual work
        allow(
                role,
                List.of("sts:AssumeRole"),
                "arn:aws:iam::" + getAccount() + ":role/cdk-*-" + getAccount() + "-" + getRegion());
        // scripts/run-job.sh
        allow(
                role,
                List.of("cloudformation:DescribeStacks"),
                arn("cloudformation", "stack/OrderBatch/*"));
        allow(
                role,
                List.of("states:StartExecution"),
                arn("states", "stateMachine:JobStateMachine*"));
        allow(
                role,
                List.of("states:DescribeExecution"),
                arn("states", "execution:JobStateMachine*:*"));
        allow(role, List.of("s3:ListBucket"), "arn:aws:s3:::orderbatch-data*");
        allow(
                role,
                List.of("s3:GetObject", "s3:PutObject"),
                "arn:aws:s3:::orderbatch-data*/smoke-test/*");

        Validations.of(role)
                .acknowledge(
                        Acknowledgment.builder()
                                .id("AwsSolutions-IAM5")
                                .reason(
                                        "The names of the resources are generated, so only their"
                                                + " beginnings are known here.")
                                .build());

        CfnOutput.Builder.create(this, "DeployRoleArn").value(role.getRoleArn()).build();
    }

    private String arn(String service, String resource) {
        return String.format("arn:aws:%s:%s:%s:%s", service, getRegion(), getAccount(), resource);
    }

    private static void allow(Role role, List<String> actions, String resource) {
        role.addToPolicy(
                PolicyStatement.Builder.create()
                        .actions(actions)
                        .resources(List.of(resource))
                        .build());
    }
}
