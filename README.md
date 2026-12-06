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
Meson, Ninja, clang-format and Ruff, pinned by `uv.lock`, into `.venv`
([host tools](docs/toolchain.md#host-tools)).

The disc is a dump of the US release, serial `SLUS-00422`: a CUE sheet and two BIN tracks in
`inputs/external/` ([sizes and hashes](inputs/README.md)). Without a disc you can edit code and docs
and run the disc-free checks ([without a disc](docs/toolchain.md#without-a-disc)).

## Commands

`make help` lists them. Each wraps a Meson target or a script; Meson stays the build graph
(`meson compile -C build/meson <name>` does the same without make).

| Command              | Does                                                                                       |
| -------------------- | ------------------------------------------------------------------------------------------ |
| `make help`          | List the targets (default).                                                                |
| `make setup`         | Install the toolchain, extract the disc, configure Meson (`SETUP_ARGS`, default `--dev`).  |
| `make doctor`        | List the host tools setup needs and which are missing.                                     |
| `make build`         | Build every image.                                                                         |
| `make check`         | Build every image and compare each with its retail SHA-1.                                  |
| `make check-<image>` | Check one image or one Meson check, for example `check-exe+slus_004_22`.                   |
| `make archives`      | Repack every EMI archive with the built images in place.                                   |
| `make disc`          | Rebuild the disc in `build/disc-rebuild` and compare every file and both tracks.           |
| `make verify-disc`   | Check your disc dump and its extracted files against the manifest.                         |
| `make report`        | Write `build/report.json`, the status site input (needs `objdiff-cli`).                    |
| `make match`         | Compare one function with retail: `make match FUNC=exe/slus_004_22@0x8015C9CC`.            |
| `make test`          | Run the tool tests (pytest, from `setup --dev`).                                           |
| `make format`        | Format C, Python, TOML and Markdown; `CHECK=1` only verifies.                              |
| `make gate`          | The full gate: every check a push needs (commit first).                                    |
| `make pre-push`      | Same as `gate`.                                                                            |
| `make clean`         | Remove built objects, images, the report and scratch; keep the disc, venv and Meson setup. |
| `make distclean`     | Also remove the Meson folder and `.venv`; keep the disc and toolchains.                    |

From a disc to a matching disc: `make setup`, `make check` (428 images match), `make archives`,
`make disc` (all 887 files and both tracks match). `make archives` and `make disc` need the `bof3`
command (`make -C tools/bof3-tools build`, or set `BOF3_CLI`). Run `meson setup --reconfigure build/meson`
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
