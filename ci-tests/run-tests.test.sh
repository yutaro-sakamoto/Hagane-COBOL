#!/bin/bash
#
# Tests of win/run-tests.sh. They run the real script in a fake source tree
# whose test suites and NIST report.sh are small scripts, so they work both on
# Linux and in Git Bash on Windows.
#
# Usage: ci-tests/run-tests.test.sh   (T_FILTER='w_nist*' to run some tests)

# shellcheck source=ci-tests/lib.sh
. "$(dirname "$0")/lib.sh"

# Creates a fake tree in $T_TMP/tree with a copy of win/run-tests.sh
make_tree() {
  TREE=$T_TMP/tree
  mkdir -p "$TREE/win" "$TREE/tests/cobol85"
  cp "$REPO_ROOT/win/run-tests.sh" "$TREE/win/"
  export T_MARK=$T_TMP/mark
  mkdir -p "$T_MARK"
  : > "$T_MARK/events"
  # report.sh of the fake NIST modules: the module directory says what to do
  cat > "$TREE/tests/cobol85/report.sh" << 'EOF'
#!/bin/sh
echo "cobj: $(command -v cobj)" > cobj-path
if [ -f rc ] && [ "$(cat rc)" != 0 ]; then
  echo "report.sh failed"
  exit "$(cat rc)"
fi
if [ -f result ]; then
  printf 'Compile error: 0\nSuccessfully executed:   12 %s\n' "$(cat result)" > report.txt
else
  echo "no summary" > report.txt
fi
EOF
}

# mk_suite NAME RC SECONDS [extra shell commands]: an autotest suite stand-in
mk_suite() {
  cat > "$TREE/tests/$1" << EOF
#!/bin/bash
echo "\$(date +%s%N) start $1" >> "\$T_MARK/events"
echo "args: \$*"
echo "output of $1"
${4:-}
sleep $3
echo "\$(date +%s%N) end $1" >> "\$T_MARK/events"
exit $2
EOF
  chmod +x "$TREE/tests/$1"
}

# mk_nist MODULE RESULT [RC]
mk_nist() {
  mkdir -p "$TREE/tests/cobol85/$1"
  echo "$2" > "$TREE/tests/cobol85/$1/result"
  echo "${3:-0}" > "$TREE/tests/cobol85/$1/rc"
}

