#!/bin/bash
# Checks the infrastructure code without an AWS account:
#   mvn verify   compiler warnings, unit tests, format (Spotless), SpotBugs
#   cdk synth    the rules of cdk-nag (AWS Solutions)
#   cfn-lint     the CloudFormation templates that cdk synth made
# Needs Docker, Java, Maven, Node.js and pipx (or uvx).
set -euo pipefail
cd "$(dirname "$0")/../infra"

mvn -B verify
# With the settings of the stack GitHubOidc, so that it is checked too
../scripts/cdk.sh synth --quiet \
  -c githubRepo=owner/repo -c githubOwnerId=1 -c githubRepoId=2
# W3005: the CDK adds DependsOn where a reference is enough, which is harmless
lint_options=(--ignore-checks W3005 -- cdk.out/*.template.json)
if command -v pipx > /dev/null; then
  pipx run cfn-lint==1.64.0 "${lint_options[@]}"
else
  uvx cfn-lint@1.64.0 "${lint_options[@]}"
fi
echo "OK: the infrastructure code has no findings"
