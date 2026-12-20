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

CI builds Hagane COBOL and runs the Linux tests with [`./test-all`](test-all) in the top directory, and you can run the same tests on your own Linux machine with it.
It copies the work tree (including uncommitted changes and untracked files that are not ignored) to `.test-all/`, builds the Shift_JIS and UTF-8 compilers there, and runs the selected tasks in parallel, so the build in your work tree and `local/` are left untouched.
The tasks are the autotest suites (`test:sjis:*`, `test:utf8:*`), NIST COBOL85 (`nist:*`), the ESQL tests (`esql:*`), the unit tests of libcobj (`unit:libcobj`) and the Spring Boot smoke test (`smoke:spring-boot`). The static analysis is not included; it runs in its own CI workflows.
Long suites are split into several tasks that each run a share of the tests: `run` is `test:sjis:run.1` and `test:sjis:run.2` (and the same for `utf8`), so select both with `'test:sjis:run.*'`; `'test:sjis:run'` matches no task.

```
./test-all -l                            # list the tasks
./test-all 'test:sjis:run.*' 'nist:*:NC' # run the tasks matching the patterns
./test-all -x 'nist:*'                   # run all tasks except the matching ones
./test-all -f 'test:sjis:*'              # stop everything at the first failed task
```

Running all tasks takes a long time, so a practical flow is to run the tasks related to your change before pushing and leave the full set to CI.
See the comment at the top of the script (`./test-all -h`) for all options such as `-j`, `-t`, `--shard` and `-f`/`--fail-fast`.
A pattern that matches no task is an error. The exit code is 0 if all tasks pass, 1 otherwise (tasks that could not run count as failures) and 2 for invalid options.
With `-f`/`--fail-fast`, `./test-all` stops the running tasks and exits with 1 as soon as a task fails (or is skipped, with `TEST_ALL_STRICT=1`); the summary lists the stopped tasks as `stopped (--fail-fast)` and the tasks not started as `did not run (pending)`, and counts both as failures. The log of each stopped task ends with `=== stopped by --fail-fast`. The CI does not use this option, so that a failed job shows all the failed tasks.
The log of each task is written to `.test-all/logs/<task name with ':' replaced by '_'>.log`, and the details of failed autotest cases stay in `.test-all/tree-{sjis,utf8}/tests/<suite>.dir/` (for part K of a split suite, `.test-all/tree-{sjis,utf8}/tests/<suite>.pK/<suite>.dir/`).
You can delete `.test-all/` with `rm -rf .test-all` when no run is active.

Notes:

* The ESQL tests start a private PostgreSQL server with `initdb` and `pg_ctl`, so the PostgreSQL server binaries must be installed. Set `TEST_ALL_PG_BIN` if they are not found automatically.
  Without PostgreSQL, `./test-all` warns at startup and reports the `esql:*` tasks as `SKIP` without failing the run (unless `TEST_ALL_STRICT=1`, which CI sets). To leave out the ESQL tasks and the PostgreSQL startup on purpose, pass `-x 'esql:*' -x 'pg:*'` (e.g. `./test-all -x 'esql:*' -x 'pg:*' -x 'nist:*'`).
* Without Docker, `unit:libcobj` is reported as `SKIP`, since some of its tests use Testcontainers.
* `test:utf8:cobol_utf8` is skipped if `nkf` is not installed.
* `esql:sjis:esql-sqlca` fails if something listens on `localhost:5432`.

The Linux CI jobs run in container images that have the packages the build, the tests and the static analysis need already installed. They are built from [`ci/images/`](ci/images), whose `install-deps.sh` in each directory lists the packages (`ci/images/static-analysis/install-deps.sh` for the static analysis); to add a package, change that script, and the next CI run builds a new image. See [ci/images/README.md](ci/images/README.md).

The Windows CI runs the tests in four jobs (`windows-test (1)` to `windows-test (4)`), each with [`win/run-tests.sh`](win/run-tests.sh). The same script runs the tests on your own Windows machine in Git Bash; see [tests/README.md](tests/README.md#running-tests-on-windows).

If you change `test-all` or `win/run-tests.sh`, run their tests in [`ci-tests/`](ci-tests) and add tests for the behavior you changed: `bash ci-tests/test-all.test.sh` (Linux only) and `bash ci-tests/run-tests.test.sh` (Linux or Git Bash on Windows). They run the real scripts with fake tasks and suites, need no build and take about two and a half minutes; `T_FILTER='<pattern>'` runs only the test functions whose names match. CI runs them, together with `shellcheck --severity=error` on the scripts, in the `test-runners` jobs (`.github/workflows/test-runners.yml`).

## Run static analysis

> [!CAUTION]
> Since the behavior of these tools may differ from the one in other operatins systems, we recommend that you run `./format` in Visual Studio Code with Dev Containers described in the previous section.

### check with clang-format and google-java-format

Run `./format` in the top directory of Hagane COBOL.
If you want to make sure all files are formatted, run `./check-format` in the top directory of Hagane COBOL.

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