# run [ENV=VALUE...] -- ARGS...: runs the script, sets OUT and RC
run() {
  local envs=()
  while [ $# -gt 0 ] && [ "$1" != -- ]; do
    envs+=("$1")
    shift
  done
  shift
  OUT=$(env -u GITHUB_ACTIONS ${envs[@]+"${envs[@]}"} bash "$TREE/win/run-tests.sh" "$@" 2>&1)
  RC=$?
}

LOGS() { echo "$TREE/tests/win-logs"; }

w_usage_without_items() {
  make_tree
  run -- -P 2
  assert_eq "$RC" 2 "exit status"
  assert_contains "$OUT" "Usage: win/run-tests.sh"
}

w_duplicate_items() {
  make_tree
  mk_suite x 0 0
  mk_suite y 0 0
  local args
  for args in "x x" "x y+x" "nist:NC nist_NC"; do
    # shellcheck disable=SC2086
    run -- $args
    assert_eq "$RC" 2 "exit status for $args"
    assert_contains "$OUT" "given twice"
  done
  assert_eq "$(cat "$T_MARK/events")" "" "nothing runs"
}

w_unknown_option() {
  make_tree
  run -- -x a
  assert_eq "$RC" 2 "exit status"
}

w_all_pass() {
  make_tree
  mk_suite a 0 0
  mk_suite b 0 0
  run -- a b
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "PASS  a"
  assert_contains "$OUT" "PASS  b"
  assert_contains "$OUT" "pass: 2  fail: 0"
}

w_failure_is_reported_and_others_run() {
  make_tree
  mk_suite a 0 0
  mk_suite bad 1 0
  mk_suite c 0 0
  run -- bad a c
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "pass: 2  fail: 1"
  assert_contains "$OUT" "FAIL  bad  $(LOGS)/bad.log"
  assert_contains "$OUT" "PASS  c"
  assert_contains "$(cat "$(LOGS)/bad.log")" "output of bad"
}

w_every_failure_counts() {
  make_tree
  mk_suite a 1 0
  mk_suite b 2 0
  mk_suite c 0 0
  run -- a b c
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "pass: 1  fail: 2"
  assert_contains "$OUT" "FAIL  a  "
  assert_contains "$OUT" "FAIL  b  "
}

w_missing_suite_fails() {
  make_tree
  mk_suite a 0 0
  run -- a nosuch
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "FAIL  nosuch"
  assert_contains "$(cat "$(LOGS)/nosuch.log")" "nosuch"
}

w_autotest_jobs_option() {
  make_tree
  mk_suite a 0 0
  run -- -j 7 a
  assert_contains "$(cat "$(LOGS)/a.log")" "args: -j7"
  run -- a
  assert_contains "$(cat "$(LOGS)/a.log")" "args: -j1" "default -j"
}

w_suites_run_in_tests_dir() {
  make_tree
  mk_suite a 0 0 'echo "cwd: $(pwd)"'
  pushd "$T_TMP" > /dev/null || return
  run -- a
  popd > /dev/null || return
  assert_contains "$(cat "$(LOGS)/a.log")" "cwd: $TREE/tests"
}

w_parallel_limit() {
  make_tree
  local n
  for n in a b c d e; do mk_suite $n 0 1; done
  run -- -P 2 a b c d e
  assert_eq "$RC" 0 "exit status"
  assert_eq "$(max_concurrency "$T_MARK/events")" 2 "max concurrency with -P 2"
  : > "$T_MARK/events"
  run -- -P 5 a b c d e
  assert_eq "$(max_concurrency "$T_MARK/events")" 5 "max concurrency with -P 5"
  : > "$T_MARK/events"
  run -- -P 1 a b c
  assert_eq "$(max_concurrency "$T_MARK/events")" 1 "max concurrency with -P 1"
}

w_default_parallelism_is_4() {
  make_tree
  local n
  for n in a b c d e f; do mk_suite $n 0 1; done
  run -- a b c d e f
  assert_eq "$(max_concurrency "$T_MARK/events")" 4 "max concurrency"
}

w_start_order_follows_arguments() {
  make_tree
  local n
  for n in d b a c; do mk_suite $n 0 0; done
  run -- -P 1 d b a c
  assert_eq "$(start_order "$T_MARK/events")" "d b a c" "start order"
}

w_sequence_runs_in_order_in_one_slot() {
  make_tree
  mk_suite a 0 1
  mk_suite b 0 0
  mk_suite c 0 0
  mk_suite other 0 1
  run -- -P 2 a+b+c other
  assert_eq "$RC" 0 "exit status"
  ended_before "$T_MARK/events" a b || fail "b started before a ended"
  ended_before "$T_MARK/events" b c || fail "c started before b ended"
  assert_eq "$(max_concurrency "$T_MARK/events")" 2 "a+b+c uses one slot"
  local log
  log=$(cat "$(LOGS)/a-b-c.log")
  assert_eq "$(lines_matching "$log" '^(=== |output of )')" \
    "=== a output of a === b output of b === c output of c" "log of the sequence"
  assert_contains "$OUT" "PASS  a+b+c"
  assert_contains "$OUT" "pass: 2  fail: 0"
}

w_sequence_continues_after_a_failure() {
  make_tree
  mk_suite a 0 0
  mk_suite b 3 0
  mk_suite c 0 0
  run -- a+b+c
  assert_eq "$RC" 1 "exit status"
  assert_contains "$(start_order "$T_MARK/events")" "a b c" "all items ran"
  assert_contains "$OUT" "FAIL  b (in a+b+c)"
  assert_not_contains "$OUT" "FAIL  a (in"
  assert_not_contains "$OUT" "FAIL  c (in"
  assert_contains "$OUT" "FAIL  a+b+c"
  assert_contains "$OUT" "pass: 0  fail: 1"
}

w_single_item_has_no_in_line() {
  make_tree
  mk_suite bad 1 0
  run -- bad
  assert_not_contains "$OUT" "(in bad)"
}

w_nist_pass() {
  make_tree
  mk_nist NC "(100.00%)"
  run -- nist:NC
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "PASS  nist:NC"
  assert_contains "$(cat "$(LOGS)/nist_NC.log")" "Successfully executed:" "report.txt in the log"
}

w_nist_below_100_percent_fails() {
  make_tree
  mk_nist NC "(99.50%)"
  mk_nist SM "(100.00%)"
  run -- nist:NC nist:SM
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "FAIL  nist:NC"
  assert_contains "$OUT" "PASS  nist:SM"
}

w_nist_100_percent_elsewhere_does_not_pass() {
  make_tree
  mk_nist NC "(50.00%)"
  # 100.00% on another line must not count
  cat > "$TREE/tests/cobol85/report.sh" << 'EOF2'
#!/bin/sh
echo "Compile error: (100.00%)" > report.txt
echo "Successfully executed: 1 (50.00%)" >> report.txt
EOF2
  run -- nist:NC
  assert_eq "$RC" 1 "exit status"
}

w_nist_report_failure_fails() {
  make_tree
  mk_nist NC "(100.00%)" 1
  run -- nist:NC
  assert_eq "$RC" 1 "exit status"
  assert_contains "$(cat "$(LOGS)/nist_NC.log")" "report.sh failed"
}

w_nist_without_summary_fails() {
  make_tree
  mkdir -p "$TREE/tests/cobol85/NC"
  run -- nist:NC
  assert_eq "$RC" 1 "exit status"
}

w_nist_missing_module_fails() {
  make_tree
  run -- nist:XX
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "FAIL  nist:XX"
}

w_nist_finds_cobj_on_path() {
  make_tree
  mk_nist NC "(100.00%)"
  local inst=$T_TMP/inst
  mkdir -p "$inst/bin" "$inst/config"
  printf '#!/bin/sh\n' > "$inst/bin/cobj"
  chmod +x "$inst/bin/cobj"
  run "COB4J_INSTALL_DIR=$inst" -- nist:NC
  assert_eq "$RC" 0 "exit status"
  assert_contains "$(cat "$TREE/tests/cobol85/NC/cobj-path")" "$inst/bin/cobj"
}

w_missing_install_dir_is_ignored() {
  make_tree
  mk_suite a 0 0
  run "COB4J_INSTALL_DIR=$T_TMP/none" -- a
  assert_eq "$RC" 0 "exit status"
}

w_suites_and_nist_mixed() {
  make_tree
  mk_suite a 0 0
  mk_nist NC "(100.00%)"
  mk_nist SQ "(100.00%)"
  run -- nist:NC a+nist:SQ
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "pass: 2  fail: 0"
}

w_diff_ignores_trailing_cr() {
  make_tree
  printf 'a\r\nb\r\n' > "$TREE/tests/crlf.txt"
  printf 'a\nb\n' > "$TREE/tests/lf.txt"
  mk_suite a 0 0 'diff crlf.txt lf.txt || exit 9'
  run -- a
  assert_eq "$RC" 0 "exit status"
}

w_diff_still_finds_differences() {
  make_tree
  printf 'a\r\n' > "$TREE/tests/x.txt"
  printf 'b\n' > "$TREE/tests/y.txt"
  mk_suite a 0 0 'if diff x.txt y.txt > /dev/null; then exit 9; fi'
  run -- a
  assert_eq "$RC" 0 "exit status"
}

w_github_actions_groups() {
  make_tree
  mk_suite bad 1 0 'echo "::warning::from the test"'
  mk_suite good 0 0
  run GITHUB_ACTIONS=true -- bad good
  assert_contains "$OUT" "::group::log of bad"
  assert_contains "$OUT" "::endgroup::"
  assert_contains "$OUT" "::error title=windows-test::bad failed"
  assert_contains "$OUT" " ::warning::from the test" "escaped workflow command"
  assert_not_contains "$OUT" $'\n::warning::' "unescaped workflow command"
  assert_not_contains "$OUT" "log of good"
}

w_no_groups_outside_github_actions() {
  make_tree
  mk_suite bad 1 0
  run -- bad
  assert_not_contains "$OUT" "::group::"
}

w_log_directory_is_reset() {
  make_tree
  mk_suite a 0 0
  mkdir -p "$(LOGS)"
  echo stale > "$(LOGS)/old.log"
  run -- a
  assert_no_file "$(LOGS)/old.log" "stale log"
  assert_file "$(LOGS)/a.log"
}

w_item_timeout() {
  make_tree
  mk_suite hang 0 30
  mk_suite ok 0 0
  local start=$SECONDS
  run -- -t 2 hang ok
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "TIMEOUT hang (2s)"
  assert_contains "$OUT" "FAIL  hang"
  assert_contains "$OUT" "PASS  ok"
  assert_contains "$(cat "$(LOGS)/hang.log")" "=== hang timed out after 2s"
  [ $((SECONDS - start)) -lt 20 ] || fail "took $((SECONDS - start))s"
  sleep 1
  assert_not_contains "$(cat "$T_MARK/events")" "end hang" "the hung suite was stopped"
}

w_timeout_in_a_sequence_continues() {
  make_tree
  mk_suite hang 0 30
  mk_suite after 0 0
  run -- -t 2 hang+after
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "TIMEOUT hang (2s)"
  assert_contains "$OUT" "FAIL  hang (in hang+after)"
  assert_contains "$(start_order "$T_MARK/events")" "hang after" "the next item ran"
}

w_items_within_the_limit_pass() {
  make_tree
  mk_suite a 0 1
  mk_nist NC "(100.00%)"
  run -- -t 10 a nist:NC
  assert_eq "$RC" 0 "exit status"
  assert_not_contains "$OUT" "TIMEOUT"
}

# mk_flaky NAME HANG_RUNS HOW [SECONDS]: a suite whose first HANG_RUNS runs
# hang for SECONDS (default 30); the other runs pass. HOW is what the runs
# that hang do first:
#   fatal    print the fatal error of the MSYS runtime
#   quiet    nothing
#   busy     print the fatal error, then a line every half second
#   failed   print a failed test, then the fatal error
#   busyfail print a failed test, then as busy
#   xpass    print an unexpected pass, then the fatal error
#   forked   print the fatal error of a forked process
#   noterm   print the fatal error and ignore TERM
mk_flaky() {
  local fatal='echo "      0 [fifo_reader] sh 543 C:\\Program Files\\Git\\usr\\bin\\sh.exe: *** fatal error - WFMO failed, Win32 error 6"'
  local first wait="sleep ${4:-30}"
  case $3 in
  fatal) first=$fatal ;;
  quiet) first=: ;;
  busy)
    first=$fatal
    wait="for i in \$(seq $((${4:-30} * 2))); do echo tick; sleep 0.5; done"
    ;;
  failed) first="echo ' 12: something                FAILED (foo.at:3)'; $fatal" ;;
  busyfail)
    first="echo ' 12: something                FAILED (foo.at:3)'; $fatal"
    wait="for i in \$(seq $((${4:-30} * 2))); do echo tick; sleep 0.5; done"
    ;;
  xpass) first="echo ' 12: something                UNEXPECTED PASS'; $fatal" ;;
  forked) first='echo "      0 [main] sh 77 fork: child -1 - CreateProcessW failed; *** fatal error in forked process - fork: cannot reserve space"' ;;
  noterm) first="trap '' TERM; $fatal" ;;
  esac
  mk_suite "$1" 0 0 "n=\$(cat \"\$T_MARK/$1.runs\" 2> /dev/null || echo 0)
