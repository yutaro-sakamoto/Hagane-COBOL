# Try in your browser

With a GitHub account, you can run Hagane COBOL in your browser with
[GitHub Codespaces](https://github.com/features/codespaces). There is nothing to install.

## 1. Create a codespace

Click the button below, sign in to GitHub if asked, and create the codespace.

[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/yutaro-sakamoto/Hagane-COBOL?quickstart=1&devcontainer_path=.devcontainer%2Fplayground%2Fdevcontainer.json)

Visual Studio Code opens in your browser, with `cobj` and Java installed.
The first start takes a few minutes, because the environment is built then.

## 2. Run the sample program

Run the following commands in the terminal. If it is not shown, open it from the menu: **Terminal** > **New Terminal**.

```bash
cd samples/playground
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

## 3. Write your own programs

Edit `HELLO.cbl`, or add your own COBOL files to `samples/playground`, and compile them in the same way.
You can also upload files by dragging them into the file explorer.

::: info
The compiler in this environment is the one for UTF-8 source code. Convert Shift_JIS programs to UTF-8 first,
or use the Shift_JIS image with [Docker](./docker).
:::

## Free quota and cleaning up

GitHub provides personal accounts with [a monthly quota of free use](https://docs.github.com/en/billing/concepts/product-billing/github-codespaces).
Usage beyond it is billed only if your account has a payment method. Otherwise, Codespaces stops until the quota is renewed the next month.

A codespace stops by itself when it is idle, but it uses storage until it is deleted.
Download the files you want to keep and delete the codespace in [your list of codespaces](https://github.com/codespaces) when you no longer need it.

Next, see [Usage](./usage), or install Hagane COBOL on [Linux](./linux) or [Windows](./windows).
