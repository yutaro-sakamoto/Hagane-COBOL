# Environment Variables Reference

This document describes the environment variables used by Hagane COBOL.

## Compiler Settings

Under construction.

## Runtime Settings

The runtime settings below are read once when the COBOL runtime is initialized in
a JVM, and apply to every thread of that JVM; a setting cannot be given a
different value per thread. The exception is `COB_SWITCH_1` through
`COB_SWITCH_8`, which are read for each run unit, that is, once per thread. See
[Calling generated programs from multi-threaded Java applications](./multithreading.md).

### General Settings

#### COB_DATE

Fixes the date returned at runtime.

- **Format**: `YYYY/MM/DD`
- **Example**: `COB_DATE=2024/01/15`
- **Purpose**: Fixes the date returned by built-in functions such as `CURRENT-DATE`. Useful for testing and reproducible execution.
- **Note**: Only the date is fixed. The time of day and the GMT offset returned by `FUNCTION CURRENT-DATE` are read from the system clock on every evaluation, so they keep advancing while the program runs. The GMT offset is therefore the one in effect right now, not the one that was in effect on the fixed date: with `TZ=Asia/Tokyo` and `COB_DATE=1880/01/01`, `FUNCTION CURRENT-DATE` returns `+0900`, not the `+0918` that Tokyo used in 1880.
- **Date normalization**: A day that does not exist in the given month is carried over into the following month, the same way opensource COBOL does. `COB_DATE=2026/02/30` is treated as 2026/03/02, and `COB_DATE=2026/02/29` as 2026/03/01 because 2026 is not a leap year. `COB_DATE=2024/02/29` is a real date and is used as is.
- **Invalid values**: A value that does not match `YYYY/MM/DD`, a month outside 1 to 12, a day outside 1 to 31, or the year `0000` makes the runtime print `Warning: COB_DATE format invalid, ignored.` to standard error and use the real date instead. `COB_DATE=2026/13/01`, `COB_DATE=2026/99/99` and `COB_DATE=2026/00/00` are all ignored this way.

**Sample Program**

This program displays the date obtained via both `ACCEPT FROM DATE YYYYMMDD` and `FUNCTION CURRENT-DATE`. When `COB_DATE` is set, both methods return the fixed date.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobdate.
       DATA             DIVISION.
       WORKING-STORAGE  SECTION.
       01  DATE-YMD.
         03  DATE-YYYY PIC X(4).
         03  DATE-MM   PIC X(2).
         03  DATE-DD   PIC X(2).
       01  CURR-DATE.
         03  CURR-YYYY PIC X(4).
         03  CURR-MM   PIC X(2).
         03  CURR-DD   PIC X(2).
         03  FILLER    PIC X(13).
       PROCEDURE        DIVISION.
           ACCEPT DATE-YMD FROM DATE YYYYMMDD.
           DISPLAY "ACCEPT FROM DATE: " DATE-YMD.
           MOVE FUNCTION CURRENT-DATE TO CURR-DATE.
           DISPLAY "CURRENT-DATE:     "
               CURR-YYYY CURR-MM CURR-DD.
           STOP RUN.
```

Example run:

```bash
$ cobj cobdate.cbl

# Without the environment variable (today's date is displayed)
$ java cobdate
ACCEPT FROM DATE: 20260227
CURRENT-DATE:     20260227

# With COB_DATE set (date is fixed)
$ COB_DATE=1970/01/02 java cobdate
ACCEPT FROM DATE: 19700102
CURRENT-DATE:     19700102

# A day that does not exist is carried over into the following month
$ COB_DATE=2026/02/30 java cobdate
ACCEPT FROM DATE: 20260302
CURRENT-DATE:     20260302