echo \$((n + 1)) > \"\$T_MARK/$1.runs\"
if [ \"\$n\" -lt $2 ]; then
  $first
  $wait
  echo \"\$(date +%s%N) end-hung $1\" >> \"\$T_MARK/events\"
  exit 0
fi"
}

w_hung_item_is_stopped_and_run_again() {
  make_tree
  mk_flaky flaky 1 fatal
  mk_suite ok 0 0
  local start=$SECONDS
  run -- -t 60 -s 2 flaky ok
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "RETRY flaky (hung after a fatal error of the MSYS runtime)"
  assert_contains "$OUT" "PASS  flaky"
  assert_contains "$OUT" "pass: 2  fail: 0  retried: 1"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 2 "runs of the suite"
  assert_contains "$(cat "$(LOGS)/flaky.log")" "=== flaky hung after a fatal error of the MSYS runtime"
  [ $((SECONDS - start)) -lt 20 ] || fail "took $((SECONDS - start))s: not stopped before -t"
  sleep 1
  assert_not_contains "$(cat "$T_MARK/events")" "end-hung flaky" "the hung run was stopped"
}

w_item_that_hangs_again_fails() {
  make_tree
  mk_flaky flaky 9 fatal
  run -- -t 60 -s 2 flaky
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "RETRY flaky"
  assert_contains "$OUT" "HUNG  flaky"
  assert_contains "$OUT" "FAIL  flaky"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 2 "runs of the suite"
}

