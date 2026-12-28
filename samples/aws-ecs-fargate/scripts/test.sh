#!/bin/bash
# Builds the container image, runs the batch in it with data/orders.txt and an
# empty PostgreSQL database, and compares the output with tests/expected/. Needs
# only Docker.
#
#   HAGANE_COBOL_IMAGE   the compiler image to use (default: see Dockerfile)
#
# In a migration, put the output of the current system in tests/expected/.
set -euo pipefail
cd "$(dirname "$0")/.."

image=order-batch:test
# The version of the database in infra/
postgres=public.ecr.aws/docker/library/postgres:16-alpine

# Public registries limit the downloads from an address, which the machines of
# a CI/CD service share: wait and try again
pull() {
  local delay
  for delay in 15 30 60; do
    if docker pull --quiet --platform linux/amd64 "$1"; then return; fi
    echo "Trying again in $delay seconds"
    sleep "$delay"
  done
  docker pull --quiet --platform linux/amd64 "$1"
}
pull "$(sed -n 's/^FROM \(public[^ ]*\).*/\1/p' Dockerfile)"
pull "$postgres"

docker build --platform linux/amd64 -t "$image" \
  ${HAGANE_COBOL_IMAGE:+--build-arg "HAGANE_COBOL_IMAGE=$HAGANE_COBOL_IMAGE"} .

actual="$(mktemp -d)"
network="order-batch-test-$$"
cleanup() {
  docker rm -f "$network-db" "$network-job" > /dev/null 2>&1 || true
  docker network rm "$network" > /dev/null 2>&1 || true
  rm -rf "$actual"
}
trap cleanup EXIT

docker network create "$network" > /dev/null
# The batch waits until it has started.
docker run -d --platform linux/amd64 --name "$network-db" --network "$network" --network-alias db \
  -e POSTGRES_DB=orders -e POSTGRES_PASSWORD=test \
  "$postgres" > /dev/null

job=(--platform linux/amd64 --network "$network"
  -e INPUT_FILE=/tmp/orders.txt -e OUTPUT_DIR=/tmp -e ORDER_DATE=2000-01-01
  -e OCDB_DB_NAME=orders@db:5432 -e OCDB_DB_USER=postgres -e OCDB_DB_PASS=test)

docker create --name "$network-job" "${job[@]}" "$image" > /dev/null
docker cp data/orders.txt "$network-job:/tmp/orders.txt"
# The second run must replace the orders of the first one
for run in first second; do
  docker start --attach "$network-job"
  docker cp "$network-job:/tmp/report.txt" "$actual/"
  docker cp "$network-job:/tmp/rejects.txt" "$actual/"
  diff -r tests/expected "$actual"
  echo "OK: the output of the $run run is the same as tests/expected/"
done

# expect_failure NAME PATTERN [docker run options]: the job must fail, and say why
expect_failure() {
  local name="$1" pattern="$2" output
  shift 2
  if output="$(docker run --rm "${job[@]}" -e INPUT_FILE=/dev/null "$@" "$image" 2>&1)"; then
    echo "$output"
    echo "The job succeeded in spite of: $name" >&2
    exit 1
  fi
  if ! grep -q "$pattern" <<< "$output"; then
    echo "$output"
    echo "The job failed for another reason than: $name" >&2
    exit 1
  fi
  echo "OK: the job fails after $name"
}
expect_failure "a date that does not exist" "SQLSTATE 22008" -e ORDER_DATE=2000-02-30
expect_failure "a crash of the program" "Invalid maximum heap size" \
  -e JAVA_TOOL_OPTIONS=-Xmxinvalid

# A failure in the middle must undo the whole run: here, the database refuses
# the third order, and the orders of the runs above must still be there
sql() {
  docker exec "$network-db" psql -U postgres -d orders -qtA -c "$1"
}
before="$(sql "SELECT * FROM orders ORDER BY order_id")"
sql "ALTER TABLE orders ADD CHECK (order_id <> 3) NOT VALID"
rc=0
docker start --attach "$network-job" || rc=$?
if [ "$rc" != 12 ] || [ "$(wc -l <<< "$before")" != 9 ] \
  || [ "$(sql "SELECT * FROM orders ORDER BY order_id")" != "$before" ]; then
  echo "The failed run (return code $rc) changed the database" >&2
  exit 1
fi
echo "OK: a run that fails in the middle leaves the database as it was"
