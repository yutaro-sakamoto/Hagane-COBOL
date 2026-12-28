Hagane COBOL 3.0.0 introduces machine-readable compiler diagnostics: `cobj` can now report errors and warnings in the SARIF 2.1.0 format. It also requires Java 11 or later and fixes several differences from the expected COBOL behavior, some of which change the results of existing programs, so read the breaking changes before upgrading.

## Highlight: SARIF diagnostics

CI pipelines, editors and other tools can now read the diagnostics of `cobj` without parsing text. See [Usage](https://haganecobol.org/guide/usage#machine-readable-diagnostics-sarif) for an example. (#131, #133, #137)

- `-fdiagnostics-format=sarif` writes a SARIF document to the standard error instead of the text output.
- `-fdiagnostics-sarif-file=<file>` writes the document to a file and leaves the output on the standard error as it is.
- Every kind of diagnostic has a stable ID, such as `HGC4001` (`undefined-name`), that does not change between versions, so tools can filter by ID instead of parsing messages.
- Diagnostics carry the file (the copybook, if the error is in one), the line and, in the PROCEDURE DIVISION, the program, section and paragraph. Japanese text is written in UTF-8 also by the Shift_JIS build.
- The default text output is unchanged.

This feature was proposed and developed by @LuisCastellanos-dev (#131, #133), from the inventory of every message `cobj` prints and the design of the IDs to the implementation and its tests. Thank you, Luis, for the idea, the careful design and the thorough work that made it the centerpiece of this release!

## Breaking Changes

- **Java 11 or later is required** to run `libcobj.jar` and the translated programs, and JDK 17 or later to build Hagane COBOL from source. (#149)
- **`RETURN-CODE` is now the exit code of the process also when the main program ends with `GOBACK`, `EXIT PROGRAM` or by reaching its end.** It used to be 0 unless `enable-program-status-register` was `yes`, so check the jobs that test the exit code. (#243)
- **`ADD` and `SUBTRACT` without `ON SIZE ERROR` now truncate the high-order digits when a `USAGE DISPLAY` item overflows**, as `COMPUTE` does, instead of keeping the old value: adding 20 to 99 in `PIC 9(2)` gives 19. With `ON SIZE ERROR`, an overflow that changes the sign, such as 50 - 1000 in `PIC S9(2)`, is now detected. (#128)
- **The positions of `$`, `+` and `-` in numeric-edited items are corrected.** A single symbol stays at its position, only repeated symbols float, and a sign before a currency symbol keeps its order: 5 is `$     5.00` in `PIC $ZZ,ZZ9.99` (was `     $5.00`) and `+$00,005.00` in `PIC +$99,999.99` (was `$+00,005.00`). A single symbol also no longer holds a digit, so a value that is too large loses its high-order digits: 100000 in `PIC +$99,999.99` is `+$00,000.00` (was `+100,000.00`). (#247)
- The version key in the JSON files of `cobj -info-json-dir` is renamed from `opensourcecobol4j_version` to `hagane_cobol_version`. (#156)

Translate and compile your programs again after upgrading. The changes to `RETURN-CODE`, `CALL ... ON EXCEPTION` and literals that contain `X'00'` take effect only then, while the changes to `ADD`, `SUBTRACT`, `MOVE` and numeric-edited items are in `libcobj.jar` and also affect programs that are not translated again.

## Added

- libcobj is published to [Maven Central](https://central.sonatype.com/artifact/org.haganecobol/libcobj) as `org.haganecobol:libcobj`, so Maven and Gradle projects can use it without installing Hagane COBOL. (#124)
- The generated Java is easier to read: options passed to libcobj are written as named constants, such as `CobolFile.COB_ORG_INDEXED`, instead of numbers. (#118, #127)

## Bug Fixes

- `CALL ... ON EXCEPTION` / `ON OVERFLOW` runs its statements when a dynamically called program does not exist, instead of ending the run unit. (#148)
- Source files that contain several programs: items with the same name no longer cause Java compilation errors, and `-jar` no longer leaves out programs when several such files are compiled together. (#148)
- `PERFORM VARYING` a `COMP-3` item, and `ADD` to one with `-fnotrunc`, no longer give a wrong value when the sign changes. (#141)
- `SUBTRACT` of an integer from a `DISPLAY` item no longer generates Java that does not compile with `-fnotrunc`, `-std=ibm` or `-std=mf`. (#128)
- `MOVE` of a negative `COMP` or `COMP-5` item to an unsigned `DISPLAY` item stores the absolute value instead of zero. (#248)
- Minus zero in a `DISPLAY` item is equal to zero in comparisons and as a `SORT` key. (#241)
- Comparing an item with a literal of the same length that contains `X'00'` no longer throws `ArrayIndexOutOfBoundsException`. (#244)
- UTF-8 build: `HIGH-VALUE` in an `ALPHABET` clause no longer generates Java that does not compile. (#148)

## Others

- The Javadoc of libcobj is available in English and Japanese, and the members that had only a placeholder are documented. (#116, #117, #154)
- [SECURITY.md](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/SECURITY.md) explains how to report vulnerabilities privately. Thanks to @LuisCastellanos-dev. (#130)
- The Visual Studio solution is renamed to `win/hagane-cobol.sln`. (#156)
- Libraries bundled in `libcobj.jar` were updated: sqlite-jdbc 3.55.0.0, the PostgreSQL JDBC driver 42.7.15 and org.json 20261213. (#132, #158, #159)
- The build and test tools were updated too, including updates that had been on hold, such as Gradle 9. (#119, #120, #123, #129, #146, #149, #157, #162)
- More unit tests of libcobj were added, and the CI now requires a line coverage of 80% and a branch coverage of 70%. (#163, #165)
- The CI runs faster and is more stable. (#67, #136, #151, #153, #164)
