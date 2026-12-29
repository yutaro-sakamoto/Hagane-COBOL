# Configuration Parameters Reference

This document describes the parameters you can set in a Hagane COBOL
compiler configuration file, and how to pick a configuration file when
compiling.

## Configuration files

When Hagane COBOL is installed, the default configuration file is placed at
`<prefix>/share/hagane-cobol-<version>/config/default.conf` and is loaded
automatically at compile time. `<prefix>` is the directory given to
`configure --prefix` (`/usr/local` if it is omitted). You can use a different
file with the `-conf=<file>` option, or pick one of the installed dialect files
with `-std=<name>`, which loads `<name>.conf` from the same directory.

These files are installed, so `-std` can select them:

- `default.conf`
- `bs2000.conf`
- `cobol85.conf`
- `cobol2002.conf`
- `ibm.conf`
- `mf.conf`
- `mvs.conf`

These files are only in the `config/` directory of the source code. They are
not installed, so use them with `-conf=<file>`:

- `boundary-limit.conf`
- `default-en.conf`
- `default-jp.conf`
- `jp-compat.conf`

Most of them define the same parameters as `default.conf` with different
values; each file corresponds to the dialect in its name. A handful of
parameters, such as `not-reserved`, only appear in some files (`mvs.conf`, for
example). The default values in the table below come from `default.conf`.

A dialect file usually starts with `include "default.conf"` and then overrides
only the parameters it cares about. For example `ibm.conf` inherits everything
from `default.conf` and then sets `assign-clause: ibm`,
`binary-size: 2-4-8`, `perform-osvs: yes`, and so on.

## Syntax support levels

Some parameters take one of these values, which control whether the compiler
accepts, warns about, or rejects a particular syntax construct. In the messages,
`xxx` is the construct and `name` is the value of the `name` parameter.

| Level           | Construct    | Message |
|-----------------|--------------|---------|
| `ok`            | accepted     | none |
| `warning`       | accepted     | none (same as `ok`) |
| `archaic`       | accepted     | warning `xxx is archaic in name`, only with `-Warchaic` or `-W` |
| `obsolete`      | accepted     | warning `xxx is obsolete in name`, only with `-Wobsolete` or `-W` |
| `skip`          | not accepted | none |
| `ignore`        | not accepted | warning `xxx ignored` |
| `error`         | not accepted | none (same as `skip`) |
| `unconformable` | not accepted | error `xxx does not conform to name`; the compilation fails |

What happens to a construct that is not accepted depends on the construct:

- Many clauses, such as `MEMORY SIZE`, have no effect on the program at any
  level, so with `skip`, `ignore` and `error` the program still compiles.
- With `synchronized-clause`, the items are not aligned.
- With `author-paragraph`, `next-sentence-phrase` and `top-level-occurs-clause`,
  the program does not compile, because another error follows.

`move-noninteger-to-alphanumeric` does not follow this table; see its
description below.

## Parameter list

