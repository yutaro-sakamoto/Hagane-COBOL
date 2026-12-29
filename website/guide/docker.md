# Run with Docker

Docker images with Hagane COBOL installed are published on
[GitHub Container Registry](https://github.com/yutaro-sakamoto/Hagane-COBOL/pkgs/container/hagane-cobol).

| Image | Source code encoding |
| -- | -- |
| `ghcr.io/yutaro-sakamoto/hagane-cobol:3.1.0` | Shift_JIS |
| `ghcr.io/yutaro-sakamoto/hagane-cobol:3.1.0-utf8` | UTF-8 |

The tags `latest` (Shift_JIS) and `latest-utf8` (UTF-8) point to the most recently published images, which can be newer than the latest release.
To stay on a released version, use a tag with a version number, as in the table above.

## Try the sample program

```bash
docker run -it --rm ghcr.io/yutaro-sakamoto/hagane-cobol:3.1.0
```

In the container:

```bash
cd /root/cobol_sample
cobj HELLO.cbl
java HELLO
# HELLO WORLD!
```

## Compile your own programs

Mount the current directory into the container and compile the programs in it:

```bash
docker run --rm -v "$PWD":/work -w /work ghcr.io/yutaro-sakamoto/hagane-cobol:3.1.0 \
  bash -c 'cobj HELLO.cbl && java HELLO'
```

On Windows PowerShell, use `${PWD}` instead of `"$PWD"`.

::: info
The container runs as root, so on a Linux host the generated `.java` and `.class` files are owned by root.
:::