# An out-of-range value is ignored with a warning (today's date is displayed)
$ COB_DATE=2026/13/01 java cobdate
Warning: COB_DATE format invalid, ignored.
ACCEPT FROM DATE: 20260227
CURRENT-DATE:     20260227
```

#### COB_VERBOSE

Controls whether detailed debug information is output.

- **Value**: Enabled by `Y` or `y`
- **Example**: `COB_VERBOSE=Y`
- **Purpose**: Use when you want to check runtime behavior in detail.

**Sample Program**

This program performs a SORT operation. When `COB_VERBOSE=Y` is set, the record count and other information are displayed to stdout upon SORT completion.

```cobol
       IDENTIFICATION       DIVISION.
       PROGRAM-ID.          cobverbose.
       ENVIRONMENT          DIVISION.
       INPUT-OUTPUT         SECTION.
       FILE-CONTROL.
           SELECT SORT-FILE  ASSIGN TO "S01"
               ORGANIZATION SEQUENTIAL.
           SELECT INPUT-FILE  ASSIGN TO "./sort-input.txt".
           SELECT OUTPUT-FILE ASSIGN TO "./sort-output.txt".
       DATA                 DIVISION.
       FILE                 SECTION.
       SD SORT-FILE.
       01 SORT-REC.
          02 SORT-KEY  PIC XX.
          02 SORT-DATA PIC XX.
       FD INPUT-FILE.
       01 INPUT-REC.
          02 XFLD1   PIC X(2).
          02 XFLD2   PIC X(2).
       FD OUTPUT-FILE.
       01 OUTPUT-REC.
          02 XFLD1   PIC X(2).
          02 XFLD2   PIC X(2).
       PROCEDURE            DIVISION.
          SORT SORT-FILE ON ASCENDING KEY SORT-KEY
             USING INPUT-FILE
             GIVING OUTPUT-FILE.
          STOP RUN.
```

Example run:

```bash
$ cobj cobverbose.cbl

# Create input file (3 records x 4 bytes: 2-byte key + 2-byte data)
$ printf "11CC33AA22BB" > sort-input.txt

# Without the environment variable (no message)
$ java cobverbose

# With COB_VERBOSE=Y (SORT completion message is displayed)
$ COB_VERBOSE=Y java cobverbose
libcobj: END OF SORT/MERGE, RECORD=3.
```

#### COB_TERMINAL_ENCODING

Specifies the terminal encoding used by DISPLAY and ACCEPT statements.

- **Value**: `UTF-8` or `UTF8` (default is Shift_JIS)
- **Example**: `COB_TERMINAL_ENCODING=UTF-8`
- **Purpose**: Used for terminal I/O in UTF-8 environments.

#### COB_SWITCH_1 through COB_SWITCH_8

Sets the initial values of switches that can be referenced within COBOL programs.

- **Value**: Enabled by `ON` (any other value disables)
- **Example**: `COB_SWITCH_1=ON`
- **Purpose**: Used as flags to switch program behavior.

**Sample Program**

This program checks the state of SWITCH-1 and SWITCH-2 defined in SPECIAL-NAMES using IF statements and displays the result. The initial values of each switch can be set to ON/OFF via `COB_SWITCH_1` and `COB_SWITCH_2`.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobswitch.
       ENVIRONMENT DIVISION.
       CONFIGURATION SECTION.
       SPECIAL-NAMES.
           SWITCH-1 IS SW1
             ON STATUS IS SWIT1-ON
             OFF STATUS IS SWIT1-OFF
           SWITCH-2 IS SW2
             ON STATUS IS SWIT2-ON
             OFF STATUS IS SWIT2-OFF.
       DATA             DIVISION.
       WORKING-STORAGE  SECTION.
       PROCEDURE        DIVISION.
           DISPLAY "SWITCH-1: " NO ADVANCING.
           IF SWIT1-ON
              DISPLAY "ON"
           ELSE
              DISPLAY "OFF"
           END-IF.
           DISPLAY "SWITCH-2: " NO ADVANCING.
           IF SWIT2-ON
              DISPLAY "ON"
           ELSE
              DISPLAY "OFF"
           END-IF.
           STOP RUN.
```

Example run:

```bash
$ cobj cobswitch.cbl

$ COB_SWITCH_1=ON COB_SWITCH_2=OFF java cobswitch
SWITCH-1: ON
SWITCH-2: OFF

$ COB_SWITCH_1=OFF COB_SWITCH_2=ON java cobswitch
SWITCH-1: OFF
SWITCH-2: ON
```