w_timeout_after_fatal_error_is_run_again() {
  make_tree
  mk_flaky flaky 1 busy
  run -- -t 3 -s 60 flaky
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "RETRY flaky (timed out after 3s)"
  assert_not_contains "$OUT" "TIMEOUT" "a timeout that passed on the retry"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 2 "runs of the suite"
}

w_timeout_without_fatal_error_is_not_run_again() {
  make_tree
  mk_flaky flaky 1 quiet
  run -- -t 2 flaky
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "TIMEOUT flaky (2s)"
  assert_not_contains "$OUT" "RETRY"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 1 "runs of the suite"
}

w_failing_item_is_not_run_again() {
  make_tree
  mk_suite bad 1 0 'n=$(cat "$T_MARK/bad.runs" 2> /dev/null || echo 0); echo $((n + 1)) > "$T_MARK/bad.runs"'
  run -- -t 60 -s 2 bad
  assert_eq "$RC" 1 "exit status"
  assert_not_contains "$OUT" "RETRY"
  assert_eq "$(cat "$T_MARK/bad.runs")" 1 "runs of the suite"
}

w_failed_test_before_the_hang_is_not_hidden() {
  make_tree
  mk_flaky flaky 1 failed
  run -- -t 60 -s 2 flaky
  assert_eq "$RC" 1 "exit status"
  assert_not_contains "$OUT" "RETRY"
  assert_contains "$OUT" "HUNG  flaky"
  assert_contains "$(cat "$(LOGS)/flaky.log")" "=== flaky is not run again: a test of it failed"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 1 "runs of the suite"
}

