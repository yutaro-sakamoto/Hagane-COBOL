#!/bin/bash
# Runs a COBOL batch with embedded SQL and OpenTelemetry tracing, and shows how to
# see the trace in Jaeger, a trace viewer that this script starts on port 16686.
# It also starts a PostgreSQL server for the batch.
#
#   ./run.sh                 run the batch
#   ./run.sh --missing-file  run it without its input file, to see a failure
#   ./run.sh --all-files     also record every READ and WRITE
#   ./run.sh --bad-date      run it for a day that does not exist, to see an SQL error
#   ./run.sh --stop          stop Jaeger and PostgreSQL
#
# The programs are in ../../aws-ecs-fargate/cobol: change them and run again.
set -euo pipefail

agent_version=2.34.0
agent_sha256=da44154cea128257779c8a782b9651fd7c0c6aa177cd3810f9a867ac8509555d
jaeger_version=2.23.0
case "$(uname -m)" in
  x86_64)
    jaeger_arch=amd64
    jaeger_sha256=4b7bd152ed31d2205e4e73b873d289c61cd3fabaecc86443070143448d40b753
    ;;
  aarch64)
    jaeger_arch=arm64
    jaeger_sha256=cae0446021462a6da5e1dc2663d047450cb5974e4e398886d2adcaca05d26ab7
    ;;
  *)
    echo "There is no Jaeger for $(uname -m)" >&2
    exit 1
    ;;
esac

here="$(cd "$(dirname "$0")" && pwd)"
sample="$here/../../aws-ecs-fargate"
tools="${XDG_CACHE_HOME:-$HOME/.cache}/hagane-cobol-telemetry"
agent="$tools/opentelemetry-javaagent-$agent_version.jar"
jaeger="$tools/jaeger-$jaeger_version-linux-$jaeger_arch/jaeger"
build="$here/build"
input="$sample/data/orders.txt"
file_trace=open-close
order_date=2000-01-01
pgdata=/var/lib/pgsql/telemetry

# The server refuses to run as root
as_postgres() {
  (cd / && runuser -u postgres -- "$@")
}

while [ $# -gt 0 ]; do
  case "$1" in
    --missing-file) input="$build/no-such-file.txt" ;;
    --bad-date) order_date=2000-02-30 ;;
    --all-files) file_trace=all ;;
    --stop)
      if [ -f "$tools/jaeger.pid" ] && kill "$(cat "$tools/jaeger.pid")" 2> /dev/null; then
        echo "Stopped Jaeger"
      fi
      rm -f "$tools/jaeger.pid"
      if as_postgres pg_ctl -D "$pgdata" stop > /dev/null 2>&1; then
        echo "Stopped PostgreSQL"
      fi
      exit 0
      ;;
    *)
      sed -n '2,/^[^#]/s/^# \{0,1\}//p' "$0"
      exit 2
      ;;
  esac
  shift
done

libcobj="$(tr ':' '\n' <<< "${CLASSPATH:-}" | grep '/libcobj\.jar$' | head -n 1 || true)"
if [ -z "$libcobj" ]; then
  echo "libcobj.jar is not in CLASSPATH" >&2
  exit 1
fi
if ! jar tf "$libcobj" | grep -q /telemetry/CobolTelemetry.class; then
  echo "This version of Hagane COBOL cannot record traces: a version newer than 3.1.0 is needed." >&2
  echo "If there is one, rebuild the container (Codespaces: Full Rebuild Container)." >&2
  exit 3
fi

if ! command -v initdb > /dev/null; then
  echo "There is no PostgreSQL: rebuild the container (Codespaces: Full Rebuild Container)." >&2
  exit 1
fi

# download URL SHA256 FILE
download() {
  echo "Downloading $1"
  curl -fsSL --retry 3 -o "$3.part" "$1"
  echo "$2  $3.part" | sha256sum --check --quiet
  mv "$3.part" "$3"
}

