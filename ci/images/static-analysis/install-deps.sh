#!/bin/bash
# Installs what the static-analysis job (static-analysis.yml) needs on
# almalinux:9. The CI image ghcr.io/<owner>/hagane-cobol-ci:static-analysis-<hash>
# is this script run on almalinux:9 (see ../README.md); the job runs it itself
# when there is no image.
set -euo pipefail
dnf update -y
dnf install -y epel-release
dnf install -y gcc make bison flex automake autoconf diffutils gettext \
  java-21-openjdk-devel git-clang-format cppcheck
