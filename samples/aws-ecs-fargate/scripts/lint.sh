#!/bin/bash
# Checks the files that are not Java: the shell scripts (ShellCheck), the
# Dockerfile (hadolint) and the workflows (actionlint). Needs only Docker.
set -euo pipefail
cd "$(dirname "$0")/.."

rc=0
for script in scripts/*.sh; do
  echo "ShellCheck: $script"
  docker run --rm -i koalaman/shellcheck:v0.11.0 - < "$script" || rc=1
done
echo "hadolint: Dockerfile"
docker run --rm -i hadolint/hadolint:v2.14.0 hadolint --ignore DL3041 - < Dockerfile || rc=1
for workflow in .github/workflows/*.yml; do
  echo "actionlint: $workflow"
  docker run --rm -i rhysd/actionlint:1.7.12 -color - < "$workflow" || rc=1
done
exit "$rc"
