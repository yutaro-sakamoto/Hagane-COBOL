package com.example.orderbatch;

import java.util.Objects;
import software.amazon.awscdk.Duration;
import software.amazon.awscdk.RemovalPolicy;
import software.amazon.awscdk.services.ec2.ISecurityGroup;
import software.amazon.awscdk.services.ec2.SubnetSelection;
import software.amazon.awscdk.services.ec2.SubnetType;
import software.amazon.awscdk.services.ec2.Vpc;
import software.amazon.awscdk.services.ecs.Secret;
import software.amazon.awscdk.services.rds.AuroraPostgresClusterEngineProps;
import software.amazon.awscdk.services.rds.AuroraPostgresEngineVersion;
import software.amazon.awscdk.services.rds.ClusterInstance;
import software.amazon.awscdk.services.rds.Credentials;
import software.amazon.awscdk.services.rds.DatabaseCluster;
import software.amazon.awscdk.services.rds.DatabaseClusterEngine;
import software.constructs.Construct;

/**
 * The database that the EXEC SQL statements use: Aurora PostgreSQL Serverless v2. It pauses when no
 * job has used it for five minutes, and starts again when a job connects.
 */
public final class BatchDatabase extends Construct {
    private static final String NAME = "orders";

    private final DatabaseCluster cluster;

    /**
     * Creates the database.
     *
     * @param scope the parent of this construct
     * @param id the ID of this construct
     * @param vpc the network, which must have isolated subnets
     */
    public BatchDatabase(Construct scope, String id, Vpc vpc) {
        super(scope, id);
        cluster =
                DatabaseCluster.Builder.create(this, "Cluster")
                        .engine(
                                DatabaseClusterEngine.auroraPostgres(
                                        AuroraPostgresClusterEngineProps.builder()
                                                .version(AuroraPostgresEngineVersion.VER_16_13)
                                                .build()))
                        .writer(ClusterInstance.serverlessV2("Writer"))
                        .serverlessV2MinCapacity(0)
                        .serverlessV2MaxCapacity(2)
                        .serverlessV2AutoPauseDuration(Duration.minutes(5))
                        .vpc(vpc)
                        .vpcSubnets(
                                SubnetSelection.builder()
                                        .subnetType(SubnetType.PRIVATE_ISOLATED)
                                        .build())
                        .defaultDatabaseName(NAME)
                        .credentials(Credentials.fromUsername("batch"))
                        // RDS creates the password, keeps it in Secrets Manager and rotates it
                        .manageMasterUserPassword(true)
                        .storageEncrypted(true)
                        // "cdk destroy" deletes the orders: use RemovalPolicy.SNAPSHOT and
                        // deletionProtection(true) for data that matters
                        .removalPolicy(RemovalPolicy.DESTROY)
                        .build();
        BatchJob.acknowledge(
                cluster,
                "AwsSolutions-RDS6",
                "EXEC SQL CONNECT signs in with a password, which RDS rotates.");
        BatchJob.acknowledge(
                cluster, "AwsSolutions-RDS10", "A sample: \"cdk destroy\" must remove everything.");
    }

    /** Lets the members of a security group connect. */
    public void allowFrom(ISecurityGroup group) {
        cluster.getConnections().allowDefaultPortFrom(group);
    }

    /** The value of OCDB_DB_NAME: name@host:port. */
    public String getAddress() {
        return NAME + "@" + cluster.getClusterEndpoint().getSocketAddress();
    }

    /** A field of the secret: username or password. */
    public Secret getSecret(String field) {
        return Secret.fromSecretsManager(Objects.requireNonNull(cluster.getSecret()), field);
    }
}
