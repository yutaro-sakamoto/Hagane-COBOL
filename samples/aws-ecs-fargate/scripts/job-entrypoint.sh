#!/bin/bash
# Runs the order batch in the container. This script is what the JCL was:
# it connects the files of the COBOL programs to real files, runs the main
# program and decides from its return code whether the job succeeded.
#
#   INPUT_FILE    the order file: s3://bucket/key or a path
#   OUTPUT_DIR    where the report and the rejected orders go: s3://bucket/prefix
#                 or a directory
#   ORDER_DATE    the date of the orders (yyyy-mm-dd; a time after it is ignored).
#                 A second run for the same date replaces the first one
#   OCDB_DB_NAME, OCDB_DB_USER, OCDB_DB_PASS
#                 the PostgreSQL database (name@host:port), its user and password
#   JOB_OK_RCS    the return codes that count as success (default: "0 4").
#                 1 is what a runtime error ends with (an abend), so it is a
#                 failure although it is lower than 4
set -euo pipefail
: "${INPUT_FILE:?}" "${OUTPUT_DIR:?}" "${ORDER_DATE:?}" "${OCDB_DB_NAME:?}"
export ORDER_DATE="${ORDER_DATE:0:10}"

copy() {
  if [[ "$1$2" == *s3://* ]]; then
    aws s3 cp --only-show-errors "$1" "$2"
  else
    cp "$1" "$2"
  fi
}

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
copy "$INPUT_FILE" "$work/orders.txt"

# //ORDERS DD DSN=... becomes the environment variable DD_ORDERS
export DD_ORDERS="$work/orders.txt"
export DD_REJECTS="$work/rejects.txt"
export DD_REPORT="$work/report.txt"

rc=0
java -cp /app/libcobj.jar:/app/order-batch.jar ORDERJOB || rc=$?
echo "RETURN-CODE $rc"
case " ${JOB_OK_RCS:-0 4} " in
  *" $rc "*) ;;
  *) exit "$((rc == 0 ? 1 : rc))" ;;
esac

copy "$DD_REPORT" "${OUTPUT_DIR%/}/report.txt"
copy "$DD_REJECTS" "${OUTPUT_DIR%/}/rejects.txt"
