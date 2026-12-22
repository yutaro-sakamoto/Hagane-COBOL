# Build Hagane COBOL from the source tree in the build context and
# install it into a minimal runtime image.
#
# Build arguments:
#   configure_args : extra arguments passed to ./configure
#                    (e.g. "--enable-utf8" for the UTF-8 build)
#
# Build context:
#   gradle-deps    : optional, a directory with the modules-2 directory of a
#                    Gradle cache (~/.gradle/caches/modules-2 without its
#                    *.lock files and gc.properties), given with
#                    --build-context gradle-deps=<directory>. The build of
#                    libcobj then uses it as a read-only dependency cache
#                    (GRADLE_RO_DEP_CACHE) instead of downloading what it has.
#                    The CI gives it the dependencies that its job gradle-seed
#                    collected. Without it, Gradle downloads them all.

# The default of the build context gradle-deps: nothing
FROM scratch AS gradle-deps

# Build stage
FROM almalinux:9-minimal AS builder

ARG configure_args=""

SHELL ["/bin/bash", "-c"]

# install build dependencies (configure needs the EUC-JP converter of
# glibc-gconv-extra to detect a working iconv; Gradle needs JDK 17 or later
# to build libcobj, which still runs on the Java 11 of the runtime stage)
RUN microdnf update -y && \
    microdnf install -y gcc make bison flex m4 automake autoconf diffutils gettext glibc-gconv-extra java-21-openjdk-devel tar gzip && \
    microdnf clean all

# build and install Hagane COBOL (EXEC SQL support is included)
COPY . /root/opensourcecobol4j
WORKDIR /root/opensourcecobol4j
RUN --mount=type=bind,from=gradle-deps,target=/gradle-deps \
    if [ -d /gradle-deps/modules-2 ]; then export GRADLE_RO_DEP_CACHE=/gradle-deps; fi && \
    ./configure --prefix=/usr/ ${configure_args} && \
    touch cobj/*.m4 && \
    make && \
    make install DESTDIR=/staging

# Runtime stage
FROM almalinux:9-minimal

# link the image published to GitHub Container Registry to this repository
LABEL org.opencontainers.image.source="https://github.com/yutaro-sakamoto/Hagane-COBOL"
LABEL org.opencontainers.image.description="Hagane COBOL, a COBOL compiler that translates COBOL programs to Java programs"
LABEL org.opencontainers.image.licenses="GPL-3.0-or-later AND LGPL-3.0-or-later"

SHELL ["/bin/bash", "-c"]

# install runtime dependencies only (javac is required by cobj; the CP932
# converter of glibc-gconv-extra is used by cobj for the SARIF output)
RUN microdnf update -y && \
    microdnf install -y java-11-openjdk-devel glibc-gconv-extra && \
    microdnf clean all && \
    rm -rf /var/cache/microdnf/*

# copy the installed files from the builder stage
COPY --from=builder /staging/usr/ /usr/

# classpath settings
ENV CLASSPATH=:/usr/lib/hagane-cobol/libcobj.jar
RUN echo 'export CLASSPATH=:/usr/lib/hagane-cobol/libcobj.jar' >> ~/.bashrc

# add sample programs
COPY docker/cobol_sample /root/cobol_sample

WORKDIR /root/

CMD ["/bin/bash"]