mkdir -p "$tools" "$build"
if [ ! -f "$agent" ]; then
  download "https://github.com/open-telemetry/opentelemetry-java-instrumentation/releases/download/v$agent_version/opentelemetry-javaagent.jar" \
    "$agent_sha256" "$agent"
fi
if [ ! -x "$jaeger" ]; then
  archive="$tools/jaeger.tar.gz"
  download "https://github.com/jaegertracing/jaeger/releases/download/v$jaeger_version/jaeger-$jaeger_version-linux-$jaeger_arch.tar.gz" \
    "$jaeger_sha256" "$archive"
  tar -xzf "$archive" -C "$tools"
  rm "$archive"
fi

if ! curl -fs -o /dev/null http://localhost:16686/; then
  echo "Starting Jaeger"
  nohup "$jaeger" > "$tools/jaeger.log" 2>&1 &
  echo $! > "$tools/jaeger.pid"
  if ! curl -fs -o /dev/null --retry 30 --retry-delay 1 --retry-all-errors http://localhost:16686/; then
    echo "Jaeger did not start: see $tools/jaeger.log" >&2
    exit 1
  fi
fi

if ! as_postgres pg_ctl -D "$pgdata" status > /dev/null 2>&1; then
  echo "Starting PostgreSQL"
  if ! as_postgres test -f "$pgdata/PG_VERSION"; then
    as_postgres initdb -D "$pgdata" -U batch -E UTF8 --locale=C.UTF-8 --auth=trust > "$tools/initdb.log"
  fi
  # Only for programs in this container, so it needs no password
  as_postgres pg_ctl -D "$pgdata" -w -l "$pgdata/server.log" \
    -o "-c listen_addresses=127.0.0.1 -p 5432 -k /tmp" start > /dev/null
fi

echo "Compiling the COBOL programs"
(cd "$sample/cobol" && cobj -I copy -j "$build" -o "$build" ./*.cbl)

echo "Running ORDERJOB"
echo "----------------------------------------"
started="$(date -u +%FT%TZ)"
rc=0
ORDER_DATE="$order_date" OCDB_DB_NAME=postgres@localhost:5432 OCDB_DB_USER=batch \
  DD_ORDERS="$input" \
  DD_REJECTS="$build/rejects.txt" DD_REPORT="$build/report.txt" \
  COB_OTEL_ENABLED=Y COB_OTEL_FILE_TRACE="$file_trace" \
  OTEL_SERVICE_NAME=order-batch \
  OTEL_METRICS_EXPORTER=none OTEL_LOGS_EXPORTER=none \
  OTEL_JAVAAGENT_LOGGING=none \
  java -Xshare:off -javaagent:"$agent" -cp "$build:$libcobj" ORDERJOB || rc=$?
echo "----------------------------------------"
echo "Return code: $rc"

# Ask Jaeger for the trace of this run
trace_id=
for _ in 1 2 3 4 5; do
  trace_id="$(curl -fsG http://localhost:16686/api/v3/traces \
    --data-urlencode query.service_name=order-batch \
    --data-urlencode "query.start_time_min=$started" \
    --data-urlencode "query.start_time_max=$(date -u -d '+1 minute' +%FT%TZ)" \
    | grep -o '"traceId":"[0-9a-f]*"' | head -n 1 | cut -d '"' -f 4 || true)"
  [ -z "$trace_id" ] || break
  sleep 1
done
if [ -z "$trace_id" ]; then
  echo "The trace did not reach Jaeger: see $tools/jaeger.log" >&2
  exit 1
fi
if [ -n "${CODESPACE_NAME:-}" ]; then
  url="https://$CODESPACE_NAME-16686.${GITHUB_CODESPACES_PORT_FORWARDING_DOMAIN:-app.github.dev}"
else
  url="http://localhost:16686"
fi
echo "Open the trace: $url/trace/$trace_id"