### File I/O

#### COB_FILE_PATH

Specifies the default directory path for file searches.

- **Example**: `COB_FILE_PATH=/data/cobol/files`
- **Purpose**: Files specified in SELECT clauses are searched relative to this path.

**Sample Program**

This program writes to a file defined as `SELECT TEST-FILE ASSIGN "PATHTEST"`. When `COB_FILE_PATH` is set, the file creation directory changes.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobfilepath.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN "PATHTEST".
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(4).
       PROCEDURE        DIVISION.
           OPEN OUTPUT TEST-FILE.
           MOVE "DATA" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           DISPLAY "File created successfully.".
           STOP RUN.
```

Example run:

```bash
$ cobj cobfilepath.cbl

# Without the environment variable (PATHTEST is created in the current directory)
$ java cobfilepath
File created successfully.
$ ls PATHTEST
PATHTEST

# With COB_FILE_PATH set (subdir/PATHTEST is created)
$ mkdir -p subdir
$ COB_FILE_PATH=subdir java cobfilepath
File created successfully.
$ ls subdir/PATHTEST
subdir/PATHTEST
```

#### DD_filename / dd_filename

Specifies the actual file path for a specific file.

- **Format**: `DD_<filename>=<actual path>` or `dd_<filename>=<actual path>`
- **Example**: `DD_MASTER=/data/master.dat`
- **Purpose**: Maps file names in COBOL programs to different paths at runtime.

**Sample Program**

This program defines a file as `SELECT TEST-FILE ASSIGN "MYDATA"`. When the `DD_MYDATA` environment variable is set, the logical name `MYDATA` is mapped to the specified path.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      ddfilename.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN "MYDATA".
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(4).
       PROCEDURE        DIVISION.
           OPEN OUTPUT TEST-FILE.
           MOVE "DATA" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           DISPLAY "File created successfully.".
           STOP RUN.
```

Example run:

```bash
$ cobj ddfilename.cbl

# Without the environment variable (a file named MYDATA is created)
$ java ddfilename
File created successfully.
$ ls MYDATA
MYDATA

# With DD_MYDATA set (mapped to actual-output.dat)
$ DD_MYDATA=actual-output.dat java ddfilename
File created successfully.
$ ls actual-output.dat
actual-output.dat
```

#### COB_SYNC

Controls whether a flush (writing out the buffer) is performed immediately after a successful WRITE, REWRITE, or DELETE statement.

- **Value**: Enabled by `Y` or `y` (performs flush), also enabled by `P` or `p`
- **Example**: `COB_SYNC=Y`
- **Purpose**: By flushing the buffer to disk after each write operation, data loss due to abnormal termination can be reduced. However, performance decreases because a flush occurs on every operation.

#### COB_LS_NULLS

Under preparation.

#### COB_LS_FIXED

Controls whether line sequential files are treated as fixed-length.

- **Value**: Enabled by `Y` or `y`
- **Purpose**: Specifies how record length is handled for line sequential files.

**Sample Program**

This program writes `"AB"` to a `PIC X(20)` record in an `ORGANIZATION LINE SEQUENTIAL` file. Normally, trailing spaces are trimmed, but when `COB_LS_FIXED=Y` is set, the record is written at fixed length (20 bytes + newline).

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      coblsfixed.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN       "./ls-test-output.txt"
                        ORGANIZATION LINE SEQUENTIAL.
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(20).
       PROCEDURE        DIVISION.
           OPEN OUTPUT TEST-FILE.
           MOVE "AB" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           DISPLAY "File written.".
           STOP RUN.
```

Example run:

```bash
$ cobj coblsfixed.cbl

# Without the environment variable (trailing spaces trimmed, "AB" + newline = 3 bytes)
$ java coblsfixed
File written.
$ wc -c < ls-test-output.txt
3

