Thank you for your interest in contributing to Hagane COBOL.
A summary of how to contribute is below.

# Issues

Although any topics related to Hagane COBOL can be posted in [Issues](https://github.com/yutaro-sakamoto/Hagane-COBOL/issues), please submit ones written in English or Japanese.

# Pull Requests

We will check pull requests that passed all CI checks running both tests and static code analysis.
The static analysis checks whether C and Java source files are formatted using [clang-format](https://clang.llvm.org/docs/ClangFormat.html) and [google-java-format](https://github.com/google/google-java-format) respectively, and whether [PMD](https://pmd.github.io/) finds no error and warning in Java source files.

Before you submit pull requests, you should run `./format` in order to format files in this repository.

The below sections describe how to setup and run static code analysis.

## Setup Development Environment

We strongly recommend using [Visual Studio Code with Dev Containers](https://code.visualstudio.com/docs/devcontainers/containers) for a consistent development environment. Follow the steps below to set up your development environment.

1. Install [Docker](https://www.docker.com/get-started) on your machine.
1. Install [Visual Studio Code](https://code.visualstudio.com/).
1. Install the [Remote - Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers) extension in Visual Studio Code.
1. Clone the repository.
1. Open the repository in Visual Studio Code.
1. Press `Ctrl+Shift+P` and Select `Dev Containers: Reopen in Container`.
1. Wait for the DevContainer to start up and the build to complete. It may take several minutes to complete this process.
1. (Optional) Press `Ctrl+Shift+@` to open a new terminal of Visual Studio code.
1. (Optional) [Setup credentials for git](https://code.visualstudio.com/remote/advancedcontainers/sharing-git-credentials).

## Run tests

CI builds Hagane COBOL and runs the Linux tests with [`./local-ci`](local-ci) in the top directory, and you can run the same tests on your own Linux machine with it.
It copies the work tree (including uncommitted changes and untracked files that are not ignored) to `.local-ci/`, builds the Shift_JIS and UTF-8 compilers there, and runs the selected tasks in parallel, so the build in your work tree and `local/` are left untouched.
The tasks are the autotest suites (`test:sjis:*`, `test:utf8:*`), NIST COBOL85 (`nist:*`), the ESQL tests (`esql:*`), the unit tests of libcobj (`unit:libcobj`), the Spring Boot smoke test (`smoke:spring-boot`) and the linters (`lint:*`).

```
./local-ci -l                        # list the tasks
./local-ci 'test:sjis:run' 'lint:*'  # run the tasks matching the patterns
./local-ci -x 'nist:*'               # run all tasks except the matching ones
./local-ci --clean                   # delete .local-ci/
```

Running all tasks takes a long time, so a practical flow is to run the tasks related to your change before pushing and leave the full set to CI.
See the comment at the top of the script (`./local-ci -h`) for all options such as `-j`, `-t` and `--shard`.
The log of each task is written to `.local-ci/logs/<task name with ':' replaced by '_'>.log`, and the details of failed autotest cases stay in `.local-ci/tree-{sjis,utf8}/tests/<suite>.dir/`.

Notes:

* The ESQL tests start a private PostgreSQL server with `initdb` and `pg_ctl`, so the PostgreSQL server binaries must be installed. Set `LOCAL_CI_PG_BIN` if they are not found automatically.
  Without PostgreSQL, `./local-ci` warns at startup and reports the `esql:*` tasks as `SKIP` without failing the run (unless `LOCAL_CI_STRICT=1`, which CI sets). To leave out the ESQL tasks and the PostgreSQL startup on purpose, pass `--no-esql` (e.g. `./local-ci --no-esql -x 'nist:*'`); `LOCAL_CI_PG_BIN=none` also makes `./local-ci` treat PostgreSQL as missing.
* Without Docker, `unit:libcobj` skips the test classes that use Testcontainers and the coverage verification.
* `test:utf8:cobol_utf8` is skipped if `nkf` is not installed.
* `esql:sjis:esql-sqlca` fails if something listens on `localhost:5432`.
* The results of `lint:cppcheck` depend on the cppcheck version (CI uses the one from EPEL on AlmaLinux 9), and `lint:javadoc` fails on any javadoc warning, so these two may fail locally without a problem in your change.

The Windows CI runs the tests in three jobs (`windows-test (other-1)`, `windows-test (other-2)` and `windows-test (nist-esql)`), each with [`win/run-tests.sh`](win/run-tests.sh). The same script runs the tests on your own Windows machine in Git Bash; see [tests/README.md](tests/README.md#running-tests-on-windows).

If you change `local-ci` or `win/run-tests.sh`, run their tests in [`ci-tests/`](ci-tests) and add tests for the behavior you changed: `bash ci-tests/local-ci.test.sh` (Linux only) and `bash ci-tests/run-tests.test.sh` (Linux or Git Bash on Windows). They run the real scripts with fake tasks and suites, need no build and take about two and a half minutes; `T_FILTER='<pattern>'` runs only the test functions whose names match. CI runs them, together with `shellcheck --severity=error` on the scripts, in the `test-runners` jobs (`.github/workflows/test-runners.yml`).

## Run static analysis

> [!CAUTION]
> Since the behavior of these tools may differ from the one in other operatins systems, we recommend that you run `./format` in Visual Studio Code with Dev Containers described in the previous section.

### check with clang-format and google-java-format

Run `./format` in the top directory of Hagane COBOL.
If you want to make sure all files are formatted, run `./check-format` in the top directory of Hagane COBOL.

`./local-ci 'lint:*'` runs all the static analysis checks that CI runs (clang-format, cppcheck, spotless, SpotBugs, PMD, javadoc and the check for missing javadoc) at once.

### PMD

Run the following command in libcobj/ directory:
```
./gradlew pmdMain
```

## Website

The source of the [website](https://haganecobol.org/) is in `website/` and is built with [VitePress](https://vitepress.dev/) (English pages at `website/`, Japanese pages at `website/ja/`).
It is built by CI on every pull request and push, and deployed to GitHub Pages whenever `main` is updated.
To preview it locally with Node.js installed (CI uses Node.js 22), run the following commands:
```
cd website
npm ci
npm run dev
```

`npm run build` generates the static site in `website/.vitepress/dist/`, and `npm run preview` serves the built site.
The Javadoc of libcobj is added to the site only by CI, so it is not included in a local build.
The English Javadoc is served under `/javadoc/libcobj/` and the Japanese one under `/ja/javadoc/libcobj/`.

`website/public/language.js`, loaded by both the website and the Javadoc, handles the language.
It remembers the language the visitor switches to (in `localStorage` under the key `hagane-cobol-language`). When a visitor comes from outside the site to the English top page (`/` or `/javadoc/libcobj/`), it moves to the Japanese one if the visitor chose Japanese before or, without a choice, if the browser prefers Japanese. Other pages are never redirected, so that pages opened from search results or shared links stay in their language and search engines index both languages (the VitePress pages also declare each other with `hreflang`).
It finds the page in the other language by adding or removing the `/ja` prefix of the path (`/x` and `/ja/x`), so every page must exist in both languages at mirrored paths.
When you add, move, or remove a page in `website/`, do the same in `website/ja/`.

The logo and icons (favicon, logo, social media images) are in `website/public/brand/`. They are licensed under CC BY 4.0, unlike the rest of the repository; see `website/public/brand/README.md` for the files, colors and usage guidelines.
Files in `website/public/` are served as they are and are not built as pages. Styles added to the default VitePress theme are in `website/.vitepress/theme/custom.css`.

## Javadoc of libcobj

The Javadoc comments in the libcobj sources are written in Japanese.
The English Javadoc is built from the translations in `libcobj/javadoc-i18n/en/`, which are keyed by the Japanese text.
Run the following commands in libcobj/ directory:
```
./gradlew javadoc                   # Japanese Javadoc (app/build/docs/javadoc/)
./gradlew javadocEn                 # English Javadoc (app/build/docs/javadoc-en/)
./gradlew syncJavadocTranslations   # add new or changed Javadoc texts to the translation files
./gradlew checkJavadocTranslations  # list untranslated texts and out-of-sync translation files
./gradlew testJavadocI18n           # run the unit tests of the translation tool
```

When you add or change Javadoc comments, run `./gradlew syncJavadocTranslations`, fill in the empty `en` entries, and run `./gradlew syncJavadocTranslations` again.
CI fails if any Japanese text in the Javadoc has no English translation, or if the translation files are out of sync with the sources.
To run the same check locally, use `./gradlew checkJavadocTranslations -PfailOnMissingTranslation`.
See [libcobj/javadoc-i18n/README.md](./libcobj/javadoc-i18n/README.md) for details.
