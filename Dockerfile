# syntax=docker/dockerfile:1
# Reproducible disc-free verification and host C build environment for bof3-decomp.
# Uses rolling latest compilers (GCC, Clang, CMake, Ninja, Python) with BuildKit caching.
# Mount a user-supplied USA disc read-only at /src/inputs at runtime for matching builds.

FROM archlinux:base-devel AS toolchain
WORKDIR /src
ENV CCACHE_DIR=/var/cache/ccache \
    CCACHE_COMPRESS=1 \
    CCACHE_COMPRESSLEVEL=1 \
    CCACHE_NOHASHDIR=1 \
    UV_CACHE_DIR=/var/cache/uv

RUN --mount=type=cache,id=bof3-decomp-pacman,target=/var/cache/pacman/pkg,sharing=locked \
    pacman -Syu --noconfirm --needed \
      ccache \
      clang \
      cmake \
      gcc \
      git \
      lld \
      mold \
      ninja \
      python \
      python-pytest \
      python-yaml \
      uv

FROM toolchain AS verify
COPY CMakeLists.txt CMakePresets.json Makefile NOTICE LICENSE README.md /src/
COPY config /src/config
COPY include /src/include
COPY src /src/src
COPY tools /src/tools
RUN --mount=type=cache,id=bof3-decomp-ccache,target=/var/cache/ccache \
    gcc --version \
    && clang --version \
    && python3 tools/checks/host_c32.py --jobs "$(nproc)" \
    && pytest -q tools/tests