w_timeout_after_a_failed_test_is_not_run_again() {
  make_tree
  mk_flaky flaky 1 busyfail
  run -- -t 3 -s 60 flaky
  assert_eq "$RC" 1 "exit status"
  assert_not_contains "$OUT" "RETRY"
  assert_contains "$OUT" "TIMEOUT flaky (3s)"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 1 "runs of the suite"
}

w_unexpected_pass_before_the_hang_is_not_hidden() {
  make_tree
  mk_flaky flaky 1 xpass
  run -- -t 60 -s 2 flaky
  assert_eq "$RC" 1 "exit status"
  assert_not_contains "$OUT" "RETRY"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 1 "runs of the suite"
}

w_fatal_error_in_a_forked_process_is_a_hang() {
  make_tree
  mk_flaky flaky 1 forked
  run -- -t 60 -s 2 flaky
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "RETRY flaky (hung after a fatal error of the MSYS runtime)"
}

w_hung_item_that_ignores_term_is_killed() {
  make_tree
  mk_flaky flaky 1 noterm 8
  run RUN_TESTS_KILL_AFTER=2 -- -t 60 -s 1 flaky
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "RETRY flaky"
  sleep 8
  assert_not_contains "$(cat "$T_MARK/events")" "end-hung flaky" "the hung run was killed"
}

# What an item leaves behind after its time limit, even what ignores TERM,
# is killed: not left to run on beside the next items
w_timed_out_item_leaves_nothing_behind() {
  make_tree
  mk_suite slow 0 0 'bash -c "trap \"\" TERM; sleep 6; echo \"\$(date +%s%N) end-left slow\" >> \"\$T_MARK/events\"" &
sleep 30'
  run RUN_TESTS_KILL_AFTER=1 -- -t 2 slow
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "TIMEOUT slow (2s)"
  sleep 6
  assert_not_contains "$(cat "$T_MARK/events")" "end-left slow" "what was left of the item was killed"
}

w_hang_in_a_sequence_is_run_again_and_the_next_runs() {
  make_tree
  mk_flaky flaky 1 fatal
  mk_suite after 0 0
  run -- -t 60 -s 2 flaky+after
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "RETRY flaky"
  assert_contains "$OUT" "PASS  flaky+after"
  assert_contains "$(start_order "$T_MARK/events")" "flaky flaky after" "the order of the runs"
}

w_quiet_output_without_fatal_error_is_not_a_hang() {
  make_tree
  mk_suite slow 0 4
  run -- -t 60 -s 1 slow
  assert_eq "$RC" 0 "exit status"
  assert_not_contains "$OUT" "RETRY"
}

w_fatal_error_while_output_grows_is_not_a_hang() {
  make_tree
  mk_suite busy 0 0 'echo "sh.exe: *** fatal error - WFMO failed, Win32 error 6"
for i in 1 2 3 4 5 6; do echo "test $i ok"; sleep 0.5; done'
  run -- -t 60 -s 2 busy
  assert_eq "$RC" 0 "exit status"
  assert_not_contains "$OUT" "RETRY"
}