# With COB_LS_FIXED=Y (fixed length 20 bytes + newline = 21 bytes)
$ COB_LS_FIXED=Y java coblsfixed
File written.
$ wc -c < ls-test-output.txt
21
```

#### COB_VARSEQ_FORMAT

Specifies the form of the record length written before each record of a `SEQUENTIAL` file with variable-length records.

- **Value**: `0`, `1`, `2` or `3` (default: `1`)
- **Example**: `COB_VARSEQ_FORMAT=0`
- **Purpose**: Exchanges files with opensource COBOL and GnuCOBOL, whose default is `0`.

| Value | Record length before each record |
|---|---|
| `0` | 2 bytes, big-endian, followed by 2 NUL bytes (the default of opensource COBOL and GnuCOBOL) |
| `1` | 4 bytes, big-endian (the default of Hagane COBOL) |
| `2` | 4 bytes, in the native byte order of the machine |
| `3` | 2 bytes, big-endian |

The setting applies to both reading and writing, and to every `SEQUENTIAL` file with variable-length records that the program uses. The form is not recorded in the file, so a file must be read with the value it was written with. Fixed-length records and other file organizations are not affected. With `0` and `3`, a `WRITE` of a record longer than 65535 bytes fails with file status 44. A value other than `0` to `3` is reported on standard error and the default is used instead.

#### OC_IO_CREATES

Controls whether files are automatically created when opening in I-O mode if the file does not exist.

- **Value**: Enabled by `yes`
- **Example**: `OC_IO_CREATES=yes`
- **Purpose**: Controls behavior when a file does not exist during OPEN I-O.

**Sample Program**

This program executes `OPEN I-O` on a non-existent file and checks the FILE STATUS. Normally the status is `35` (file not found), but when `OC_IO_CREATES=yes` is set, the file is automatically created and the status becomes `00`.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      ociocreates.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN       "./TEST-IO-FILE"
                        ORGANIZATION SEQUENTIAL
                        FILE STATUS  F-STATUS.
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-RECORD.
         03 TEST-KEY    PIC 9(10).
       WORKING-STORAGE  SECTION.
       77 F-STATUS      PIC X(02).
       PROCEDURE DIVISION.
           OPEN I-O TEST-FILE.
           DISPLAY "FILE STATUS: " F-STATUS.
           CLOSE TEST-FILE.
           STOP RUN.
```

Example run:

```bash
$ cobj ociocreates.cbl

# Without the environment variable (file not found, status 35)
$ java ociocreates
FILE STATUS: 35

# With OC_IO_CREATES=yes (file auto-created, status 00)
$ OC_IO_CREATES=yes java ociocreates
FILE STATUS: 00
```

#### OC_EXTEND_CREATES

Controls whether files are automatically created when opening in EXTEND mode if the file does not exist.

- **Value**: Enabled by `yes`
- **Example**: `OC_EXTEND_CREATES=yes`
- **Purpose**: Controls behavior when a file does not exist during OPEN EXTEND.

**Sample Program**

This program executes `OPEN EXTEND` on a non-existent file and checks the FILE STATUS. Like OC_IO_CREATES, when `OC_EXTEND_CREATES=yes` is set, the file is automatically created.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      ocextcreates.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN       "./TEST-EXT-FILE"
                        ORGANIZATION SEQUENTIAL
                        FILE STATUS  F-STATUS.
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-RECORD.
         03 TEST-KEY    PIC 9(10).
       WORKING-STORAGE  SECTION.
       77 F-STATUS      PIC X(02).
       PROCEDURE DIVISION.
           OPEN EXTEND TEST-FILE.
           DISPLAY "FILE STATUS: " F-STATUS.
           CLOSE TEST-FILE.
           STOP RUN.
```

Example run:

```bash
$ cobj ocextcreates.cbl

# Without the environment variable (file not found, status 35)
$ java ocextcreates
FILE STATUS: 35

