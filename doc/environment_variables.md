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

The value is the number of records read at once; the buffer size in bytes is this value multiplied by the maximum record length, capped at 64MB per opened file. It is therefore a rough guide rather than an exact record count, because a line sequential record also carries a line terminator and a variable length sequential record carries a 4 byte record length. `0` disables buffering, and records are read one by one. A value that is not an integer >= 0 is reported on standard error and the default is used instead. The buffer is used when a `SEQUENTIAL` or `LINE SEQUENTIAL` file is opened with `INPUT`, except for a file under `/dev/`, which is read unbuffered so that reading ahead does not consume input meant for `ACCEPT` or for another process sharing the same file descriptor. Increasing the value reduces the number of system calls and speeds up `READ`, at the cost of more memory per opened file.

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

### Behavior Trace

These variables control the behavior trace, which records the observable
behavior of a run so that two implementations can be compared with
`cobj-tracediff`. See [Behavior Trace](./behavior-trace.md).

#### COB_BEHAVIOR_TRACE

Writes a trace of the observable behavior of the run to the given file.

- **Value**: Path of the trace file (JSON Lines). The file is overwritten.
- **Example**: `COB_BEHAVIOR_TRACE=expected.jsonl`
- **Purpose**: Records program entry, DISPLAY output, ACCEPT results (with the exception code raised by the ACCEPT), file operations (with the ASSIGN file name, the option, the FILE STATUS and the record), STOP RUN and the normal end of the run unit without STOP RUN. For programs compiled with `cobj -fbehavior-trace`, the WORKING-STORAGE items are also recorded at program exit.
- **Note**: Nothing is recorded when the variable is not set or is empty. If it names the same file as `COB_BEHAVIOR_REPLAY`, nothing is recorded and an error is printed to standard error, so that the trace being replayed is not overwritten. The trace does not distinguish threads; run one run unit at a time.

#### COB_BEHAVIOR_REPLAY

Replays the ACCEPT results recorded in a trace.

- **Value**: Path of a trace file written with `COB_BEHAVIOR_TRACE`
- **Example**: `COB_BEHAVIOR_REPLAY=expected.jsonl`
- **Purpose**: Each ACCEPT statement (including `FROM DATE`, `TIME`, `ENVIRONMENT`, `COMMAND-LINE` and `ARGUMENT-VALUE`) returns the next recorded result instead of reading live input, so that dates, times and other run-dependent input are the same in the two runs being compared. The received data is restored, and so is the exception code if the recorded ACCEPT raised one.
- **Note**: If the input source or the length of the receiving item does not match the next recorded result, or the recorded results run out, a warning is printed to standard error and live input is read from then on. Intrinsic functions such as `FUNCTION CURRENT-DATE` and `FUNCTION RANDOM` are not replayed.