w_fatal_error_of_an_earlier_item_is_ignored() {
  make_tree
  mk_suite first 0 0 'echo "sh.exe: *** fatal error - WFMO failed, Win32 error 6"'
  mk_suite second 0 4
  run -- -t 60 -s 1 first+second
  assert_eq "$RC" 0 "exit status"
  assert_not_contains "$OUT" "RETRY"
}

w_no_retries_with_r0() {
  make_tree
  mk_flaky flaky 1 fatal
  run -- -t 60 -s 2 -r 0 flaky
  assert_eq "$RC" 1 "exit status"
  assert_not_contains "$OUT" "RETRY"
  assert_contains "$OUT" "HUNG  flaky"
  assert_eq "$(cat "$T_MARK/flaky.runs")" 1 "runs of the suite"
}

w_retry_is_a_warning_in_github_actions() {
  make_tree
  mk_flaky flaky 1 fatal
  OUT=$(GITHUB_ACTIONS=true bash "$TREE/win/run-tests.sh" -t 60 -s 2 flaky 2>&1)
  assert_contains "$OUT" "::warning title=windows-test::flaky hung after a fatal error of the MSYS runtime; running it again"
}

w_bad_numbers_are_rejected() {
  make_tree
  mk_suite a 0 0
  local o
  for o in "-t abc" "-t 0" "-s x" "-s 0" "-r -1" "-P 0" "-j y"; do
    # shellcheck disable=SC2086
    run -- $o a
    assert_eq "$RC" 2 "exit status of $o"
    assert_contains "$OUT" "${o%% *} needs a number"
  done
  assert_eq "$(cat "$T_MARK/events")" "" "nothing ran"
  run RUN_TESTS_KILL_AFTER=abc -- a
  assert_eq "$RC" 2 "exit status with RUN_TESTS_KILL_AFTER=abc"
  assert_contains "$OUT" "RUN_TESTS_KILL_AFTER needs a number"
  run -- -r 0 a
  assert_eq "$RC" 0 "exit status of -r 0"
}

# If the script dies (the job is cancelled), what is left of it must not keep
# its output open: the CI step would wait for it
w_dead_script_leaves_its_output_closed() {
  command -v pkill > /dev/null || return 0 # not in Git Bash
  make_tree
  mk_suite slow 0 0 'sleep 20'
  local main i
  (
    env -u GITHUB_ACTIONS bash "$TREE/win/run-tests.sh" -t 60 slow &
    echo $! > "$T_TMP/main"
    wait
  ) 2>&1 | { cat > /dev/null; date +%s > "$T_TMP/closed"; } &
  for ((i = 0; i < 50; i++)); do
    grep -q 'start slow' "$T_MARK/events" && break
    sleep 0.1
  done
  main=$(cat "$T_TMP/main")
  pkill -KILL -P "$main"
  kill -KILL "$main"
  for ((i = 0; i < 50; i++)); do
    [ -s "$T_TMP/closed" ] && break
    sleep 0.1
  done
  assert_file "$T_TMP/closed" "the output was closed:"
  wait
}

w_empty_items_are_rejected() {
  make_tree
  mk_suite a 0 0
  local o
  for o in "" "+" "a+" "+a" "a++a"; do
    run -- "$o"
    assert_eq "$RC" 2 "exit status of '$o'"
    assert_contains "$OUT" "empty item"
  done
  assert_eq "$(cat "$T_MARK/events")" "" "nothing ran"
}

# mk_pg [CREATEDB_RC]: fake PostgreSQL client tools in $T_TMP/pg that log
# their arguments, and the tests/embed_db_info.sh of the Windows CI
mk_pg() {
  PG=$T_TMP/pg
  mkdir -p "$PG"
  local tool
  for tool in dropdb createdb; do
    printf '#!/bin/sh\necho "%s $*" >> "$T_MARK/pg"\n' "$tool" > "$PG/$tool"
    chmod +x "$PG/$tool"
  done
  [ "${1:-0}" = 0 ] || echo "exit ${1}" >> "$PG/createdb"
  cp "$REPO_ROOT/.github/workflows/db-settings/embed_db_info_windows.sh" \
    "$TREE/tests/embed_db_info.sh"
}

