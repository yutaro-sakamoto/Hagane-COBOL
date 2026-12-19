Execute make command to generate the following test scripts.

* cobj-idx
* cobol\_utf8
* command-line-options
* data-rep
* file-lock
* file-lock2
* file-lock3
* file-lock4
* file-lock5
* i18n\_sjis
* i18n\_utf8
* jp-compat
* misc
* multithread
* run
* syntax

For example, execute ./command-line-options in order to run command-line-options test.

`multithread` runs generated programs from several threads of one JVM at the
same time. Its test programs are driven by the small Java harnesses in
`multithread.src/harness/`, which start the threads and synchronise them.
See [the multi-threading guide](../doc/multithreading.md) for the run-unit model
the suite checks.

## ESQL tests

The ESQL suites -- `esql-basic`, `esql-cobol-data`, `esql-misc`, `esql-sql-data`,
`esql-sqlca`, `esql-multithread` and `esql-utf8` -- additionally need a PostgreSQL server.
`embed_db_info.sh` in this directory is what tells the test programs where to
find it. The copy checked in here points at `localhost:5432`, which is right for
a PostgreSQL running on the same machine; edit it if yours is somewhere else.

On Linux, CI runs these suites with `../test-all` (see below), which starts its
own PostgreSQL server and rewrites `embed_db_info.sh` in its copy of the work
tree, so the file checked in here is left as it is.
`.github/workflows/db-settings/embed_db_info_windows.sh` is the copy the Windows
CI uses: it is the one for the cluster `win/start-test-postgresql.ps1` starts,
and that script also reads its own defaults out of it, so the two cannot
disagree about the port. `embed_db_info_postgresql_15.sh` and
`embed_db_info_postgresql_9.6.sh` next to it named GitHub Actions service
containers of the former Linux workflows and are not used any more.

On Windows, `win/start-test-postgresql.ps1` brings up a cluster to test against.
It initialises one on first use and reuses it afterwards, and `-Stop` shuts it
down. From this directory, in Git Bash:

```
powershell -File ../win/start-test-postgresql.ps1
cp ../.github/workflows/db-settings/embed_db_info_windows.sh embed_db_info.sh
./esql-basic
```

That `cp` overwrites a tracked file; `git checkout embed_db_info.sh` puts the
default back.

`esql-utf8` needs a compiler configured with `--enable-utf8`, so it does not run
against the Shift_JIS Windows build.

## Running tests on Windows

The Windows CI runs the tests in four jobs, `windows-test (1)` to
`windows-test (4)`, defined by the matrix
in `.github/workflows/pull-request.yml` and `push.yml` and run by
`.github/workflows/windows-test.yml`. Each job calls `../win/run-tests.sh`,
which takes a list of items and runs a few of them at a time:

- `SUITE` -- an autotest suite of this directory (`run`, `misc`, `esql-basic`, ...)
- `nist:MODULE` -- a NIST COBOL85 module in `cobol85/` (`nist:NC`, ...)
- `SUITE@K/N` -- part K of N of an autotest suite: its tests are split by
  number into N parts (`run@1/2 run@2/2`), as the split suites of
  `../test-all` are. Each part runs in `SUITE.pK/`, which has links to the
  files of this directory (copies in Git Bash, where `ln -s` copies) other
  than the results of the suites and `cobol85/`, as some tests refer to
  `../../SUITE.src/`. The CI runs `run` in two parts. Not for the NIST modules
  or the ESQL suites; a bad `K/N`, parts of one suite with different N, and a
  suite given both whole and in parts are errors before anything runs
- `A+B+...` -- items run one after another in the same slot

Each ESQL suite (`esql-*`) gets a database of its own, with the same name as
`../test-all` uses on Linux (`esql-basic` -> `t_basic`, `esql-cobol-data` ->
`t_cobol_da`), so the ESQL suites can run at the same time. The script drops and
creates the database with `dropdb`/`createdb` on the server started by
`win/start-test-postgresql.ps1` and runs the suite with `ESQL_TEST_DB_NAME` set
to its name; `embed_db_info_windows.sh` uses that in place of `DB_NAME`. The
PostgreSQL client tools are looked up in `PG_BIN`, `PGBIN`, `PATH` and then
`C:/Program Files/PostgreSQL/<N>/bin`.

