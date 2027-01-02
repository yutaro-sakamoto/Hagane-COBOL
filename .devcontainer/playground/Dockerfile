# The dev containers to try Hagane COBOL, for example in GitHub Codespaces: the
# images of the latest release (docker-image.yml moves the tags latest and
# latest-utf8), with the tools that VS Code and Codespaces need.
#
# Build arguments:
#   CHARSET : sjis (.devcontainer/playground) or utf8
#             (.devcontainer/playground-utf8), the encoding of the source code
ARG CHARSET=sjis

# hadolint ignore=DL3007
FROM ghcr.io/yutaro-sakamoto/hagane-cobol:latest AS sjis-base
FROM ghcr.io/yutaro-sakamoto/hagane-cobol:latest-utf8 AS utf8-base

FROM ${CHARSET}-base

# postgresql-server: the database of samples/playground/telemetry
# hadolint ignore=DL3041
RUN microdnf module enable -y postgresql:16 \
    && microdnf install -y \
        findutils \
        git \
        gzip \
        less \
        libstdc++ \
        openssh-clients \
        postgresql-server \
        procps-ng \
        tar \
        which \
    && microdnf clean all

# The terminal is in UTF-8 with both compilers. Without COB_TERMINAL_ENCODING,
# DISPLAY writes and ACCEPT reads Shift_JIS.
ENV LANG=C.UTF-8
ENV COB_TERMINAL_ENCODING=UTF-8
