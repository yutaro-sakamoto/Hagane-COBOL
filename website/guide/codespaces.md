# Try in your browser

With a GitHub account, you can run Hagane COBOL in your browser with
[GitHub Codespaces](https://github.com/features/codespaces). There is nothing to install.

## 1. Create a codespace

Click the button for the encoding of your COBOL source code, sign in to GitHub if asked, and create the codespace.
Either one is fine if you only want to try the sample.

| Encoding of the COBOL source code | |
| -- | -- |
| Shift_JIS | [![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground%2Fdevcontainer.json) |
| UTF-8 | [![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground-utf8%2Fdevcontainer.json) |

Visual Studio Code opens in your browser, with `cobj` and Java installed.
The first start takes a few minutes, because the environment is built then.

## 2. Run the sample program

Run the following commands in the terminal. If it is not shown, open it from the menu: **Terminal** > **New Terminal**.

```bash
cd samples/playground/sjis # or samples/playground/utf8
cobj HELLO.cbl
java HELLO
# HELLO WORLD!
# こんにちは、Hagane COBOL!
# COUNT: 1
# COUNT: 2
# COUNT: 3
```

`cobj` translates `HELLO.cbl` into `HELLO.java` and compiles it into `HELLO.class`.
Open `HELLO.java` to see the generated Java program.

## 3. See a trace of a COBOL batch

`samples/playground/telemetry` runs a small batch of six COBOL programs, which use a PostgreSQL database through embedded SQL, and records it with [OpenTelemetry](https://opentelemetry.io/).
It needs a version of Hagane COBOL newer than 3.1.0.

```bash
cd samples/playground/telemetry # from the top directory of the repository
./run.sh
```

Open the link that the script prints last. Jaeger, a trace viewer, shows which program called which, how long each one took, which SQL statements it ran, and how many records each file had.
Then run `./run.sh --missing-file` to see how a failure looks.

The same batch runs on AWS in [Run on AWS](./aws).

## 4. Write your own programs

Edit `HELLO.cbl`, or add your own COBOL files to the same directory, and compile them in the same way.
You can also upload files by dragging them into the file explorer.

::: info Switching between Shift_JIS and UTF-8
Each codespace has the compiler for the encoding you chose, and the editor opens and saves COBOL files in it.
To use the other encoding, create another codespace with the other button. Your files are not copied to it.
:::

## Free quota and cleaning up

GitHub provides personal accounts with [a monthly quota of free use](https://docs.github.com/en/billing/concepts/product-billing/github-codespaces).
Usage beyond it is billed only if your account has a payment method. Otherwise, Codespaces stops until the quota is renewed the next month.

A codespace stops by itself when it is idle, but it uses storage until it is deleted.
Download the files you want to keep and delete the codespace in [your list of codespaces](https://github.com/codespaces) when you no longer need it.

Next, see [Usage](./usage), or install Hagane COBOL on [Linux](./linux) or [Windows](./windows).