# With OC_EXTEND_CREATES=yes (file auto-created, status 00)
$ OC_EXTEND_CREATES=yes java ocextcreates
FILE STATUS: 00
```

#### COB_FILE_SEQ_WRITE_BUFFER_SIZE

Specifies the write buffer size for sequential files.

- **Value**: Integer >= 0 (default: 10)
- **Example**: `COB_FILE_SEQ_WRITE_BUFFER_SIZE=100`
- **Purpose**: Adjusts write performance.

The value is the number of records buffered at once; the buffer size in bytes is this value multiplied by the maximum record length, capped at 64MB per opened file. `0` disables buffering, and records are written one by one. A value that is not an integer >= 0 is reported on standard error and the default is used instead. The buffer is used when a `SEQUENTIAL` or `LINE SEQUENTIAL` file is opened with `OUTPUT` or `EXTEND`. Increasing the value reduces the number of system calls and speeds up `WRITE`, at the cost of more memory per opened file.

#### COB_FILE_SEQ_READ_BUFFER_SIZE

Specifies the read buffer size for sequential files.

- **Value**: Integer >= 0 (default: 10)
- **Example**: `COB_FILE_SEQ_READ_BUFFER_SIZE=100`
- **Purpose**: Adjusts read performance.

The value is the number of records read at once; the buffer size in bytes is this value multiplied by the maximum record length, capped at 64MB per opened file. It is therefore a rough guide rather than an exact record count, because a line sequential record also carries a line terminator and a variable length sequential record carries a record length of 2 or 4 bytes (see `COB_VARSEQ_FORMAT`). `0` disables buffering, and records are read one by one. A value that is not an integer >= 0 is reported on standard error and the default is used instead. The buffer is used when a `SEQUENTIAL` or `LINE SEQUENTIAL` file is opened with `INPUT`, except for a file under `/dev/`, which is read unbuffered so that reading ahead does not consume input meant for `ACCEPT` or for another process sharing the same file descriptor. Increasing the value reduces the number of system calls and speeds up `READ`, at the cost of more memory per opened file.

#### COB_FILE_IDX_COMMIT_INTERVAL

Specifies how often WRITEs to an indexed file opened with `OUTPUT` are committed.

- **Value**: Integer >= 0 or `INF` (default: `INF`)
- **Example**: `COB_FILE_IDX_COMMIT_INTERVAL=100000`
- **Purpose**: Bounds how many records a crash can lose while writing an indexed file.

An indexed file opened with `OUTPUT` is locked exclusively and only `WRITE` statements run until `CLOSE`, so the backing SQLite transaction does not need to be committed after every `WRITE`. By default (`INF`, case-insensitive) no intermediate commit is issued at all: the records become durable when the program executes a `COMMIT` statement and when the file is closed, which is what the COBOL `COMMIT` statement is for. Setting an integer makes the runtime commit on its own each time that many `WRITE` statements have succeeded, which bounds the loss if the process is killed or crashes before `CLOSE` at that number of records, at the cost of one fsync per interval. `0` is treated as `1`, which commits after every `WRITE`. A value that is neither an integer >= 0 nor `INF` is reported on standard error and the default is used instead.

A program that reaches `STOP RUN` without `CLOSE` does not lose records: files left open are implicitly closed (with a warning), which commits them. A `ROLLBACK` statement discards the records written since the last commit. Files opened with `INPUT`, `I-O` or `EXTEND` are not affected. Duplicate-key detection (file status 21/22) is not affected either; it still happens on every `WRITE`.

#### COB_IO_ASSUME_REWRITE

Controls whether READ is required before REWRITE.

- **Value**: Enabled by `Y` or `y`
- **Example**: `COB_IO_ASSUME_REWRITE=Y`
- **Purpose**: Use when allowing REWRITE without a preceding READ.

**Sample Program**

This program opens a file containing 3 records (4 bytes each) with `OPEN I-O`, READs to the 2nd record, then executes `WRITE`. When `COB_IO_ASSUME_REWRITE=Y` is set, `WRITE` acts as `REWRITE` and the 2nd record is overwritten.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobrewrite.
       ENVIRONMENT      DIVISION.
       INPUT-OUTPUT     SECTION.
       FILE-CONTROL.
       SELECT TEST-FILE ASSIGN "TEST-REWRITE".
       DATA             DIVISION.
       FILE             SECTION.
       FD TEST-FILE.
       01 TEST-REC      PIC X(4).
       PROCEDURE        DIVISION.
           OPEN I-O TEST-FILE.
           READ  TEST-FILE.
           READ  TEST-FILE.
           MOVE  "AAAA" TO TEST-REC.
           WRITE TEST-REC.
           CLOSE TEST-FILE.
           STOP RUN.
```

