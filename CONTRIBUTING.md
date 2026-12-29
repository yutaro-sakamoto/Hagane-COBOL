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
1. Install the [Dev Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers) extension in Visual Studio Code.
1. Clone the repository.
1. Open the repository in Visual Studio Code.
1. Press `Ctrl+Shift+P` and Select `Dev Containers: Reopen in Container`.
1. Select `Hagane COBOL development`. (The `Hagane COBOL playground` ones are for trying the released version.)
1. Wait for the dev container to be built and to start up. It may take several minutes to complete this process.
1. (Optional) Press `Ctrl+Shift+@` to open a new terminal of Visual Studio code.
1. (Optional) [Setup credentials for git](https://code.visualstudio.com/remote/advancedcontainers/sharing-git-credentials).

The same environment also runs in your browser with GitHub Codespaces: [create a codespace](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL) of this repository, or of your fork at `https://codespaces.new/<your account>/Hagane-COBOL`, with the dev container configuration `Hagane COBOL development`.

In the dev container, build and install Hagane COBOL with the following commands. `CLASSPATH` is already set to the installed `libcobj.jar`.

```
./configure
make
make install
```

## Run tests

CI runs the Linux tests with [`./test-all`](test-all) in the top directory, and you can run the same tests on your own Linux machine with it.
It copies the work tree (including uncommitted changes) to `.test-all/`, builds the Shift_JIS and UTF-8 compilers there and runs the selected tasks in parallel, so your work tree and `local/` are left untouched.

```
./test-all -l                            # list the tasks
./test-all 'test:sjis:run.*' 'nist:*:NC' # run the tasks matching the patterns
./test-all -x 'esql:*' -x 'pg:*'         # run all tasks except the ESQL tests
./test-all -f 'test:sjis:*'              # stop at the first failed task
```

Running all tasks takes a long time: run the tasks related to your change and leave the full set to CI. See `./test-all -h` for all options.
The logs are in `.test-all/logs/`. The ESQL tests need the PostgreSQL server binaries (`initdb`, `pg_ctl`), and `unit:libcobj` needs Docker; without them, these tasks are skipped.
test-all builds Hagane COBOL and runs Gradle with the JDK of `JAVA_HOME` (or `PATH`), which must be JDK 17 or later. To run the tests on another Java, as CI does with Java 11, set `TEST_ALL_TEST_JAVA_HOME` to its home directory: it only switches the JVM that runs the tests, including the unit tests of `unit:libcobj`, while Gradle itself keeps running on the JDK 17+. The unit tests use JUnit 6 (Java 17 or later) by default, but when this variable is set they are compiled for Java 11 with JUnit 5, so write them with only the Java 11 API and the JUnit API that both versions have.

The Linux CI jobs run in container images built from [`ci/images/`](ci/images). To add a package, change `install-deps.sh` there; see [ci/images/README.md](ci/images/README.md).
CI also fails if the coverage of libcobj by its unit tests is below 80% of the lines (C0) or 70% of the branches (C1), or below the limit of a package: see `jacocoTestCoverageVerification` of [`libcobj/app/build.gradle.kts`](libcobj/app/build.gradle.kts). To check it locally, run `./gradlew test jacocoTestCoverageVerification` in `libcobj/` (it needs Docker); the report is `app/build/reports/jacoco/test/html/index.html`.
On Windows, the tests run with [`win/run-tests.sh`](win/run-tests.sh); see [tests/README.md](tests/README.md#running-tests-on-windows).

If you change `test-all` or `win/run-tests.sh`, run `bash ci-tests/test-all.test.sh` and `bash ci-tests/run-tests.test.sh`, and add tests for the behavior you changed.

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
