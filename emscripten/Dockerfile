# Select per-architecture base tag since 3.1.65 has no multi-arch manifest.
ARG TARGETARCH

FROM emscripten/emsdk:3.1.65 AS base-amd64
FROM emscripten/emsdk:3.1.65-arm64 AS base-arm64

FROM base-${TARGETARCH}

ENV GL4ES_COMMIT=c9895df34cd466c23bc60c2bd3db3d87e98fcbe7
ENV GL4ES_DIR=/opt/gl4es

RUN \
    export DEBIAN_FRONTEND=noninteractive; \
    apt-get update -y; \
    apt-get install -y less ffmpeg libpng-dev libjpeg-dev pkg-config

COPY ./install-gl4es.sh /tmp/install-gl4es
# Use optional host CA secret for git clone behind custom proxies.
RUN --mount=type=secret,id=ca_bundle \
    if [ -s /run/secrets/ca_bundle ]; then export GIT_SSL_CAINFO=/run/secrets/ca_bundle; fi && \
    chmod +x /tmp/install-gl4es && \
    /tmp/install-gl4es && \
    chown -R emscripten:emscripten "$GL4ES_DIR" && \
    rm -rf /tmp/install-gl4es

# Match emscripten user UID/GID to the host on Linux to keep mounted files writable.
ARG USER_UID=1000
ARG USER_GID=1000
RUN \
    if [ "$USER_GID" != "1000" ]; then groupmod -o -g "$USER_GID" emscripten; fi && \
    if [ "$USER_UID" != "1000" ]; then usermod -o -u "$USER_UID" -g "$USER_GID" emscripten; fi && \
    if [ "$USER_UID" != "1000" ] || [ "$USER_GID" != "1000" ]; then \
        chown -R emscripten:emscripten "$GL4ES_DIR" /emsdk/upstream/emscripten/cache && \
        { [ -d /home/emscripten ] && chown -R emscripten:emscripten /home/emscripten || true; }; \
    fi

RUN echo emscripten ALL=\(root\) NOPASSWD:ALL > /etc/sudoers.d/emscripten && \
    chmod 0440 /etc/sudoers.d/emscripten

USER emscripten
