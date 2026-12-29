#!/bin/bash
#
# run-tests.sh: run several test suites of Hagane COBOL on Windows (Git Bash),
# a few at a time, and report which ones failed. The Windows CI runs each
# group of its tests with this script in one job.
#
# Usage: win/run-tests.sh [-P N] [-j N] [-t SECONDS] [-s SECONDS] [-r N] ITEM...
#
#   -P N   number of items that run at the same time (default: 4)
#   -j N   value passed to -j of each autotest suite (default: 1). With -j
#          2 or more, autotest hands out the tests through a FIFO, where
#          the MSYS runtime may die and the suite hang (see below), and runs
#          each test in a process group of its own, which the time limit
#          does not kill: what is left of a hung run may then stay
#   -t S   time limit of each item in seconds (default: 900). An item that
#          hangs fails instead of holding up the whole run
#   -s S   an item whose output has a fatal error of the MSYS runtime and has
#          not grown for S seconds is stopped as hung (default: 120)
#   -r N   times an item that hung on a fatal error of the MSYS runtime is
#          run again (default: 1)
#
#   The MSYS runtime of Git Bash at times dies with "*** fatal error - WFMO
#   failed, Win32 error 6" (or WFSO) in an sh of a parallel autotest run. The
#   test of that sh never ends, so the suite waits for it until it is
#   stopped. Such an item is stopped as soon as it is seen to hang (or at
#   the time limit) and run again; its result is that of the last run. A
#   retry is reported as RETRY, in GitHub Actions also as a warning, and
#   counted in the summary. An item is not run again when a test of it
#   failed before it hung, nor when it timed out without the fatal error.
#
#   Each item runs in a process group of its own. An item stopped at the
#   time limit or as hung gets TERM, and what is left of its group is
#   killed RUN_TESTS_KILL_AFTER seconds later (default: 30).
#
#   ITEM is one of
#     SUITE           an autotest suite in tests/ (run, misc, esql-basic, ...)
#     nist:MODULE     a NIST COBOL85 module in tests/cobol85/ (nist:NC, ...)
#     SUITE@K/N       part K of N of an autotest suite: its tests split by
#                     number into N parts (run@1/2 run@2/2). Each part runs in
#                     tests/SUITE.pK/, which has links to (in Git Bash, copies
#                     of) the files of tests/, as some tests refer to
#                     ../../SUITE.src/. Not for the ESQL suites
#     A+B+...         several items run one after another in the same slot
#
#   An ESQL suite (esql-*) creates a database of its own (esql-basic ->
#   t_basic) and runs against it, so the ESQL suites can run at the same time.
#   It needs the server of win/start-test-postgresql.ps1 running and the
#   PostgreSQL client tools: PG_BIN, PGBIN, PATH or C:/Program Files/PostgreSQL.
#
#   Items start in the order given, so put the long ones first. An item given
#   twice, or an empty one (as in a++b), is an error.
#
# Before running it, install Hagane COBOL (win/make-install.ps1), put the
# generated test scripts, atconfig and atlocal in tests/ and set CLASSPATH,
# as .github/workflows/windows-test.yml does. The script puts the installed
# bin directory (COB4J_INSTALL_DIR, default C:/hagane-cobol) at the front
# of PATH, because the NIST tests run cobj from PATH.
#
# A slot that runs several items reports each failed item on its own line.
#
# The output of each item goes to tests/win-logs/<item>.log. In GitHub
# Actions the logs of the failed items are also printed in collapsible groups.

set -u

SELF=$(cd "$(dirname "$0")" && pwd)/$(basename "$0")
TOP=$(cd "$(dirname "$0")/.." && pwd)

# run_item ITEM AUTOTEST_JOBS
run_item() {
  case $1 in
  nist:*)
    (
      cd "$TOP/tests/cobol85/${1#nist:}" || exit 1
      sh ../report.sh || exit 1
      cat report.txt
      grep "Successfully executed:" report.txt | grep -q "100.00%"
    )
    ;;
  esql-*)
    # Each ESQL suite gets a database of its own (see esql_db_name), so that
    # the suites can run at the same time without their tables colliding.
    # tests/embed_db_info.sh substitutes ESQL_TEST_DB_NAME for DB_NAME.
    local db
    db=$(esql_db_name "$1")
    "$PG_BIN/dropdb" -h localhost -p "$DB_PORT" -U "$DB_USER" --if-exists "$db" &&
      "$PG_BIN/createdb" -h localhost -p "$DB_PORT" -U "$DB_USER" "$db" || {
      echo "could not create the database $db"
      return 1
    }
    echo "database: $db"
    (cd "$TOP/tests" && ESQL_TEST_DB_NAME=$db "./$1" -j"$2")
    ;;
  *@*)
    run_part "${1%@*}" "${1#*@}" "$2"
    ;;
  *)
    (cd "$TOP/tests" && "./$1" -j"$2")
    ;;
  esac
}

