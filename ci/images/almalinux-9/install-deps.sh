#!/bin/bash
# Installs what test-all needs on almalinux:9. The CI image
# ghcr.io/<owner>/hagane-cobol-ci:almalinux-9-<hash> is this script run on
# almalinux:9 (see ../README.md); the jobs run it themselves when there is no
# image.
set -euo pipefail
dnf module enable -y postgresql:15
dnf install -y gcc make autoconf diffutils gettext bison flex git \
  unzip glibc-gconv-extra glibc-langpack-en python3 procps-ng util-linux \
  findutils tar postgresql postgresql-server
# nkf is not packaged for AlmaLinux 9
tmp=$(mktemp -d)
curl -fsSL "https://github.com/nurse/nkf/archive/refs/tags/v2_1_3.tar.gz" -o "$tmp/nkf.tar.gz"
tar zxf "$tmp/nkf.tar.gz" -C "$tmp"
make -C "$tmp/nkf-2_1_3"
make -C "$tmp/nkf-2_1_3" install
rm -rf "$tmp"
