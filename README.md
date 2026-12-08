# bof3-decomp

[![ci](https://github.com/raulcorreia7/bof3-decomp/actions/workflows/ci.yml/badge.svg)](https://github.com/raulcorreia7/bof3-decomp/actions/workflows/ci.yml)
[![C match](https://raulcorreia7.github.io/bof3-status/badge.svg)](https://raulcorreia7.github.io/bof3-status/)
[![License: CC0 1.0](https://img.shields.io/badge/license-CC0--1.0-blue.svg)](LICENSE)

A matching decompilation of *Breath of Fire III* (US, PlayStation). Each game function becomes
readable C89 that compiles to the retail bytes with the period compiler (GCC 2.7.2 PSX with maspsx).
The build reproduces all 428 code images of the game byte for byte.

A function is named `TARGET@0xADDRESS`, for example `exe/slus_004_22@0x8014AA04`; the same address in
two targets is two unrelated functions. Progress: [live status](https://raulcorreia7.github.io/bof3-status/).

## Requirements

Linux x86_64; on Windows use WSL2. Install `git`, `curl`, `tar`, `unzip`, `7z`, Python 3.12 or
later, [`uv`](https://docs.astral.sh/uv/), Rust with a C compiler and, for `format`,
[`dprint`](https://dprint.dev/) 0.64.3. `tools/setup.sh --check` lists what is missing. The script
downloads GCC 2.7.2 PSX, maspsx, MIPS binutils and PsyQ 3.7 (each checked by SHA-256) and installs
Ninja, clang-format and Ruff, pinned by `uv.lock`, into `.venv`
([host tools](docs/toolchain.md#host-tools)).

The disc is a dump of the US release, serial `SLUS-00422`: a CUE sheet and two BIN tracks in
`inputs/external/` ([sizes and hashes](inputs/README.md)). Without a disc you can edit code and docs
and run the disc-free checks ([without a disc](docs/toolchain.md#without-a-disc)).

## Commands

`make help` lists them. Each wraps a CMake target or a script; CMake + Ninja stays the build graph
(`cmake --build build/cmake --target <name>` does the same without make). `make check-<image>` checks one
image, for example `check-exe+slus_004_22`; `make match FUNC=exe/slus_004_22@0x8015C9CC` compares one function.

From a disc to a matching disc: `make setup`, `make check` (428 images match), `make archives`,
`make disc` (all 887 files and both tracks match). `make archives` and `make disc` need the `bof3`
command (`make -C tools/bof3-tools build`, or set `BOF3_CLI`). Run `cmake -G Ninja -B build/cmake -S .`
again after a header or marker change.

The repository holds no disc image, executable, audio or other game media and no SDK object. Setup
keeps everything under `build/`, `inputs/` and `toolchains/`, which Git ignores; never commit or
share those files ([third-party tools](third_party/README.md)).

## Next

- [Your first match](CONTRIBUTING.md#your-first-match): find a function, match it, open a pull request.
- [Documentation](docs/README.md): toolchain, matching, naming, layout and the rest.
- [Tools](tools/README.md): every routine task as one command.

## License

[CC0 1.0](LICENSE) for what contributors wrote, to the extent they own the rights. *Breath of Fire
III* belongs to Capcom; this project claims no rights over Capcom's code, data or marks. The PsyQ
headers in `include/psyq/` are Sony's, included unmodified for interoperability. See [NOTICE](NOTICE).