w_esql_suites_get_their_own_database() {
  make_tree
  mk_pg
  mk_suite esql-basic 0 1 'echo "db: $ESQL_TEST_DB_NAME"'
  mk_suite esql-cobol-data 0 1 'echo "db: $ESQL_TEST_DB_NAME"'
  run "PG_BIN=$PG" -- esql-basic esql-cobol-data
  assert_eq "$RC" 0 "exit status"
  assert_eq "$(max_concurrency "$T_MARK/events")" 2 "the ESQL suites run at the same time"
  assert_contains "$(cat "$(LOGS)/esql-basic.log")" "db: t_basic"
  assert_contains "$(cat "$(LOGS)/esql-cobol-data.log")" "db: t_cobol_da"
  # the port and the user come from tests/embed_db_info.sh
  assert_contains "$(cat "$T_MARK/pg")" "dropdb -h localhost -p 55432 -U main_user --if-exists t_basic"
  assert_contains "$(cat "$T_MARK/pg")" "createdb -h localhost -p 55432 -U main_user t_cobol_da"
}

w_embed_db_info_uses_the_database_of_the_suite() {
  make_tree
  mk_pg
  local src=$T_TMP/prog.cbl
  echo 'CONNECT TO "<|DB_NAME|>@<|DB_HOST|>:<|DB_PORT|>"' > "$src"
  ESQL_TEST_DB_NAME=t_basic sh "$TREE/tests/embed_db_info.sh" "$src"
  assert_eq "$(cat "$src")" 'CONNECT TO "t_basic@localhost:55432"'
  echo '<|DB_NAME|>' > "$src"
  env -u ESQL_TEST_DB_NAME sh "$TREE/tests/embed_db_info.sh" "$src"
  assert_eq "$(cat "$src")" testdb "without ESQL_TEST_DB_NAME"
  # win/start-test-postgresql.ps1 reads the lines that match this
  assert_eq "$(grep -E '^\s*DB_NAME=' "$TREE/tests/embed_db_info.sh")" "DB_NAME=testdb" \
    "the DB_NAME line start-test-postgresql.ps1 reads"
}

w_esql_database_failure_fails_the_suite() {
  make_tree
  mk_pg 1
  mk_suite esql-basic 0 0
  mk_suite a 0 0
  run "PG_BIN=$PG" -- esql-basic a
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "FAIL  esql-basic"
  assert_contains "$(cat "$(LOGS)/esql-basic.log")" "could not create the database t_basic"
  assert_not_contains "$(cat "$T_MARK/events")" "start esql-basic" "the suite did not run"
  assert_contains "$OUT" "PASS  a"
}

w_esql_without_pg_tools_is_an_error() {
  make_tree
  mk_pg
  mk_suite esql-basic 0 0
  # An explicit PG_BIN is not replaced by another installation, so this does
  # not depend on what the host has installed
  run "PG_BIN=$T_TMP/none" -- esql-basic
  assert_eq "$RC" 2 "exit status"
  assert_contains "$OUT" "createdb) not found in PG_BIN=$T_TMP/none"
  assert_eq "$(cat "$T_MARK/events")" "" "nothing runs"
}

w_esql_needs_the_windows_embed_db_info() {
  make_tree
  mk_pg
  # the file checked in under tests/ has no ESQL_TEST_DB_NAME
  cp "$REPO_ROOT/tests/embed_db_info.sh" "$TREE/tests/embed_db_info.sh"
  mk_suite esql-basic 0 0
  run "PG_BIN=$PG" -- esql-basic
  assert_eq "$RC" 2 "exit status"
  assert_contains "$OUT" "does not read ESQL_TEST_DB_NAME"
  assert_eq "$(cat "$T_MARK/events")" "" "nothing runs"
}

w_esql_database_names_must_differ() {
  make_tree
  mk_pg
  mk_suite esql-multithread-a 0 0
  mk_suite esql-multithread-b 0 0
  run "PG_BIN=$PG" -- esql-multithread-a esql-multithread-b
  assert_eq "$RC" 2 "exit status"
  assert_contains "$OUT" "would use the database t_multithr"
  assert_eq "$(cat "$T_MARK/events")" "" "nothing runs"
}

# mk_split_suite NAME COUNT: a stand-in for an autotest suite of COUNT tests
# that answers -l and, with -C DIR, logs the directory and the range
mk_split_suite() {
  mkdir -p "$TREE/tests/$1.src"
  touch "$TREE/tests/$1.src/marker"
  printf '%s\n' '#!/bin/bash' \
    "if [ \"\$1\" = -l ]; then" \
    "  for ((i = 1; i <= $2; i++)); do printf '%4d: f.at:%d    test %d\n' \$i \$i \$i; done" \
    '  exit 0' \
    'fi' \
    "echo \"\$(date +%s%N) start $1\$4\" >> \"\$T_MARK/events\"" \
    '[ "$1" = -C ] || exit 9' \
    'cd "$2" || exit 9' \
    "[ -f $1.src/marker ] || exit 8" \
    '[ -e cobol85 ] && exit 7' \
    'echo "$(basename "$PWD") $3 $4" >> "$T_MARK/ranges"' \
    'sleep 1' \
    "echo \"\$(date +%s%N) end $1\$4\" >> \"\$T_MARK/events\"" > "$TREE/tests/$1"
  chmod +x "$TREE/tests/$1"
}

