# The dev container to develop Hagane COBOL. The build context is the top
# directory of the repository (see devcontainer.json).
FROM almalinux:9

SHELL ["/bin/bash", "-o", "pipefail", "-c"]

# The same packages as the CI: what static-analysis (clang-format, cppcheck)
# and ./test-all (PostgreSQL, nkf) need
COPY ci/images/static-analysis/install-deps.sh /tmp/install-static-analysis-deps.sh
COPY ci/images/almalinux-9/install-deps.sh /tmp/install-test-deps.sh
RUN bash /tmp/install-static-analysis-deps.sh \
    && bash /tmp/install-test-deps.sh \
    && rm -f /tmp/install-static-analysis-deps.sh /tmp/install-test-deps.sh \
    && dnf clean all

# JDK 21 builds Hagane COBOL and JDK 11 runs the tests, as in the CI. The
# autotools are for changes to configure.ac and Makefile.am.
# hadolint ignore=DL3041
RUN dnf install -y --setopt=install_weak_deps=False \
        java-21-openjdk-devel \
        java-11-openjdk-devel \
        automake \
        libtool \
        gettext-devel \
        which \
    && dnf clean all

ENV JAVA_HOME=/usr/lib/jvm/java-21-openjdk
ENV PATH=$JAVA_HOME/bin:$PATH
ENV TEST_ALL_TEST_JAVA_HOME=/usr/lib/jvm/java-11-openjdk

# libcobj.jar as installed by ./configure && make && make install
ENV CLASSPATH=:/usr/local/lib/hagane-cobol/libcobj.jar