Example run:

```bash
$ cobj cobrewrite.cbl

# Create input file (3 records x 4 bytes: "0000", "1111", "2222")
$ printf "000011112222" > TEST-REWRITE

# Run with COB_IO_ASSUME_REWRITE=Y
$ COB_IO_ASSUME_REWRITE=Y java cobrewrite

# The 2nd record has been overwritten with "AAAA"
$ cat TEST-REWRITE
0000AAAA2222
```

### Temporary Files

#### TMPDIR / TMP / TEMP

Specifies the directory for temporary files used by sort operations and similar processes.

- **Priority**: `TMPDIR` > `TMP` > `TEMP`
- **Example**: `TMPDIR=/tmp/cobol`
- **Purpose**: Specifies the location for sort and temporary file creation.

### Program Calls

#### COB_LOAD_CASE

Under preparation.

#### COB_LIBRARY_PATH

An environment variable intended to specify search paths for programs called by CALL statements.

- **Note**: In the current implementation, the value is stored in an internal variable but is not referenced during program resolution, so it has no effect on behavior.

#### COB_PACKAGE_PATH

Specifies the package path for Java classes called by CALL statements.

- **Example**: `COB_PACKAGE_PATH=com.example.cobol`
- **Purpose**: Used for program searching within Java package structures.

#### COB_PRE_LOAD

Specifies modules to pre-load at program start.

- **Note**: Currently not implemented.

### Numeric Processing

#### COB_NIBBLE_C_UNSIGNED

Controls nibble value processing for unsigned packed-decimal numbers.

- **Value**: Enabled by `Y` or `y`
- **Example**: `COB_NIBBLE_C_UNSIGNED=Y`
- **Purpose**: Used for compatibility with specific COBOL dialects.

**Sample Program**

This program uses a REDEFINES of `S9(2) COMP-3` (signed) and `9(2) COMP-3` (unsigned) to display the results of `IS NUMERIC` tests. Normally only the signed field is judged as NUMERIC, but when `COB_NIBBLE_C_UNSIGNED=Y` is set, nibble C is treated as unsigned and the unsigned field is also judged as NUMERIC.

```cobol
       IDENTIFICATION   DIVISION.
       PROGRAM-ID.      cobnibble.
       DATA             DIVISION.
       WORKING-STORAGE  SECTION.
       01  UNI01.
         03 SIGNED01.
           05 SDEC01 PIC S9(2) COMP-3.
         03 UNSIGNED01 REDEFINES SIGNED01.
           05 UDEC01 PIC  9(2) COMP-3.
       PROCEDURE        DIVISION.
           MOVE 1 TO SDEC01.
           IF SDEC01 IS NUMERIC THEN
               DISPLAY "Signed:   NUMERIC"
           ELSE
               DISPLAY "Signed:   NOT NUMERIC"
           END-IF.
           IF UDEC01 IS NUMERIC THEN
               DISPLAY "Unsigned: NUMERIC"
           ELSE
               DISPLAY "Unsigned: NOT NUMERIC"
           END-IF.
           STOP RUN.
```

Example run:

```bash
$ cobj cobnibble.cbl

# Without the environment variable (only signed is NUMERIC)
$ java cobnibble
Signed:   NUMERIC
Unsigned: NOT NUMERIC

# With COB_NIBBLE_C_UNSIGNED=Y (both are NUMERIC)
$ COB_NIBBLE_C_UNSIGNED=Y java cobnibble
Signed:   NUMERIC
Unsigned: NUMERIC
```

### Tracing (OpenTelemetry)