# run_part SUITE K/N AUTOTEST_JOBS: the tests of part K of N, by number, in
# tests/SUITE.pK/ (-C), so that the parts of a suite do not share SUITE.dir
# and SUITE.log. The same as the split suites of test-all.
run_part() {
  local suite=$1 k=${2%/*} n=${2#*/} total from to dir f
  cd "$TOP/tests" || return 1
  total=$("./$suite" -l | grep -cE '^ *[0-9]+: ')
  [ "$total" -gt 0 ] || {
    echo "no tests listed by ./$suite -l"
    return 1
  }
  from=$(((k - 1) * total / n + 1))
  to=$((k * total / n))
  if [ "$from" -gt "$to" ]; then
    echo "no tests in part $k of $n ($total tests)"
    return 0
  fi
  dir=$suite.p$k
  rm -rf "$dir"
  mkdir "$dir" || return 1
  for f in *; do
    # not the results of the suites (some may be running) nor the NIST tests
    case $f in *.dir | *.log | *.p[0-9]* | win-logs | cobol85) continue ;; esac
    ln -s "$PWD/$f" "$dir/$f" || return 1
  done
  echo "tests $from-$to of $total"
  "./$suite" -C "$dir" -j"$3" "$from-$to"
}

# The database of an ESQL suite. The tests put "DB@HOST:PORT" in a PIC X(30),
# so the name is kept short (esql-cobol-data -> t_cobol_da). The same names as
# test-all uses on Linux, where TEST_ALL_DB_NAME plays the part of
# ESQL_TEST_DB_NAME.
esql_db_name() {
  echo "t_$(echo "${1#esql-}" | tr '-' '_' | cut -c1-8)"
}

# The PostgreSQL client tools. An explicit PG_BIN is an instruction, not a
# guess (as -PgBin of start-test-postgresql.ps1): a wrong one is an error.
# Otherwise PGBIN (set on the GitHub Actions Windows runners), then PATH, then
# the newest C:/Program Files/PostgreSQL/<N>/bin.
find_pg_bin() {
  local d
  if [ -n "${PG_BIN:-}" ]; then
    d=$PG_BIN
    command -v cygpath > /dev/null && d=$(cygpath -u "$d")
    [ -x "$d/createdb" ] || [ -x "$d/createdb.exe" ] || return 1
    echo "$d"
    return 0
  fi
  if [ -n "${PGBIN:-}" ]; then
    d=$PGBIN
    command -v cygpath > /dev/null && d=$(cygpath -u "$d")
    if [ -x "$d/createdb" ] || [ -x "$d/createdb.exe" ]; then
      echo "$d"
      return 0
    fi
  fi
  if command -v createdb > /dev/null; then
    dirname "$(command -v createdb)"
    return 0
  fi
  while IFS= read -r d; do
    case ${d%/bin} in */[0-9] | */[0-9][0-9] | */[0-9][0-9][0-9]) ;; *) continue ;; esac
    if [ -x "$d/createdb.exe" ]; then
      echo "$d"
      return 0
    fi
  done < <(printf '%s\n' "/c/Program Files/PostgreSQL"/*/bin | sort -V -r)
  return 1
}

# The script runs itself as "__item ITEM JOBS" in a process group of its
# own (see run_once)
if [ "${1:-}" = __item ]; then
  # On TERM, wait for the processes of the item instead of leaving them
  # behind: run_once kills them KILL_AFTER seconds later if they stay
  trap : TERM
  run_item "$2" "$3"
  exit $?
fi

PARALLEL=4
AT_JOBS=1
ITEM_TIMEOUT=900
STALL=120
RETRIES=1
while getopts P:j:t:s:r: opt; do
  case $opt in
  P) PARALLEL=$OPTARG ;;
  j) AT_JOBS=$OPTARG ;;
  t) ITEM_TIMEOUT=$OPTARG ;;
  s) STALL=$OPTARG ;;
  r) RETRIES=$OPTARG ;;
  *) exit 2 ;;
  esac
done
for v in "-P $PARALLEL" "-j $AT_JOBS" "-t $ITEM_TIMEOUT" "-s $STALL" "-r $RETRIES" \
  "RUN_TESTS_KILL_AFTER ${RUN_TESTS_KILL_AFTER:-30}"; do
  case $v in
  -r*) [[ ${v#* } =~ ^[0-9]+$ ]] ;;
  *) [[ ${v#* } =~ ^[1-9][0-9]*$ ]] ;;
  esac || {
    echo "${v%% *} needs a number: ${v#* }" >&2
    exit 2
  }
done
shift $((OPTIND - 1))
if [ $# -eq 0 ]; then
  sed -n '3,/^$/p' "$0" | sed -e 's/^# \{0,1\}//'
  exit 2
fi

stamp() { date +%H:%M:%S; }
log_of() { echo "$LOGDIR/$(echo "$1" | sed 'y|:+@/|_-_-|').log"; }

# Each slot writes its result to the file named after it, so two slots with
# the same log name would overwrite each other's result: a failure could be
# reported as a pass. Reject them, and items given twice.
LOGDIR=$TOP/tests/win-logs
seen=" "
for slot in "$@"; do
  # An empty item would run nothing and pass
  case $slot in
  "" | +* | *+ | *++*)
    echo "empty item in: '$slot'" >&2
    exit 2
    ;;
  esac
  IFS=+ read -r -a parts <<< "$slot"
  for key in "log:$(echo "$slot" | sed 'y|:+@/|_-_-|')" "${parts[@]}"; do
    case $seen in
    *" $key "*)
      echo "given twice: ${key#log:}" >&2
      exit 2
      ;;
    esac
    seen="$seen$key "
  done
done

# The parts of a suite (SUITE@K/N): a valid K/N, the same N for all parts of
# a suite, and not the whole suite as well, which would run its tests twice
parts_of=" "
for slot in "$@"; do
  IFS=+ read -r -a parts <<< "$slot"
  for item in "${parts[@]}"; do
    case $item in
    *@*)
      suite=${item%@*}
      if [ -z "$suite" ]; then
        echo "$item: the part needs the name of a suite" >&2
        exit 2
      fi
      if ! [[ ${item#*@} =~ ^([1-9][0-9]*)/([1-9][0-9]*)$ ]] ||
        [ "${BASH_REMATCH[1]}" -gt "${BASH_REMATCH[2]}" ]; then
        echo "$item: the part needs K/N with 1 <= K <= N" >&2
        exit 2
      fi
      case $suite in nist:* | esql-* | *@*)
        echo "$item: only the autotest suites other than ESQL can be split" >&2
        exit 2
        ;;
      esac
      case $parts_of in
      *" $suite@${BASH_REMATCH[2]} "*) ;;
      *" $suite@"*)
        echo "$item: the parts of $suite are given with different N" >&2
        exit 2
        ;;
      *) parts_of="$parts_of$suite@${BASH_REMATCH[2]} " ;;
      esac
      given_parts="${given_parts:- }$item "
      ;;
    esac
  done
done
# Leaving out a part is allowed (to rerun one part by hand), but its tests
# do not run, so say so
for sn in $parts_of; do
  for ((k = 1; k <= ${sn#*@}; k++)); do
    case $given_parts in *" ${sn%@*}@$k/${sn#*@} "*) ;; *)
      echo "warning: ${sn%@*}@$k/${sn#*@} is not given; its tests do not run" >&2
      ;;
    esac
  done
done
for slot in "$@"; do
  IFS=+ read -r -a parts <<< "$slot"
  for item in "${parts[@]}"; do
    case $parts_of in
    *" $item@"*)
      echo "$item is given both whole and in parts" >&2
      exit 2
      ;;
    esac
  done
done

# The ESQL suites create their databases on the server that
# win/start-test-postgresql.ps1 started, with the port and user of
# tests/embed_db_info.sh. Two suites with the same database name would drop
# each other's tables, so that is rejected like an item given twice.
esql=0
for slot in "$@"; do
  IFS=+ read -r -a parts <<< "$slot"
  for item in "${parts[@]}"; do
    case $item in
    esql-*)
      esql=1
      key="db:$(esql_db_name "$item")"
      case $seen in
      *" $key "*)
        echo "two ESQL suites would use the database ${key#db:}" >&2
        exit 2
        ;;
      esac
      seen="$seen$key "
      ;;
    esac
  done
done
if [ $esql -eq 1 ]; then
  # Without the override every suite would connect to the same DB_NAME and
  # the suites running at the same time would take each other's tables
  if ! grep -q ESQL_TEST_DB_NAME "$TOP/tests/embed_db_info.sh" 2> /dev/null; then
    echo "tests/embed_db_info.sh does not read ESQL_TEST_DB_NAME: copy" \
      ".github/workflows/db-settings/embed_db_info_windows.sh over it" >&2
    exit 2
  fi
  given=${PG_BIN:-}
  PG_BIN=$(find_pg_bin) || {
    echo "PostgreSQL client tools (createdb) not found${given:+ in PG_BIN=$given}; set PG_BIN" >&2
    exit 2
  }
  db_setting() {
    sed -n "s/^$1=\([^[:space:]]*\).*/\1/p" "$TOP/tests/embed_db_info.sh" 2> /dev/null | tail -n 1
  }
  DB_PORT=$(db_setting DB_PORT)
  DB_USER=$(db_setting DB_USER)
  export PG_BIN DB_PORT="${DB_PORT:-55432}" DB_USER="${DB_USER:-main_user}"
