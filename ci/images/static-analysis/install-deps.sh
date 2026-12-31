#!/bin/bash
# Installs what the static-analysis job (static-analysis.yml) needs on
# almalinux:9, besides Java, which the job sets up itself. The CI image
# ghcr.io/<owner>/hagane-cobol-ci:static-analysis-<hash> is this script run on
# almalinux:9 (see ../README.md); the job runs it itself when there is no image.
set -euo pipefail
dnf update -y
dnf install -y epel-release
dnf install -y git git-clang-format cppcheck perl tar gzip findutils diffutils
