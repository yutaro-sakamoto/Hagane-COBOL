# How to run the NIST CCVS85 (aka. ANSI85) Test Suite

**NOTE** It is expected that WARNING messages appear when running the test.

**NOTE** The test driver is written in POSIX shell, so a POSIX shell (`sh`) and `awk` are required to run these tests.
On Windows, run the driver from a POSIX shell environment such as Git Bash or MSYS2.

**NOTE** This test can take a long time depending on your hardware.

The final command of the the test is a diff between expected results and actual results.
ie. diff summary.txt summary.log.


1. Run the test suite:

```shell
	cd tests/cobol85
	make test
```

2. Test report summary will be put in summary.log.

3. The default configuration tests are NC SM IC SQ RL IX ST SG OB IF

# Make Options

- `make test`: run the test suite
- `make test-extra`: run the extra test suite
- `make save`: save test reports in *.txt
- `make diff`: diff from *.txt to the last reports
- `make clean`: remove built files

# Test Driver Scripts

The test suite is driven by the following POSIX shell scripts.

- `report.sh`: run the test programs of one module directory and write the result table to `report.txt`.
  It is invoked by `make test` in each module directory (`sh ../report.sh`).
  All COBOL sources of the module are compiled with a single `cobj` invocation so that `javac` runs only once.
  If the batch compilation fails, the sources are compiled one by one so that a compile error is still reported per program.
  Extra options given to the script (`sh ../report.sh [extra-cobj-options]`) are passed through to `cobj`.
- `summary.sh`: print the summary table of the given modules. Used as `sh summary.sh MODULE... > summary.log`.
- `expand.sh`: expand the NIST test suite archive into the per-module directories. Used as `sh expand.sh newcob.val`.

# Test Modules

Core tests:

* `NC`: COBOL nucleus tests
* `SM`: COPY sentence tests
* `IC`: CALL sentence tests

File I-O tests:

* `SQ`: Sequential file I-O tests
* `RL`: Relative file I-O tests
* `IX`: Indexed file I-O tests
* `ST`: SORT sentence tests

Advanced facilities:

* `IF`: Intrinsic Function tests
* `SG`: Segment tests
* `OB`: Obsolete facilities tests

Extra tests:

* `CM`: COMMUNICATION SECTION tests
* `DB`: Debugging facilities tests
* `RW`: REPORT SECTION tests

# Programs that need an operator

`OBNC1M` tests `STOP literal`, which displays a message and waits for the operator.
`report.sh` plays the operator: it continues the program at the first 8 `STOP` statements and kills it at the last one (`OPERATOR KILL OBNC1`).
If the program does not wait there, it writes a second report with a failure, which is then the one that is counted.

# Skipped Programs

`report.sh` neither compiles nor runs the programs listed in `is_skipped`.
They are reported as `----- test skipped -----` in `report.txt` and are not counted in the summary.
The programs and the reasons are as follows.

## Programs that use GLOBAL with contained programs

These programs consist of a containing program and contained programs (nested programs).
Hagane COBOL generates a separate Java class for each program, and the GLOBAL items of the containing program are not shared with the contained programs.

| Program | Problem |
|---|---|
| `IC228A` | The program can be compiled and run, but 4 tests fail because a GLOBAL data item updated in a contained program is not seen by the containing program |
| `IC233A`, `IC234A` | A GLOBAL file and a `USE GLOBAL` declarative of the containing program are not visible in the contained program, so the generated Java code cannot be compiled |

## Programs that test the FIPS flagger

The programs that match the pattern `??[34]0*` (for example `NC302M`, `SQ401M`, `IF402M`) are the level 3 and 4 programs of each module.
They test the FIPS flagger: each of them uses obsolete, nonconforming or higher-subset features on purpose, and the expected result is a flagging message from the compiler for each of these features (the source contains comments such as `MESSAGE EXPECTED FOR ABOVE STATEMENT`).
Their result is checked by reading the compiler listing, not by pass/fail counts at runtime.
Hagane COBOL does not have a FIPS flagger, so these programs are skipped.
The pattern matches the following programs:

* Main modules: `NC302M`, `NC303M`, `NC401M`, `SM301M`, `SM401M`, `IC401M`, `SQ302M`, `SQ303M`, `SQ401M`, `RL301M`, `RL302M`, `RL401M`, `IX301M`, `IX302M`, `IX401M`, `ST301M`, `SG302M`, `SG303M`, `SG401M`, `IF401M`, `IF402M`, `IF403M`
* Extra modules: `CM303M`, `CM401M`, `DB301M`, `DB302M`, `DB303M`, `DB304M`, `DB305M`, `RW301M`, `RW302M`

## Programs that are no longer skipped

The following programs were skipped in the past (in the `report.pl` inherited from opensource COBOL), but are now run:

| Program | Former reason |
|---|---|
| `NC127A` | Its PROGRAM-ID is written in lower case (`nc127A`), so the class to run is not `NC127A`. `report.sh` now runs the class whose name matches the file name ignoring case |
| `NC219A` | No problem was found; all tests pass |
| `SQ207M` | Tests the vertical positioning of printer output. The 8 tests must be checked by inspecting the output, so they are counted as Inspect |
| `IC222A` | `CALL ... ON EXCEPTION` / `ON OVERFLOW` was ignored and the program stopped when the called program did not exist (fixed in `cobj`) |
| `IC223A`-`IC227A`, `IC235A`, `IC237A` | When a source file contained several programs, the Java class of a program also declared the data items of the other programs, and the generated code could not be compiled. In addition, when such source files were compiled together with `-jar`, some of the jar files were not created (both fixed in `cobj`) |
| `SG102A`, `SG103A`, `SG201A`, `SG202A`, `SG203A`, `OBNC2M` | They use the ALTER statement, which `cobj` rejected (now supported, including the initial state of independent segments). `SG203A` also needed a fix of `PERFORM ... THRU` a section that is entered by `GO TO` one of its paragraphs |
| `OBNC1M` | It uses `STOP literal`, which did nothing, and `STOP` with a figurative constant (`STOP QUOTE`, `STOP ZERO`), which `cobj` rejected (both now supported) |
