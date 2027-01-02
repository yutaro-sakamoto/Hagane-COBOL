#!/bin/bash
# Runs the CDK CLI, in the one version that everyone and the pipeline use:
#   scripts/cdk.sh deploy OrderBatch
set -euo pipefail
cd "$(dirname "$0")/../infra"
exec npx --yes aws-cdk@2.1152.0 "$@"