fi

rm -rf "$LOGDIR"
mkdir -p "$LOGDIR"

# Programs built on Windows print CRLF; the expected outputs use LF
mkdir -p "$LOGDIR/diff-wrapper"
printf '%s\n' '#!/bin/bash' 'exec /usr/bin/diff --strip-trailing-cr "$@"' \
  > "$LOGDIR/diff-wrapper/diff"
chmod +x "$LOGDIR/diff-wrapper/diff"
# tests/cobol85/report.sh runs cobj from PATH (autotest uses COBJ in atlocal).
# Put the installed one first, so that no other cobj on PATH is tested instead.
INSTALL_DIR=${COB4J_INSTALL_DIR:-C:/hagane-cobol}
if [ -d "$INSTALL_DIR/bin" ]; then
  PATH="$(cd "$INSTALL_DIR/bin" && pwd):$PATH"
  [ -d "$INSTALL_DIR/config" ] && PATH="$(cd "$INSTALL_DIR/config" && pwd):$PATH"
fi
export PATH="$LOGDIR/diff-wrapper:$PATH"

# The fatal error of the MSYS runtime after which a parallel autotest run
# hangs (see the top of this file)
MSYS_FATAL='\*\*\* fatal error\( in forked process\)\{0,1\} - '
# What autotest prints for a failed test (an extended regular expression)
AT_FAILED=' FAILED \(|UNEXPECTED PASS'
# Seconds from the TERM to an item until what is left of it is killed
KILL_AFTER=${RUN_TESTS_KILL_AFTER:-30}

