#!/bin/bash
# Runs the deployed batch once on AWS with data/orders.txt, waits for it and
# compares its output with tests/expected/. It uses the prefix smoke-test/ of
# the bucket and the order date 2000-01-01, so it does not touch the files and the
# orders of the nightly runs.
set -euo pipefail
cd "$(dirname "$0")/.."

output() {
  aws cloudformation describe-stacks --stack-name OrderBatch \
    --query "Stacks[0].Outputs[?OutputKey=='$1'].OutputValue" --output text
}
bucket="$(output BucketName)"
state_machine="$(output StateMachineArn)"

run="smoke-test/$(date -u +%Y%m%dT%H%M%SZ)"
aws s3 cp --only-show-errors data/orders.txt "s3://$bucket/$run/orders.txt"
execution="$(aws stepfunctions start-execution --state-machine-arn "$state_machine" \
  --input "{\"orderDate\":\"2000-01-01\",\"input\":\"s3://$bucket/$run/orders.txt\",\"output\":\"s3://$bucket/$run/output\"}" \
  --query executionArn --output text)"
echo "Started $execution"

status=RUNNING
for ((i = 0; i < 90; i++)); do
  status="$(aws stepfunctions describe-execution --execution-arn "$execution" \
    --query status --output text)"
  [ "$status" = RUNNING ] || break
  sleep 10
done
echo "Status: $status"
[ "$status" = SUCCEEDED ]

actual="$(mktemp -d)"
trap 'rm -rf "$actual"' EXIT
aws s3 cp --only-show-errors --recursive "s3://$bucket/$run/output/" "$actual/"
cat "$actual/report.txt"
diff -r tests/expected "$actual"
echo "OK: the output is the same as tests/expected/"
