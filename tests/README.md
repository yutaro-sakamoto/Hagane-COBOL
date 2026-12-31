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
tree. `.github/workflows/db-settings/embed_db_info_windows.sh` is the copy the
Windows CI uses, for the cluster `win/start-test-postgresql.ps1` starts; that
script also reads its own defaults out of it, so the two cannot disagree about
the port.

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

The Windows CI runs the tests in the jobs `windows-test (1)` to
`windows-test (4)` (`.github/workflows/windows-test.yml`), each with
`../win/run-tests.sh`, which takes a list of items and runs a few of them at a
time:

- `SUITE` -- an autotest suite of this directory (`run`, `misc`, `esql-basic`, ...)
- `nist:MODULE` -- a NIST COBOL85 module in `cobol85/` (`nist:NC`, ...)
- `SUITE@K/N` -- part K of N of an autotest suite, its tests split by number
  (`run@1/2 run@2/2`). Each part runs in `SUITE.pK/`.
- `A+B+...` -- items run one after another in the same slot

```
../win/run-tests.sh -P 4 -j 1 run misc esql-basic esql-sqlca nist:NC
```

`-P` is the number of items that run at the same time (default 4), `-j` is
passed to each autotest suite (default 1) and `-t SECONDS` is the time limit of each item (default 900).
`-s SECONDS` stops an item as hung when its output has a fatal error of the
MSYS runtime (`*** fatal error - `) and has not grown for that many seconds
(default 120), and `-r N` is how many times an item that hung on such a fatal
error (stopped by `-s` or at the time limit) is run again (default 1); a retry
is reported as `RETRY`, and the result is that of the last run. An item is not
run again when a test of it failed, nor when it timed out without the fatal
error. The CI runs it with the defaults: with `-j` above 1, autotest hands the
tests out through a FIFO, and the MSYS runtime at times dies in it and the
suite hangs.
Each ESQL suite gets a database of its own (`esql-basic` -> `t_basic`), created
on the server started by `win/start-test-postgresql.ps1`, so the ESQL suites
can run at the same time. The log of each item goes to `win-logs/`, and the
failed items are listed at the end. See the comment at the top of the script
for the details.

The script also works on your own Windows machine in Git Bash. Install Hagane
COBOL with `win/make-install.ps1`, put the generated test scripts and
`atconfig` in this directory (they are made by `make` here on a Linux machine),
and set up the test environment as the "Set up test environment" step of
`.github/workflows/windows-test.yml` does.

## Running the CI test set with test-all

`../test-all` (in the top directory) is the script the Linux CI jobs run. It
copies the work tree to `.test-all/`, builds the Shift_JIS and UTF-8 compilers
there and runs the tests in parallel; see the "Run tests" section of
[CONTRIBUTING.md](../CONTRIBUTING.md). The suites of this directory are the
tasks `test:sjis:<suite>` and `test:utf8:<suite>`, and the ESQL suites are
`esql:sjis:<suite>` and `esql:utf8:esql-utf8`. Long suites are split by test
number into several tasks: `run` is `test:sjis:run.1` and `test:sjis:run.2`,
selected together with `'test:sjis:run.*'`.

```
cd ..
./test-all 'test:sjis:*'               # all suites with the Shift_JIS compiler
./test-all test:utf8:misc 'esql:*'     # select tasks by name or glob pattern
```

The details of failed test groups stay in
`.test-all/tree-{sjis,utf8}/tests/<suite>.dir/`
(`.test-all/tree-{sjis,utf8}/tests/<suite>.pK/<suite>.dir/` for a split suite).
