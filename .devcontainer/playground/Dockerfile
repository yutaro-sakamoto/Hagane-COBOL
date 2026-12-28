# The dev container to try Hagane COBOL, for example in GitHub Codespaces: the
# released image, with the tools that VS Code and Codespaces need. Dependabot
# updates the version after a release (.github/dependabot.yml).
FROM ghcr.io/yutaro-sakamoto/hagane-cobol:3.0.0-utf8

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

# The source code and the terminal are in UTF-8. Without
# COB_TERMINAL_ENCODING, DISPLAY writes and ACCEPT reads Shift_JIS.
ENV LANG=C.UTF-8
ENV COB_TERMINAL_ENCODING=UTF-8
