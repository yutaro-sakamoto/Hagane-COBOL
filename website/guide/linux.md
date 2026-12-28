# Install on Linux

Building Hagane COBOL requires JDK 17 or later. `libcobj.jar` and the translated programs run on Java 11 or later.

Hagane COBOL is tested on the following platforms:

| OS | JDK (build) | Java (run) |
| -- | -- | -- |
| Ubuntu 26.04 | OpenJDK 21 | 11 |
| AlmaLinux 9 | OpenJDK 21 | 11 |

## 1. Install the dependencies

::: code-group

```bash [Ubuntu]
sudo apt-get update
sudo apt-get install -y default-jdk build-essential bison flex gettext texinfo libgmp-dev autoconf
```

```bash [AlmaLinux]
sudo dnf -y update
sudo dnf install -y java-21-openjdk-devel gcc make bison flex automake autoconf diffutils gettext glibc-gconv-extra
```

:::

## 2. Build and install Hagane COBOL

Download the source code of the [latest release](https://github.com/yutaro-sakamoto/Hagane-COBOL/releases), then build and install it.

::: code-group

```bash [Shift_JIS source code (default)]
curl -L -o hagane-cobol-v3.0.0.tar.gz https://github.com/yutaro-sakamoto/Hagane-COBOL/archive/refs/tags/v3.0.0.tar.gz
tar zxvf hagane-cobol-v3.0.0.tar.gz
cd Hagane-COBOL-3.0.0
./configure --prefix=/usr/
make
sudo make install
```

```bash [UTF-8 source code]
curl -L -o hagane-cobol-v3.0.0.tar.gz https://github.com/yutaro-sakamoto/Hagane-COBOL/archive/refs/tags/v3.0.0.tar.gz
tar zxvf hagane-cobol-v3.0.0.tar.gz
cd Hagane-COBOL-3.0.0
./configure --prefix=/usr/ --enable-utf8
touch cobj/*.m4
make
sudo make install
```

:::

## 3. Set CLASSPATH

Add `libcobj.jar` to the `CLASSPATH` environment variable, for example in `~/.bashrc`:

```bash
export CLASSPATH="$CLASSPATH:/usr/lib/hagane-cobol/libcobj.jar"
```

When upgrading from 2.0.0, translate and compile your COBOL programs again.

::: warning Upgrading from 1.0.0
Hagane COBOL 1.0.0 installed `libcobj.jar` as `/usr/lib/opensourcecobol4j/libcobj.jar`.
Replace that path in `CLASSPATH` with the new one, and translate and compile your COBOL programs again.
`make install` does not remove the files of 1.0.0, so delete them by hand if they are no longer needed.
:::

## 4. Check the installation

```bash
cobj --version
```

Next, see [Usage](./usage) to compile and run your first program.
