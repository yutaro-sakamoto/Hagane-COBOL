<h1>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="website/public/brand/logo-dark.svg">
    <img src="website/public/brand/logo.svg" alt="Hagane COBOL" height="64">
  </picture>
</h1>

[日本語版README](./README_JP.md)

"Hagane COBOL" is a COBOL compiler that translates COBOL programs to Java programs.
This compiler is deeply inspired by ["opensource COBOL"](https://github.com/opensourcecobol/opensource-cobol) which translates COBOL programs to C programs.
(In fact, this repository contains a lot of source files of ["opensource COBOL"](https://github.com/opensourcecobol/opensource-cobol))

[CHANGELOG.md](./CHANGELOG.md) contains all notable changes.

The website of Hagane COBOL, with installation and usage guides and the API reference of `libcobj.jar`, is at <https://haganecobol.org/>.

## Try it in your browser

With a GitHub account, you can run Hagane COBOL in your browser with [GitHub Codespaces](https://github.com/features/codespaces), without installing anything.

| Encoding of the COBOL source code | |
| -- | -- |
| Shift_JIS | [![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground%2Fdevcontainer.json) |
| UTF-8 | [![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground-utf8%2Fdevcontainer.json) |

Click the button for the encoding of your COBOL source code (either one is fine if you only want to try the sample), create a codespace and wait until the editor opens. Then run the following commands in its terminal.

```bash
cd samples/playground/sjis # or samples/playground/utf8
cobj HELLO.cbl
java HELLO
```

GitHub provides personal accounts with [a monthly quota of free use](<https://docs.github.com/en/billing/concepts/product-billing/github-codespaces>). Usage beyond it is billed only if your account has a payment method; otherwise Codespaces stops until the next month.
[Delete the codespace](https://github.com/codespaces) when you no longer need it, because its storage also counts.
See [the website](https://haganecobol.org/guide/codespaces) for details.

## Run on AWS

[samples/aws-ecs-fargate](samples/aws-ecs-fargate/README.md) runs a COBOL batch with embedded SQL on Amazon ECS, AWS Fargate and Aurora PostgreSQL, with the infrastructure in Java (AWS CDK), a CI/CD pipeline on GitHub Actions, and traces with OpenTelemetry. You can see the traces of the same batch in the browser first: run `samples/playground/telemetry/run.sh` in the codespace. The traces need a version newer than 3.1.0.

## Renamed from opensource COBOL 4J

Hagane COBOL was formerly developed in this repository as a fork of
[opensource COBOL 4J](https://github.com/opensourcecobol/opensourcecobol4j).
Starting with version 1.0.0, it is released independently under the new name **Hagane COBOL**,
and the repository has moved from `yutaro-sakamoto/opensourcecobol4j` to
[yutaro-sakamoto/Hagane-COBOL](https://github.com/yutaro-sakamoto/Hagane-COBOL).

* Version numbers restart at 1.0.0. Hagane COBOL 1.0.0 is based on opensource COBOL 4J 2.1.0.
  See [CHANGELOG.md](./CHANGELOG.md#100---2026-10-01) for the changes from opensource COBOL 4J 2.1.0.
* In 1.0.0, the command names (`cobj`, `cobj-idx`, `cobj-api`), the runtime library `libcobj.jar`,
  the Java package `jp.osscons.opensourcecobol.libcobj`, and the install paths
  (`/usr/lib/opensourcecobol4j/libcobj.jar` and `C:\opensourcecobol4j`) were unchanged.
* Docker images are now published to GitHub Container Registry (`ghcr.io/yutaro-sakamoto/hagane-cobol`)
  instead of Docker Hub.

### Changes in 3.1.0

* The environment variable [`COB_VARSEQ_FORMAT`](./doc/environment_variables.md#cob_varseq_format) makes the variable-length `SEQUENTIAL` files of
  opensource COBOL and GnuCOBOL readable and writable.
* Programs translated by 3.0.0 do not have to be translated again.

See [CHANGELOG.md](./CHANGELOG.md) for details.

### Changes in 3.0.0

* `cobj` can report errors and warnings in the SARIF format. See [Machine-readable diagnostics](#machine-readable-diagnostics-sarif).
* Java 11 or later is required.
* The exit code of programs that end without `STOP RUN`, the result of `ADD` and `SUBTRACT` on overflow, and the output of
  numeric-edited items with `$`, `+` or `-` have changed. Check the programs and jobs that depend on them, and translate your programs again.

See [CHANGELOG.md](./CHANGELOG.md) for details.

### Changes in 2.0.0

In 2.0.0, the names inherited from opensource COBOL 4J were replaced by Hagane COBOL ones.
The command names and `libcobj.jar` are unchanged.

* The Java package of libcobj has changed from `jp.osscons.opensourcecobol.libcobj` to
  `org.haganecobol.libcobj` (and the Maven groupId from `jp.osscons.opensourcecobol` to `org.haganecobol`).
* The install paths have changed: `libcobj.jar` is installed as `/usr/lib/hagane-cobol/libcobj.jar`
  (formerly `/usr/lib/opensourcecobol4j/libcobj.jar`), and the Windows install directory is
  `C:\hagane-cobol` (formerly `C:\opensourcecobol4j`).
* The package name used by `configure` (the tarball and `share/` directory name) is now `hagane-cobol-2.0.0`.

If you upgrade from 1.0.0:

* Translate and compile your COBOL programs again. Java code that uses libcobj or generated programs
  directly must update its `import` statements.
* Update `CLASSPATH`, `PATH` and scripts that refer to the old install paths.
* `make install` does not remove the files installed by 1.0.0. Delete them by hand if they are no longer needed.

See [CHANGELOG.md](./CHANGELOG.md) for details.

## LICENSE

libcobj, the runtime libraries, are distributed under the the GNU Lesser General Public License Version 3.
Other software and libraries are distributed under the GNU GENERAL PUBLIC LICENSE Version 3.
The logo and icon images in [website/public/brand/](./website/public/brand/) are licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/); see the [usage guidelines](./website/public/brand/README.md).

## Requirements

* Running `libcobj.jar` and the programs translated by `cobj` requires Java 11 or later.
* Building Hagane COBOL from source requires JDK 17 or later, because Gradle, which builds `libcobj.jar` during `make`, needs it to run.

Hagane COBOL is tested with the following platforms. On each of them, `libcobj.jar` is built with JDK 21 and the translated programs are run on Java 11. On Ubuntu 26.04 and AlmaLinux 9, the unit tests of libcobj are also run on Java 11.

| OS | JDK (build) | Java (run) |
| -- | -- | -- |
| Ubuntu 26.04 | OpenJDK 21 | 11 |
| AlmaLinux 9 | OpenJDK 21 | 11 |
| Windows | OpenJDK 21 | 11 |

If you want to check requirements of older versions, see [doc/requirements-all.md](./doc/requirements-all.md).

## Installation (Linux)

### Install dependencies

Run the following commands.

#### Ubuntu 26.04

```
sudo apt-get update
sudo apt-get install -y default-jdk build-essential bison flex gettext texinfo libgmp-dev autoconf
```

#### AlmaLinux 9

```
dnf -y update
dnf install -y java-21-openjdk-devel gcc make bison flex automake autoconf diffutils gettext glibc-gconv-extra
```

### Install Hagane COBOL
```
curl -L -o hagane-cobol-v3.1.0.tar.gz https://github.com/yutaro-sakamoto/Hagane-COBOL/archive/refs/tags/v3.1.0.tar.gz
tar zxvf hagane-cobol-v3.1.0.tar.gz
cd Hagane-COBOL-3.1.0
./configure --prefix=/usr/
make
sudo make install
```

In order to install a compiler for UTF-8 encoded COBOL source code, run the following commands.

```
curl -L -o hagane-cobol-v3.1.0.tar.gz https://github.com/yutaro-sakamoto/Hagane-COBOL/archive/refs/tags/v3.1.0.tar.gz
tar zxvf hagane-cobol-v3.1.0.tar.gz
cd Hagane-COBOL-3.1.0
./configure --prefix=/usr/ --enable-utf8
touch cobj/*.m4
make
sudo make install
```

### Set $CLASSPATH
Add /usr/lib/hagane-cobol/libcobj.jar to the environment variable $CLASSPATH.
For instance, run the following code in Unix-like systems.

```bash
export CLASSPATH="$CLASSPATH:/usr/lib/hagane-cobol/libcobj.jar"
```

If you want to check installations of opensource COBOL 4J, the predecessor of Hagane COBOL, see [its repository](https://github.com/opensourcecobol/opensourcecobol4j).


## Installation (Windows)
### Install Visual Studio
The Windows version of Hagane COBOL uses the CL compiler included in Visual Studio, so you must have [Visual Studio](https://visualstudio.microsoft.com/) installed　beforehand.


### Build a solution file
1. Download the complete set of files for Hagane COBOL.
2.  Open win/hagane-cobol.sln with Visual Studio.
3. Select "Debug" or "Release" mode.
![alt text](image/readme1_en.png)
4. Click "Build" -> "Build Solution".
![alt text](image/readme2_en.png)
After the build is completed, "cobj.exe" will be created in `win/x64/Debug` or `win/x64/Release`.

### Build Java Files
1. Install JDK 17 or later (for example, [Eclipse Temurin](https://adoptium.net/)).
2. Open PowerShell.
3. Move to "libcobj" directory and execute `.\gradlew shadowJar`
    ```
    cd libcobj
    .\gradlew shadowJar
    ```

    Then, libcobj.jar will be created in `libcobj\app\build\libs\`.

### Place files in the appropriate location
1. If you build in Debug mode, change the 6th line of win/make-install.ps1 from `\x64\Release\cobj.exe` to `\x64\Debug\cobj.exe`.
2. Open PowerShell
3. Move to "win" directory and execute make-install.ps1.
    ```
    cd win
    .\make-install.ps1
    ```
* Each file is placed in the following location.

    | File name | Location |
    |---|---|
    | cobj.exe | C:\hagane-cobol\bin |
    | libcobj.jar | C:\hagane-cobol\lib |
    | config files | C:\hagane-cobol\config |
    | copy files | C:\hagane-cobol\copy |

*  If you want to change the location of the files, modify make-install.ps1.

### Set the environment variables
1. Add C:\hagane-cobol\bin to the PATH environment variable.
2. Set the CLASSPATH environment variable to `.;C:\hagane-cobol\lib\libcobj.jar` (the leading `.` is needed to run the programs in the current directory).


## Install with Docker

The docker container for Hagane COBOL is available on GitHub Container Registry.

```bash
docker pull ghcr.io/yutaro-sakamoto/hagane-cobol:3.1.0
docker run -it --rm ghcr.io/yutaro-sakamoto/hagane-cobol:3.1.0
```

The image `ghcr.io/yutaro-sakamoto/hagane-cobol:3.1.0-utf8` contains the compiler for UTF-8 encoded COBOL source code.

Execute the following commands in order to run the "Hello World" COBOL program.

``` bash
# Move to the sample directory
$ cd /root/cobol_sample

# Translate COBOL to Java and compile the Java source file.
$ cobj HELLO.cbl

# Run "Hello World"
$ java HELLO
HELLO WORLD!
```

## Use libcobj.jar from Maven Central

The runtime library `libcobj.jar` is published to [Maven Central](https://central.sonatype.com/artifact/org.haganecobol/libcobj)
as `org.haganecobol:libcobj` on every release.
Java projects built with Maven or Gradle can depend on it to compile and run the Java programs generated by `cobj`,
or to call them from Java, without installing Hagane COBOL.
libcobj requires Java 11 or later.

Maven (`pom.xml`):

```xml
<dependency>
  <groupId>org.haganecobol</groupId>
  <artifactId>libcobj</artifactId>
  <version>3.1.0</version>
</dependency>
```

Gradle (`build.gradle.kts`):

```kotlin
dependencies {
    implementation("org.haganecobol:libcobj:3.1.0")
}
```

Use the same version of libcobj as the `cobj` that translated your COBOL programs.
Version 3.0.0 and later are available there;
see [the list of versions](https://central.sonatype.com/artifact/org.haganecobol/libcobj/versions).
Unlike the `libcobj.jar` installed by `make install` or attached to the GitHub releases, which bundles the libraries it depends on,
the artifact on Maven Central contains only libcobj itself. Maven and Gradle download its dependencies (such as the PostgreSQL JDBC driver and SQLite JDBC) automatically.

## Usage

Compile.
```bash
cobj [COBOL source file]
```
("cobj" command produces [PROGRAM-ID].java and [PROGRAM-ID].class in the current directory.)

Run.
```bash
java [PROGRAM-ID]
```

> **Tip:** When compiling multiple COBOL source files, pass all files to a single `cobj` invocation instead of invoking `cobj` separately for each file. This can significantly reduce the total compilation time.
>
> ```bash
> # Recommended: compile all files at once
> cobj file1.cbl file2.cbl file3.cbl
>
> # You can also use wildcards
> cobj *.cbl
>
> # Not recommended: compile each file separately
> cobj file1.cbl
> cobj file2.cbl
> cobj file3.cbl
> ```

### Machine-readable diagnostics (SARIF)

`cobj` can report errors and warnings in the [SARIF 2.1.0](https://docs.oasis-open.org/sarif/sarif/v2.1.0/sarif-v2.1.0.html) format,
which CI pipelines, editors and other tools can read without parsing text.

```bash
# Write SARIF to the standard error instead of text
cobj -fdiagnostics-format=sarif PAYROLL.cbl

# Keep the text output and also write SARIF to a file
cobj -fdiagnostics-sarif-file=PAYROLL.sarif PAYROLL.cbl
```

Each kind of diagnostic has a stable ID, such as `HGC4001`. See [Usage](https://haganecobol.org/guide/usage#machine-readable-diagnostics-sarif) on the website for an example of the output.

## Embedded SQL (ESQL)

Hagane COBOL supports Embedded SQL (`EXEC SQL`) for PostgreSQL, allowing COBOL programs to execute SQL statements directly using host variables.

- [ESQL Guide](./doc/esql-guide.md) -- Comprehensive documentation covering all supported SQL statements, host variable types, error handling, how to enable SQL execution logging, and more.
- [ESQL Design](./doc/esql-design.md) -- Internal design notes: the compilation pipeline, AST nodes, and runtime structure.
- [ESQL Examples](./example/esql/) -- Working example programs demonstrating basic operations, cursors, prepared statements, and populating and fetching a table.

## Documentation

* [The API reference of the runtime library `libcobj.jar`](https://haganecobol.org/javadoc/libcobj/index.html)
* [Hagane COBOL: Java変換解説](./doc/converted_Java_file_JP.md)
* [configuration-params-JP](./doc/configuration-params-JP.md)
* [The specification of locking for INDEXED files in Hagane COBOL](./doc/specification-locking-indexed-file.md)
* [Environment Variables Reference](./doc/environment_variables.md)
* [Calling generated programs from multi-threaded Java applications](./doc/multithreading.md)

## SBOM

Every [release](https://github.com/yutaro-sakamoto/Hagane-COBOL/releases) ships a
[CycloneDX](https://cyclonedx.org/) 1.6 SBOM of `libcobj.jar` in two formats:
`libcobj-sbom.json` and `libcobj-sbom.xml`.

`libcobj.jar` is a shadow (fat) jar, so the third-party libraries it bundles cannot be
identified from the jar itself. The SBOM lists them, together with their versions and
licenses, and can be fed to vulnerability scanners such as Trivy, Grype or Dependency-Track.

To generate them from a source tree:

```bash
cd libcobj
./gradlew cyclonedxDirectBom
# app/build/reports/libcobj-sbom.json and libcobj-sbom.xml
```

## Development Progress

Implemented.

* Data calculation (MOVE, COMPUTE, ... )
* Control statements (IF, PERFORM, GO TO, ...)
* Some I/O functions (DISPLAY, ACCEPT, ...)
* Call statements
* Sequential files
* Indexed files
* Relative files
* Sort statements
* Embedded functions (ACOS, LENGTH, MAX, ...)

## Status of NIST85 test

Hagane COBOL is tested using [NIST COBOL85 test suite](https://www.itl.nist.gov/div897/ctg/cobol_form.htm).

The result of NIST COBOL85 main test suites:

```
------ Directory Information -------   --- Total Tests Information ---
Module Programs Executed Error Crash   Pass Fail Deleted Inspect Total
------ -------- -------- ----- -----  ----- ---- ------- ------- -----
NC           92       92     0     0   4363    0       6      11  4380   COBOL nucleus tests
SM           15       15     0     0    290    0       3       1   294   COPY sentence tests
IC           21       21     0     0    240    0       4       0   244   CALL sentence tests
SQ           82       82     0     0    512    0       6      89   607   Sequential file I-O tests
IX           39       39     0     0    507    0       1       0   508   Indexed file I-O tests
ST           39       39     0     0    278    0       0       0   278   SORT sentence tests
SG            5        5     0     0    193    0       0       0   193   Segment tests
OB            5        5     0     0     16    0       0       0    16   Obsolete facilities tests
IF           42       42     0     0    732    0       0       0   732   Intrinsic Function tests
RL           32       32     0     0   1827    0       5       0  1832   Relative file I-O tests
------ -------- -------- ----- -----  ----- ---- ------- ------- -----
Total       372      372     0     0   8958    0      25     101  9084
```

The programs that are skipped by the test driver, and the reasons, are listed in [tests/cobol85/README.md](tests/cobol85/README.md#skipped-programs).

The result of nist cobol85 extra test suites:

```
------ directory information -------   --- total tests information ---
module programs executed error crash   pass fail deleted inspect total
------ -------- -------- ----- -----  ----- ---- ------- ------- -----
cm            7        0     7     0      0    0       0       0     0   COMMUNICATION SECTION tests
db           10        0    10     0      0    0       0       0     0   Debugging facilities tests
rw            4        0     4     0      0    0       0       0     0   REPORT SECTION tests
------ -------- -------- ----- -----  ----- ---- ------- ------- -----
total        21        0    21     0      0    0       0       0     0
```

## cobj-idx
`cobj-idx`, a utility for indexed files, is also installed when installing Hagane COBOL.

```
cobj-idx - A utility tool to handle an indexed file of Hagane COBOL

Usage:
cobj-idx <sub command> [options] <indexed file>


cobj-idx info <indexed-file>
    Show information of the indexed file.

cobj-idx create <indexed file> --size=<record size> --key=<key information>
    Create a new indexed file.
    The record size and key information are specified by the options.
    By default, this command does not overwrite the indexed file.
    To overwrite the indexed file, use the --new option.
    Example) cobj-idx create test.idx --size=100 --key=2,2:5,4:d15,5
             File name: test.idx
             Record size: 100
             Primary key: 2-3
             Alternate key (No Duplicates):5-8
             Alternate key (Duplicates): 15-19

cobj-idx load <indexed file>
    Load the data from stdin into the indexed file.
    The default format of the input data is SEQUENTIAL of COBOL.

cobj-idx load <indexed file> <input file>
    Load data from the input file into the indexed file.
    The default format of the input data is SEQUENTIAL of COBOL.

cobj-idx unload <indexed file>
    Write the records stored in the indexed file into stdout.
    The default format of the output data is SEQUENTIAL of COBOL.

cobj-idx unload <indexed file> <output file>
    Write the records stored in the indexed file into the output file.
    The default format of the output data is SEQUENTIAL of COBOL.

Options:

-f <format>, --format=<format>
    Specify the format of the input and output data.
    Possible values are 'txt' and the default value 'bin'
    'bin' and 'txt' means SEQUENTIAL and LINE SEQUENTIAL respectively.
    When doing a `load`, this option specifies the format of input data which will be inserted to an indexed file.
    When doing an `unload`, this option specifies the format of output data which will be read from an indexed file.

-h --help
    Print this message.

-n, --new
    Delete all data before inserting new data. This option is only valid when the sub command is 'load'.

-v, --version
    Print the version of cobj-idx.

```

## cobj-api
With `cobj-api`, you can easily generate an Spring boot Java file that calls the program generated by `cobj`.

```
Usage: cobj-api [options] <json-file>

Arguments:
  <json-file>: a json file generated by cobj with `-info-json-dir` option

Options:
  -h, --help                            Display this message
  -java-package=<package name>          Specify the package name of the generated source code
  -o=<dir>, --output-dir=<dir>          Set the output destination of the java file to an arbitrary destination
  -v, --version                         Prints the version of the cobj-api
```

For information on how to create a Spring Boot application using cobj-api, see [here](./doc/cobj-api_SpringBoot.md).

## Contributing

Guidelines for contributing to Hagane COBOL can be found in [CONTRIBUTING.md](./CONTRIBUTING.md).
Contributors are listed in https://github.com/yutaro-sakamoto/Hagane-COBOL/graphs/contributors