# run_once ITEM LOG: runs ITEM under the time limit, its output appended to
# LOG. Stops it when its output since the start has the fatal error of the
# MSYS runtime and has not grown for $STALL seconds. Returns the exit code of
# the item, 124 if it timed out. Sets RUN_HUNG to 1 if it was stopped as
# hung (0 otherwise), and RUN_OUTPUT_FROM to where the output of the item
# starts in LOG.
run_once() {
  local item=$1 log=$2 pid size last=-1 start=$SECONDS quiet=$SECONDS i rc
  local status=$2.status
  RUN_HUNG=0
  RUN_OUTPUT_FROM=$(($(wc -c < "$log") + 1))
  rm -f "$status"
  # The item runs in a process group of its own (set -m). The leader of the
  # group writes the exit status of the item and then waits to be killed:
  # killing the group while its leader is alive cannot hit another item
  # that got the same process id, and kills whatever the item left behind.
  # The time limit is kept here rather than with timeout, whose
  # implementations differ in what they kill (the one of uutils on Ubuntu
  # 26.04 kills only its child, GNU timeout makes a group of its own).
  # The leader does not keep the output of the script open, and waits for
  # a bounded time, so that it cannot keep the CI step alive if the script
  # dies before it.
  set -m
  (
    trap : TERM
    bash "$SELF" __item "$item" "$AT_JOBS" >> "$log" 2>&1
    echo $? > "$status"
    sleep $((ITEM_TIMEOUT + KILL_AFTER + 60))
  ) < /dev/null > /dev/null 2>&1 &
  pid=$!
  set +m
  while [ ! -s "$status" ] && kill -0 "$pid" 2> /dev/null; do
    sleep 1
    [ -s "$status" ] && break
    size=$(wc -c < "$log")
    if [ "$size" != "$last" ]; then
      last=$size
      quiet=$SECONDS
    fi
    if [ $((SECONDS - start)) -ge "$ITEM_TIMEOUT" ]; then
      # The item may have ended since the check above
      [ -s "$status" ] && break
    elif [ $((SECONDS - quiet)) -ge "$STALL" ] &&
      tail -c +"$RUN_OUTPUT_FROM" "$log" | grep -q "$MSYS_FATAL"; then
      RUN_HUNG=1
    else
      continue
    fi
    # TERM first, so that the item can clean up; what is still there is
    # killed with the group KILL_AFTER seconds later
    kill -TERM -- -"$pid" 2> /dev/null
    for ((i = 0; i < KILL_AFTER; i++)); do
      [ -s "$status" ] && break
      sleep 1
    done
    [ $RUN_HUNG -eq 1 ] || rm -f "$status"
    break
  done
  # The leader is still there (it waits to be killed): kill the group with
  # whatever the item left behind
  kill -KILL -- -"$pid" 2> /dev/null || kill -KILL "$pid" 2> /dev/null
  wait "$pid" 2> /dev/null
  rc=$(cat "$status" 2> /dev/null)
  rm -f "$status"
  # No status: the time limit, or the leader died before the item ended
  [ -n "$rc" ] || rc=124
  [ $RUN_HUNG -eq 1 ] && [ $rc -eq 0 ] && return 1
  return $rc
}