w_suite_parts_run_every_test_once() {
  make_tree
  mk_split_suite run 7
  run -- -j 3 run@1/2 run@2/2
  assert_eq "$RC" 0 "exit status"
  assert_eq "$(sort "$T_MARK/ranges" | tr '\n' ' ')" "run.p1 -j3 1-3 run.p2 -j3 4-7 " \
    "the directories, -j and the ranges"
  assert_eq "$(max_concurrency "$T_MARK/events")" 2 "the parts run at the same time"
  assert_contains "$OUT" "PASS  run@1/2"
  assert_contains "$(cat "$(LOGS)/run_1-2.log")" "tests 1-3 of 7"
  assert_contains "$(cat "$(LOGS)/run_2-2.log")" "tests 4-7 of 7"
}

w_suite_part_failure_fails() {
  make_tree
  mk_split_suite run 4
  # the part without its .src fails like a broken test
  rm -r "$TREE/tests/run.src"
  run -- run@1/2 run@2/2
  assert_eq "$RC" 1 "exit status"
  assert_contains "$OUT" "FAIL  run@1/2"
  assert_contains "$OUT" "FAIL  run@2/2"
}

w_suite_parts_are_checked() {
  make_tree
  mk_split_suite run 4
  mk_suite esql-basic 0 0
  local args
  for args in "run run@1/2" "run@1/2 run@2/2+run" "run@1/2 run@2/3" "run@3/2" "run@0/2" \
    "run@1/x" "nist:NC@1/2" "esql-basic@1/2" "run@1/2 run@1/2" "@1/2"; do
    # shellcheck disable=SC2086
    run -- $args
    assert_eq "$RC" 2 "exit status for $args"
  done
  assert_eq "$(cat "$T_MARK/events")" "" "nothing runs"
}

# Leaving out a part runs the other parts and warns about the missing one
w_missing_suite_part_is_warned() {
  make_tree
  mk_split_suite run 4
  run -- run@2/3
  assert_eq "$RC" 0 "exit status"
  assert_contains "$OUT" "warning: run@1/3 is not given" "warning for part 1"
  assert_contains "$OUT" "warning: run@3/3 is not given" "warning for part 3"
  case $OUT in *"run@2/3 is not given"*) fail "warned about the given part" ;; esac
}

# The groups of the Windows CI: every item once, and the same in both workflows.
# The groups use no A+B sequences, so the items are split at spaces only.
w_windows_ci_groups() {
  local wf items pr=""
  for wf in pull-request push; do
    items=$(sed -n '/^  windows-test:/,/^    name:/s/^ *tests: "\(.*\)"$/\1/p' \
      "$REPO_ROOT/.github/workflows/$wf.yml" | tr ' ' '\n' | sort)
    [ -n "$items" ] || fail "no groups found in $wf.yml"
    assert_eq "$(uniq -d <<< "$items")" "" "items given twice in $wf.yml"
    [ -z "$pr" ] && pr=$items
    assert_eq "$items" "$pr" "the items of $wf.yml and pull-request.yml"
  done
  local want
  want=$(printf '%s\n' run@1/2 run@2/2 misc syntax data-rep jp-compat command-line-options multithread \
    file-lock file-lock2 file-lock3 file-lock4 file-lock5 \
    esql-basic esql-sqlca esql-cobol-data esql-misc esql-sql-data esql-multithread \
    nist:NC nist:SQ nist:IX nist:IF nist:ST nist:RL nist:IC nist:SM nist:SG nist:OB | sort)
  assert_eq "$pr" "$want" "the items of the Windows CI"
}

w_works_from_any_directory() {
  make_tree
  mk_suite a 0 0
  pushd / > /dev/null || return
  run -- a
  popd > /dev/null || return
  assert_eq "$RC" 0 "exit status"
}

for t in $(declare -F | awk '{print $3}' | grep '^w_'); do
  run_test "$t"
done
finish