```
../win/run-tests.sh -P 2 -j 4 run misc esql-basic esql-sqlca nist:NC
```

`-P` is the number of items that run at the same time and `-j` is passed to
each autotest suite. `-t SECONDS` is the time limit of each item (default
1200, which CI also uses): an item that runs longer is stopped, reported as
`TIMEOUT <item> (<n>s)` and counted as failed, its log ends with
`=== <item> timed out after <n>s`, and the other items go on. The output of each item goes to
`win-logs/<item>.log` (`:` and `@` in the name are replaced by `_`, and `+`
and `/` by `-`: `run@1/2` -> `win-logs/run_1-2.log`), and the failed items are
listed at the end. In GitHub Actions their logs are also printed in
collapsible groups, and a failed job uploads `win-logs/`, the `*.dir/`
directories (including the `*.pK/*.dir/` of the parts of a suite) and the
NIST `report.txt` files as the artifact `windows-test-<group>-log`.

The script also works on your own Windows machine in Git Bash. Install Hagane
COBOL with `win/make-install.ps1`, put the generated test scripts and
`atconfig` in this directory (they are made by `make` here on a Linux machine,
see `.github/workflows/windows-generate-test-scripts.yml`), and set up the test
environment as the "Set up test environment" step of
`.github/workflows/windows-test.yml` does (`atlocal` from `atlocal-win.env`,
the paths in `atconfig`, `CLASSPATH`, and `embed_db_info.sh` for the ESQL
suites). For the ESQL suites, start PostgreSQL first as described above.
An ESQL suite run by hand (`./esql-basic`, as in "ESQL tests" above) uses the
database `testdb`; set `ESQL_TEST_DB_NAME` only if you want it to use a
database of its own, which must exist already.

## Running the CI test set with test-all

`../test-all` (in the top directory) is the script the Linux CI jobs run. It
copies the work tree to `.test-all/`, builds the Shift_JIS and UTF-8 compilers
there and runs the test suites of this directory, NIST COBOL85, the ESQL tests
(with a private PostgreSQL server started by `initdb`/`pg_ctl`), the libcobj
unit tests and the Spring Boot smoke test in parallel. The build
in your own work tree is not touched.

```
cd ..
./test-all -l                          # list the tasks
./test-all 'test:sjis:*'               # all suites with the Shift_JIS compiler
./test-all test:utf8:misc 'esql:*'     # select tasks by name or glob pattern
./test-all -x 'esql:*' -x 'pg:*'       # all tasks except the ESQL ones
./test-all -f 'test:sjis:*'            # stop everything at the first failed task
```

Without the PostgreSQL server binaries (`initdb`/`pg_ctl`), `test-all` warns
at startup and reports the `esql:*` tasks as `SKIP`, which does not fail the
run unless `TEST_ALL_STRICT=1` (CI sets it). `-x 'esql:*' -x 'pg:*'` leaves out
the ESQL tasks and the PostgreSQL startup on purpose.

The task names of the suites in this directory are `test:sjis:<suite>` and
`test:utf8:<suite>`, and the ESQL suites are `esql:sjis:<suite>` and
`esql:utf8:esql-utf8`. The long suites listed in `SPLIT_TESTS` of `test-all`
are split by test number into several tasks: `run` is `test:sjis:run.1` and
`test:sjis:run.2` (and the same for `utf8`), selected together with
`'test:sjis:run.*'`. Part K runs in `<suite>.pK/` (with `-C`), which has
symbolic links to the files of this directory. The log of each task is
`.test-all/logs/<task name with ':' replaced by '_'>.log`, and the details of
failed test groups stay in `.test-all/tree-{sjis,utf8}/tests/<suite>.dir/`
(`.test-all/tree-{sjis,utf8}/tests/<suite>.pK/<suite>.dir/` for a split suite).
With `-f`/`--fail-fast` (not used by CI), the first failed task stops
the run; the stopped tasks and the tasks not started are listed as failures
(`stopped (--fail-fast)`, `did not run (pending)`) in the summary.
Run `./test-all -h` for all options. See also the "Run tests" section of
[CONTRIBUTING.md](../CONTRIBUTING.md).