# Runs the items of one slot one after another. Writes the exit code of the
# slot to <log>.rc.
run_slot() {
  local slot=$1 log rc=0 item start item_rc tries why again
  log=$(log_of "$slot")
  start=$SECONDS
  IFS=+ read -r -a items <<< "$slot"
  for item in "${items[@]}"; do
    tries=0
    while :; do
      echo "=== $item" >> "$log"
      run_once "$item" "$log"
      item_rc=$?
      if [ $RUN_HUNG -eq 1 ]; then
        why="hung after a fatal error of the MSYS runtime"
      elif [ $item_rc -eq 124 ]; then
        why="timed out after ${ITEM_TIMEOUT}s"
      else
        break
      fi
      echo "=== $item $why" >> "$log"
      # Run again only what hung on the fatal error, and only if no test of
      # it failed: a failure must not be hidden by a pass of the next run
      again=1
      if tail -c +"$RUN_OUTPUT_FROM" "$log" | grep -qE "$AT_FAILED"; then
        again=0
        echo "=== $item is not run again: a test of it failed" >> "$log"
      elif [ $RUN_HUNG -eq 0 ] && ! tail -c +"$RUN_OUTPUT_FROM" "$log" | grep -q "$MSYS_FATAL"; then
        again=0
      fi
      [ $again -eq 1 ] && [ $tries -lt "$RETRIES" ] || {
        if [ $RUN_HUNG -eq 0 ]; then
          echo "[$(stamp)] TIMEOUT $item (${ITEM_TIMEOUT}s)"
        else
          echo "[$(stamp)] HUNG  $item"
        fi
        break
      }
      tries=$((tries + 1))
      echo "$item" >> "$LOGDIR/retried"
      echo "[$(stamp)] RETRY $item ($why)"
      if [ "${GITHUB_ACTIONS:-}" = true ]; then
        echo "::warning title=windows-test::$item $why; running it again"
      fi
    done
    if [ $item_rc -ne 0 ]; then
      rc=1
      [ "$item" = "$slot" ] || echo "[$(stamp)] FAIL  $item (in $slot)"
    fi
  done
  echo "$rc" > "$log.rc"
  if [ $rc -eq 0 ]; then
    echo "[$(stamp)] PASS  $slot ($((SECONDS - start))s)"
  else
    echo "[$(stamp)] FAIL  $slot ($((SECONDS - start))s) log: $log"
  fi
}

running=0
for slot in "$@"; do
  if [ $running -ge "$PARALLEL" ]; then
    wait -n
    running=$((running - 1))
  fi
  echo "[$(stamp)] START $slot"
  run_slot "$slot" &
  running=$((running + 1))
done
wait

failed=()
for slot in "$@"; do
  [ "$(cat "$(log_of "$slot").rc" 2> /dev/null)" = 0 ] || failed+=("$slot")
done

echo
retried=$(cat "$LOGDIR/retried" 2> /dev/null | wc -l)
echo "pass: $(($# - ${#failed[@]}))  fail: ${#failed[@]}  retried: $((retried))  (total ${SECONDS}s)"
for slot in "${failed[@]}"; do
  echo "  FAIL  $slot  $(log_of "$slot")"
  if [ "${GITHUB_ACTIONS:-}" = true ]; then
    echo "::group::log of $slot"
    # A line starting with :: would be read as a workflow command
    tail -n 500 "$(log_of "$slot")" | sed 's/^::/ ::/'
    echo "::endgroup::"
    echo "::error title=windows-test::$slot failed"
  fi
done
[ ${#failed[@]} -eq 0 ]
