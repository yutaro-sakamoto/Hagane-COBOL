#!/bin/bash
# Builds the container image, runs the batch in it with data/orders.txt and
# compares the output with tests/expected/. Needs only Docker.
#
#   HAGANE_COBOL_IMAGE   the compiler image to use (default: see Dockerfile)
#
# In a migration, put the output of the current system in tests/expected/.
set -euo pipefail
cd "$(dirname "$0")/.."

image=order-batch:test
docker build --platform linux/amd64 -t "$image" \
  ${HAGANE_COBOL_IMAGE:+--build-arg "HAGANE_COBOL_IMAGE=$HAGANE_COBOL_IMAGE"} .

actual="$(mktemp -d)"
container="$(docker create --platform linux/amd64 \
  -e INPUT_FILE=/tmp/orders.txt -e OUTPUT_DIR=/tmp "$image")"
trap 'docker rm -f "$container" > /dev/null; rm -rf "$actual"' EXIT
docker cp data/orders.txt "$container:/tmp/orders.txt"
docker start --attach "$container"
docker cp "$container:/tmp/report.txt" "$actual/"
docker cp "$container:/tmp/rejects.txt" "$actual/"
diff -r tests/expected "$actual"
echo "OK: the output is the same as tests/expected/"

# A program that dies must make the job fail: here, a JVM that cannot start
if docker run --rm --platform linux/amd64 -e JAVA_TOOL_OPTIONS=-Xinvalid \
  -e INPUT_FILE=/etc/hostname -e OUTPUT_DIR=/tmp "$image"; then
  echo "The job succeeded although its program failed" >&2
  exit 1
fi
echo "OK: the job fails if its program fails"