The runtime can record the execution of COBOL programs and their file I/O as
[OpenTelemetry](https://opentelemetry.io/) traces. Tracing is off by default;
while it is off the runtime behaves exactly as without this feature.
It needs a version of Hagane COBOL newer than 3.1.0.

`libcobj.jar` bundles only the OpenTelemetry API (`opentelemetry-api` 1.68.0), not
an SDK or an exporter. The spans are sent wherever the OpenTelemetry instance
registered as `GlobalOpenTelemetry` sends them. The usual way is to run the
program with the [OpenTelemetry Java agent](https://opentelemetry.io/docs/zero-code/java/agent/),
configured with the standard `OTEL_*` environment variables.

```sh
JAVA_TOOL_OPTIONS="-javaagent:/path/to/opentelemetry-javaagent.jar" \
OTEL_SERVICE_NAME=myjob \
COB_OTEL_ENABLED=Y \
java MAINPROG
```

To try it, run [samples/playground/telemetry](../samples/playground/telemetry/README.md),
which shows the traces of a small batch in a trace viewer.
[samples/aws-ecs-fargate](../samples/aws-ecs-fargate/README.md) sends them to AWS X-Ray.

**Requirements and setup**

- Use OpenTelemetry Java agent 2.23.0 or later. Older agents never report the SDK
  as registered, so no spans are produced.
- If an application that embeds `libcobj.jar` supplies its own `opentelemetry-api`,
  it must be 1.57 or later, and only one copy should be on the class path (the
  published Maven artifact declares `opentelemetry-api` as a dependency). With an
  older API, or none, the runtime prints
  `Warning: COB_OTEL_ENABLED is set, but OpenTelemetry API 1.57 or later is not available. Tracing is disabled.`
  to standard error and runs without tracing.
- Set `OTEL_SERVICE_NAME`; otherwise every job is reported as `unknown_service:java`.
- `cobjrun` has no option for passing JVM options, so use `JAVA_TOOL_OPTIONS` as
  above to attach the agent when running a program with `cobjrun`. Note that the
  JVM then prints `Picked up JAVA_TOOL_OPTIONS: ...` to standard error, which can
  affect jobs or tests that compare standard error output.

If tracing is enabled but no SDK is registered when a root (main) program returns,
the spans are discarded and the runtime prints the following warning to standard
error once:

```
Warning: COB_OTEL_ENABLED is set, but no OpenTelemetry SDK is registered, so the spans are discarded. Attach the OpenTelemetry Java agent 2.23.0 or later, or register an SDK as GlobalOpenTelemetry.
```

**Spans**

- **Program spans**: One span is created for each invocation of a COBOL program
  (the main program and each `CALL`). The span is named after the `PROGRAM-ID` and
  has the attribute `cobol.program.id`. The span of the program that executes
  `STOP RUN` gets the attributes `cobol.stop_run=true` and `cobol.return_code`, and
  the span of the run unit's root (main) program also gets `cobol.return_code` (the
  exit code). A `CALL`ed program's span and the file spans nest under the calling
  program's span. While `EXEC SQL` runs, the program span is made the current
  context, so the spans that the Java agent's JDBC instrumentation creates for the
  SQL nest under it. Apart from `EXEC SQL` and file operations, the runtime does not
  change the OpenTelemetry current context of the thread; Java code called from a
  COBOL program therefore does not see the program span as current, and its spans
  do not nest under it. When a COBOL program is called from a Java application
  (Spring Boot, for example) while a span is current, its span nests under the
  application's current span.
- **Runtime errors**: When a runtime error occurs (subscript out of range, division
  by zero, invalid numeric data, an unhandled file error, and so on: everything
  reported as `libcobj: ...` on standard error), the innermost program span gets an
  event `cobol.runtime_error` with the attributes `message`, `code.file.path` and
  `code.line.number` (the last two when the source location is known), and every
  program span on the stack gets the status `ERROR`. The run unit then ends; the
  failing program does not get `cobol.stop_run`, and the main program span gets
  `cobol.return_code=1`.
- **File spans**: Named `<operation> <file name>`, for example `OPEN INFILE`, where
  the file name is the name given in the `SELECT` clause. They have the attributes
  `cobol.file.operation`, `cobol.file.name` and `cobol.file.status`. A span whose
  file status starts with `3` or higher gets the status `ERROR`; `0x`, `1x` (such as
  end of file) and `2x` (such as invalid key) are results the program handles and
  are not errors. Which operations get a span is set by `COB_OTEL_FILE_TRACE`.
  `CLOSE` spans also have `cobol.file.records_read`, `cobol.file.records_written`,
  `cobol.file.records_rewritten` and `cobol.file.records_deleted`: the numbers of
  successful operations (file status `0x`) since the file was opened, so the
  default `open-close` level shows how many records were processed without `all`.
  A `WRITE` performed as a rewrite under `COB_IO_ASSUME_REWRITE` is counted as
  written.

`CLOSE` spans for files left open, which the runtime closes implicitly after the
main program has returned, are put in the same trace as children of the main
program span.

A file span is the current context while its operation runs, so the JDBC spans that
the Java agent creates for the SQLite database used by `INDEXED` files nest under
it. With `open-close`, `READ`, `WRITE` and the other record operations have no file
span, so their SQLite JDBC spans are not attached to the COBOL trace and may appear
as separate traces. If this is a problem, use `all`, or disable the agent's JDBC
instrumentation (`OTEL_INSTRUMENTATION_JDBC_ENABLED=false`, which also removes the
spans for `EXEC SQL`).

**Embedding in thread pools**: An application that calls COBOL programs on pooled
threads should call `CobolRunUnit.end()` after the calls, for example in a
`finally` block. If a program ends with an uncaught exception and `end()` is not
called, the span left on the thread is ended with the status `ERROR` when the run
unit ends, or, if the earlier program was itself called under a span of the
application, when the next COBOL program on that thread starts while a span from a
different trace is current. In other cases (no application span, or the
application keeps using the same trace across calls) the leftover spans are not
detected, so calling `end()` is the reliable way.

**Limitations**:

- If a COBOL program ends with a Java exception that is not caught, its span is not
  ended at that point. It is ended, with the status `ERROR`, when the run unit ends
  (`CobolRunUnit.end()`). A standalone program that ends this way terminates the JVM
  without ending the run unit, so its spans are not exported.

#### COB_OTEL_ENABLED

Enables OpenTelemetry tracing.

- **Value**: `Y` (any value beginning with `Y` or `y`) enables tracing. Any other value, or no value, disables it (default: disabled).
- **Example**: `COB_OTEL_ENABLED=Y`
- **Purpose**: Records program invocations and file I/O as OpenTelemetry spans.

#### COB_OTEL_FILE_TRACE

Specifies which file operations get a span when tracing is enabled.

- **Value**: `none`, `open-close` or `all` (default: `open-close`)
- **Example**: `COB_OTEL_FILE_TRACE=all`
- **Purpose**: Adjusts the amount of file I/O detail in the traces.

`none` creates no file spans. `open-close` creates spans for `OPEN` and `CLOSE` only.
`all` also creates a span for every `READ`, `WRITE`, `REWRITE`, `DELETE` and `START`;
a batch job that processes many records then produces a very large number of spans,
so use it for investigation rather than for routine runs. The value is
case-insensitive. Any other value makes the runtime print
`Warning: COB_OTEL_FILE_TRACE format invalid, ignored.` to standard error and use
`open-close` instead. This variable has no effect unless `COB_OTEL_ENABLED` is set.

#### TRACEPARENT / TRACESTATE

Specifies the parent trace context in the
[W3C Trace Context](https://www.w3.org/TR/trace-context/) format.

- **Example**: `TRACEPARENT=00-4bf92f3577b34da6a3ce929d0e0e4736-00f067aa0ba902b7-01`
- **Purpose**: Continues a trace started by a job scheduler, a CI pipeline or another process, so that the COBOL program appears in that trace.

The variables are read once, when the runtime is initialized. When tracing is
enabled and `TRACEPARENT` holds a valid value, a program span that starts while no
other COBOL program is running on the thread and no span is current (typically the
main program of a batch job) becomes a child of that context, and `TRACESTATE`, if
set, is carried along with it. When a Java application calls a COBOL program while
one of its spans is current, that span is the parent instead and `TRACEPARENT` is
not used. An invalid value is ignored, and the span is created as if the variable
were not set.
