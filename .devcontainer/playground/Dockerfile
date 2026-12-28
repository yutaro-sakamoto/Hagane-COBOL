# The dev containers to try Hagane COBOL, for example in GitHub Codespaces: the
# released images, with the tools that VS Code and Codespaces need. Dependabot
# updates the versions after a release (.github/dependabot.yml).
#
# Build arguments:
#   CHARSET : sjis (.devcontainer/playground) or utf8
#             (.devcontainer/playground-utf8), the encoding of the source code
ARG CHARSET=sjis

FROM ghcr.io/yutaro-sakamoto/hagane-cobol:3.0.0 AS sjis-base
FROM ghcr.io/yutaro-sakamoto/hagane-cobol:3.0.0-utf8 AS utf8-base

FROM ${CHARSET}-base

# hadolint ignore=DL3041
RUN microdnf install -y \
        findutils \
        git \
        gzip \
        less \
        libstdc++ \
        openssh-clients \
        procps-ng \
        tar \
        which \
    && microdnf clean all

# The terminal is in UTF-8 with both compilers. Without COB_TERMINAL_ENCODING,
# DISPLAY writes and ACCEPT reads Shift_JIS.
ENV LANG=C.UTF-8
ENV COB_TERMINAL_ENCODING=UTF-8