| No | Parameter | Values | Default | Description | Notes |
|----|-----------|--------|---------|-------------|-------|
| 1  | `name` | any string | `OpenCOBOL` | Name of the configuration | |
| 2  | `tab-width` | integer | `8` | Number of spaces a tab character expands to | unstable |
| 3  | `text-column` | integer | `72` | Last source column that is read | |
| 4  | `default-organization` | `record-sequential`, `line-sequential` | `record-sequential` | Organization used when `SELECT` does not specify `ORGANIZATION` | |
| 5  | `assign-clause` | `mf`, `ibm`, `jph1` | `mf` | Which `ASSIGN` clause syntax is accepted in `SELECT` | unstable; `cobol2002` is rejected as not supported |
| 6  | `filename-mapping` | `yes`, `no` | `yes` | Resolve file names from environment variables at run time | |
| 7  | `pretty-display` | `yes`, `no` | `yes` | Display format for `USAGE BINARY` data items | not implemented: the setting has no effect |
| 8  | `auto-initialize` | `yes`, `no` | `yes` | Initialize `WORKING-STORAGE` items even when no `VALUE` clause is given | |
| 9  | `complex-odo` | `yes`, `no` | `no` | Allow `OCCURS ... DEPENDING ON` inside a group item (not only first/last) | |
| 10 | `indirect-redefines` | `yes`, `no` | `no` | Allow multi-level `REDEFINES` | |
| 11 | `binary-size` | `2-4-8`, `1-2-4-8`, `1--8` | `1-2-4-8` | Byte allocation for `PIC 9(n) BINARY` | |
| 12 | `binary-truncate` | `yes`, `no` | `yes` | `yes` truncates a value stored in a binary item to the number of digits in its `PICTURE`. `no` can keep a larger value that fits in the bytes of the item | unstable; `-fnotrunc` sets it to `no`. A `MOVE` of a literal may keep a larger value even with `yes` |
| 13 | `binary-byteorder` | `big-endian`, `little-endian` | `big-endian` | Byte order for binary items | `little-endian` is accepted, but the data stays big-endian |
| 14 | `abort-on-io-exception` | `any`, `fatal`, `never` | `any` | Error handling level for file operations; affects the generated Java | |
| 15 | `larger-redefines-ok` | `yes`, `no` | `no` | Allow a `REDEFINES` item to be larger than the item it redefines | |
| 16 | `relaxed-syntax-check` | `yes`, `no` | `no` | Allow MF-style syntax: omitting `INPUT-OUTPUT SECTION`, omitting `FILE SECTION`, and `PIC X(n) REDEFINES` | |
| 17 | `perform-osvs` | `yes`, `no` | `no` | Enable the IBM OS/VS COBOL dialect (different `PERFORM` behaviour) | not implemented: the setting has no effect |
| 18 | `sticky-linkage` | `yes`, `no` | `no` | Keep `LINKAGE SECTION` data between `CALL`s instead of reinitializing | not implemented: parameters omitted in a later `CALL` do not keep their data |
| 19 | `assign_external` | `yes`, `no` | `no` | Treat every `ASSIGN` clause as if `EXTERNAL` was specified | same as the `-assign_external` compile option |
| 20 | `relax-level-hierarchy` | `yes`, `no` | `no` | Allow level numbers that do not increase consistently | |
| 21 | `author-paragraph` | support level | `obsolete` | Whether the `AUTHOR` paragraph is accepted | also applies to `DATE-WRITTEN`, `DATE-MODIFIED`, `DATE-COMPILED`, `INSTALLATION`, `REMARKS` and `SECURITY` |
| 22 | `memory-size-clause` | support level | `obsolete` | Whether `MEMORY SIZE` in `OBJECT-COMPUTER` is accepted | |
| 23 | `multiple-file-tape-clause` | support level | `obsolete` | Whether `MULTIPLE FILE TAPE` in `I-O CONTROL` is accepted | |
| 24 | `label-records-clause` | support level | `obsolete` | Whether `LABEL RECORDS` in an `FD` entry is accepted | |
| 25 | `value-of-clause` | support level | `obsolete` | Whether `VALUE OF {WORD}` in an `FD` entry is accepted | |
| 26 | `data-records-clause` | support level | `obsolete` | Whether `DATA RECORD` in an `FD` entry is accepted | |
| 27 | `top-level-occurs-clause` | support level | `skip` | Whether `OCCURS` on 01 and 77 level items is accepted | an error by default; use `ok` to allow it |
| 28 | `synchronized-clause` | support level | `ok` | Whether `SYNCHRONIZED` in a data definition is accepted | |
| 29 | `goto-statement-without-name` | support level | `obsolete` | Whether a `GO TO` with no target is accepted | |
| 30 | `stop-literal-statement` | support level | `obsolete` | Whether `STOP LITERAL` is accepted | the statement is not implemented: it compiles, but does nothing |
| 31 | `debugging-line` | support level | `obsolete` | Whether `WITH DEBUGGING MODE` in `SOURCE-COMPUTER` is accepted | |
| 32 | `padding-character-clause` | support level | `obsolete` | Whether `PADDING CHARACTER` in `SELECT` is accepted | |
| 33 | `next-sentence-phrase` | support level | `archaic` | Whether `NEXT SENTENCE` is accepted | |
| 34 | `eject-statement` | support level | `skip` | Whether `EJECT` is accepted | the word is treated as a comment; also applies to `SKIP1`, `SKIP2` and `SKIP3` |
| 35 | `entry-statement` | support level | `obsolete` | Whether `ENTRY` is accepted | the statement is not implemented: it compiles, but a `CALL` of the entry name fails at run time |
| 36 | `move-noninteger-to-alphanumeric` | support level | `error` | Whether moving a non-integer (e.g. decimal) to an alphanumeric item is accepted | `error` is a compile error; every other level accepts it with a warning |
| 37 | `odo-without-to` | support level | `ok` | Whether `OCCURS ... DEPENDING ON` without a `TO` maximum raises an error | |
| 38 | `default-currency-symbol` | any single character | `$` | Default currency symbol | |
| 39 | `max-alpha-character-data-size` | integer | `2147483647` | Maximum size for `PIC X` | |
| 40 | `max-sjis-character-data-size` | integer | `1073741823` | Maximum size for `PIC N` (Shift-JIS) | |
| 41 | `max-utf8-character-data-size` | integer | `715827882` | Maximum size for `PIC N` (UTF-8) | |
| 42 | `c89-identifier-length-check` | `yes`, `no` | `no` | Warn when a `PROGRAM-ID` exceeds 31 characters | has little effect: a `PROGRAM-ID` of 32 characters or more is an error at either setting |
| 43 | `allow-end-program-with-wrong-name` | `yes`, `no` | `no` | Allow `END PROGRAM` to name a different program than `PROGRAM-ID` | |
| 44 | `allow-missing-also-clause-in-evaluate` | `yes`, `no` | `no` | Allow omitting `ALSO` in an `EVALUATE` condition | |
| 45 | `allow-empty-imperative-statement` | `yes`, `no` | `no` | Allow an empty imperative statement in `IF`/`EVALUATE` | |
| 46 | `enable-program-status-register` | `yes`, `no` | `no` | Enable the `PROGRAM-STATUS` special register | |
| 47 | `enable-sort-status-register` | `yes`, `no` | `no` | Enable the `SORT-STATUS` special register | |
| 48 | `enable-special-names-argument-clause` | `yes`, `no` | `no` | Enable `ARGUMENT-NUMBER` and `ARGUMENT-VALUE` in `SPECIAL-NAMES` | |
| 49 | `enable-special-names-environment-clause` | `yes`, `no` | `no` | Enable `ENVIRONMENT-NAME` and `ENVIRONMENT-VALUE` in `SPECIAL-NAMES` | |
| 50 | `enable-leng-intrinsic-function` | `yes`, `no` | `no` | Enable the `FUNCTION LENG` intrinsic function | |
| 51 | `enable-length-an-intrinsic-function` | `yes`, `no` | `no` | Enable the `FUNCTION LENGTH-AN` intrinsic function | |
| 52 | `enable-national-intrinsic-function` | `yes`, `no` | `no` | Enable the `FUNCTION NATIONAL` intrinsic function | |
| 53 | `use-invalidkey-handler-on-status34` | `yes`, `no` | `no` | Enable `INVALID KEY` on `READ`/`WRITE` of SAM files | |
| 54 | `cobol68-copy-in-data-description` | `yes`, `no` | `no` | Allow COBOL68-style `COPY` in `DATA DIVISION` | |
| 55 | `switch-no-mnemonic` | `yes`, `no` | `no` | Allow referencing a `SPECIAL-NAMES` switch without its mnemonic name | |
| 56 | `allow-is-in-sort-key-spec` | `yes`, `no` | `no` | Allow `KEY IS` in a `SORT` key specification | |
| 57 | `allow-search-key-in-rhs` | `yes`, `no` | `no` | Allow a key item on the right-hand side of a `SEARCH ALL` condition | |
| 58 | `ignore-invalid-record-contains` | `yes`, `no` | `no` | Ignore the record length limit from `RECORD CONTAINS` in an `FD` entry | |
| 59 | `enable-zero-division-error` | `yes`, `no` | `no` | Report a division by zero as an error: at compile time if the divisor is the literal zero, otherwise by ending the program at run time | at run time, only for `DIVIDE` and `COMPUTE` without `ON SIZE ERROR` |
| 60 | `enable-check-subscript-out-of-bounds` | `yes`, `no` | `no` | Check subscripts at run time, and end the program with an error when one is out of the range of `OCCURS` (or of the current size with `DEPENDING ON`) | |
| 61 | `enable-expect-numeric-error` | `yes`, `no` | `no` | Report a move of non-numeric data to a numeric item as an error: at compile time for a literal, at run time for a data item | |
| 62 | `enable-expect-compute-string-error` | `yes`, `no` | `no` | End the program with an error at run time when an item used in arithmetic holds non-numeric data | unstable |

## Other parameters

Two parameters are handled separately from the table above:

- `include "file"` — loads another configuration file. Dialect files use this
  to inherit from `default.conf`.
- `not-reserved` — removes a word from the reserved word list (case
  insensitive). It appears in some dialect files, such as `mvs.conf`.
