Hagane COBOL 3.1.0 can read and write the variable-length `SEQUENTIAL` files of opensource COBOL and GnuCOBOL, and can be tried in the browser with GitHub Codespaces. It has no breaking changes: programs translated by 3.0.0 run with the `libcobj.jar` of 3.1.0 without being translated again.

## Added

- The environment variable [`COB_VARSEQ_FORMAT`](https://github.com/yutaro-sakamoto/Hagane-COBOL/blob/main/doc/environment_variables.md#cob_varseq_format) selects the form of the record length in `SEQUENTIAL` files of variable-length records, as in GnuCOBOL. `COB_VARSEQ_FORMAT=0` reads and writes the files of opensource COBOL and GnuCOBOL. The default is `1`, the form used so far, so existing files stay readable. If the variable is already set for GnuCOBOL, it now also applies to Hagane COBOL. (#251)
- Hagane COBOL can be tried in the browser with [GitHub Codespaces](https://haganecobol.org/guide/codespaces), without installing anything. There is one environment for Shift_JIS source code and one for UTF-8. (#252)
- The Docker image tag `latest-utf8` always points to the latest release of the compiler for UTF-8 source code, as `latest` does for Shift_JIS. (#252)

## Removed

- The `configure` option `--with-varseq`, which had no effect. Use `COB_VARSEQ_FORMAT` instead. (#251)

## Others

- The dev container for developing Hagane COBOL runs translated programs again, and has the tools that `./format` and `./test-all` need. (#252)
