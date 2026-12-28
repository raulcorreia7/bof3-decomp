# syntax=docker/dockerfile:1
# Reproducible disc-free verification and host C build environment for bof3-decomp.
# Uses minimal debian:sid-slim with rolling latest GCC (including 32-bit multilib for host_c32.py)
# and BuildKit apt/ccache mounts so no package cache stays in the image.
# Mount a user-supplied USA disc read-only at /src/inputs at runtime for matching builds.

FROM debian:sid-slim AS toolchain
WORKDIR /src
ENV CCACHE_DIR=/var/cache/ccache \
    CCACHE_COMPRESS=1 \
    CCACHE_COMPRESSLEVEL=1 \
    CCACHE_NOHASHDIR=1 \
    DEBIAN_FRONTEND=noninteractive

RUN --mount=type=cache,id=bof3-decomp-apt-cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,id=bof3-decomp-apt-lists,target=/var/lib/apt/lists,sharing=locked \
    rm -f /etc/apt/apt.conf.d/docker-clean \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
      ca-certificates \
      ccache \
      cmake \
      gcc \
      gcc-multilib \
      git \
      ninja-build \
      python3 \
      python3-pytest \
      python3-yaml

FROM toolchain AS verify
COPY CMakeLists.txt CMakePresets.json Makefile NOTICE LICENSE README.md /src/
COPY config /src/config
COPY include /src/include
COPY src /src/src
COPY tools /src/tools
RUN --mount=type=cache,id=bof3-decomp-ccache,target=/var/cache/ccache \
    gcc --version \
    && python3 tools/checks/host_c32.py --jobs "$(nproc)" \
    && pytest -q tools/tests
