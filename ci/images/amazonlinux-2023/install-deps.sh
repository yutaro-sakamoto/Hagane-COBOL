#!/bin/bash
# Installs what test-all needs on amazonlinux:2023. The CI image
# ghcr.io/<owner>/hagane-cobol-ci:amazonlinux-2023-<hash> is this script run on
# amazonlinux:2023 (see ../README.md); the jobs run it themselves when there is
# no image.
set -euo pipefail
dnf install -y gcc make autoconf diffutils gettext bison flex git \
  unzip glibc-gconv-extra glibc-langpack-en python3 procps-ng util-linux \
  findutils tar gzip nkf postgresql15 postgresql15-server
