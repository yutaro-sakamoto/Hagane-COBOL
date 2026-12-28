# syntax=docker/dockerfile:1
# The container image of the order batch.

# The compiler. Pin a version (such as hagane-cobol:3.2.0) for real projects.
# The COBOL spans need a release newer than 3.1.0.
ARG HAGANE_COBOL_IMAGE=ghcr.io/yutaro-sakamoto/hagane-cobol:latest

# Build stage: COBOL -> Java -> one JAR file
FROM ${HAGANE_COBOL_IMAGE} AS build
WORKDIR /build
COPY cobol/ ./
RUN cobj -Wall -I copy -single-jar=order-batch.jar ./*.cbl

# Runtime stage: a plain Java image. No compiler and no COBOL runtime other
# than libcobj.jar is needed.
FROM public.ecr.aws/amazoncorretto/amazoncorretto:21-al2023-headless
RUN dnf install -y awscli-2 shadow-utils \
    && dnf clean all \
    && useradd --uid 10001 --create-home batch
# Created here: Docker may give a directory that ADD creates the mode of the file
RUN mkdir /app
ADD --chmod=644 \
    --checksum=sha256:da44154cea128257779c8a782b9651fd7c0c6aa177cd3810f9a867ac8509555d \
    https://github.com/open-telemetry/opentelemetry-java-instrumentation/releases/download/v2.34.0/opentelemetry-javaagent.jar \
    /app/opentelemetry-javaagent.jar
COPY --from=build --chmod=644 /usr/lib/hagane-cobol/libcobj.jar /app/
COPY --from=build --chmod=644 /build/order-batch.jar /app/
COPY --chmod=755 scripts/job-entrypoint.sh /app/
USER batch
ENTRYPOINT ["/app/job-entrypoint.sh"]
