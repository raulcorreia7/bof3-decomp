# bof3-decomp

[![ci](https://github.com/raulcorreia7/bof3-decomp/actions/workflows/ci.yml/badge.svg)](https://github.com/raulcorreia7/bof3-decomp/actions/workflows/ci.yml)
[![License: CC0 1.0](https://img.shields.io/badge/license-CC0--1.0-blue.svg)](LICENSE)

**BOF3 projects:** [Decompilation](https://github.com/raulcorreia7/bof3-decomp) · [Classic](https://github.com/raulcorreia7/bof3-classic) · [Enhanced](https://github.com/raulcorreia7/bof3-enhanced) · [Downloads](https://github.com/raulcorreia7/bof3-downloads)
[Tools](https://github.com/raulcorreia7/bof3-tools) · [Player](https://github.com/raulcorreia7/bof3-player) · [Mod packs](https://github.com/raulcorreia7/bof3-modpacks) · [Mod releases](https://github.com/raulcorreia7/bof3-mods) · [Wiki](https://github.com/raulcorreia7/bof3-wiki) · [Status](https://github.com/raulcorreia7/bof3-status)

A byte-matching decompilation of *Breath of Fire III* (US, PlayStation, `SLUS-00422`): readable C89
that compiles to the retail machine code. All **428 / 428** code images match byte for byte, and
the same C builds as portable 64-bit code for the native PC port.

Fan project, not affiliated with or endorsed by Capcom. *Breath of Fire* is Capcom's trademark. No
game data is included; bring your own US disc.

## Gamers

This repository is source code, not a game download. To play, pick an edition from
[bof3-downloads](https://github.com/raulcorreia7/bof3-downloads). Every edition needs your own US disc.

## Modders

The source names every game function, record, and table, so you can read how a system works before
you change it.

- [Inspect disc data](docs/reproduce.md): export battle tables, area records and palettes, then
  repack your edits into the disc.
- [Subsystems](docs/subsystems.md): which `src/` folder owns battle, field, menus, and the rest.

## Requirements

Linux `x86_64` (or WSL2), Python 3.12+, `uv`, a C compiler, CMake 3.24+, and your own US disc.
`make doctor` lists what is missing; [build and verify](docs/build.md#requirements) has the full
list.

## Developers

With your US disc (the `.cue` and both `.bin` tracks) in `inputs/external/`:

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git && cd bof3-decomp
make doctor   # list missing host tools
make setup    # install the toolchain, extract the disc, configure CMake + Ninja
make check    # build all 428 images and compare each with retail
make gate     # every check a push needs
```

No disc? `tools/setup.sh --dev --no-payloads --no-sdk` then `make test` covers docs, tools, and
portable-C work. Functions are addressed as `TARGET@0xADDRESS`, for example
`exe/slus_004_22@0x8014AA04`.

- [Build and verify](docs/build.md): requirements, every `make` target, and the two build modes.
- [Layout](docs/layout.md) and [units](docs/units.md): one `.c` file is one retail object, and where
  each folder's code lives.
- [Contributing](CONTRIBUTING.md): workflow and pull requests.
- [Matching](docs/matching.md): how to match and polish a function.
- [CI runners](docs/ci.md): self-hosted runners, fork fallback and check coverage.

Building the native PC port from this tree? `make native` and
[native build options](docs/build.md#native-build-options) cover bundling and the emit cache.

## Branches

| Branch     | Contents                                                            | Consumer                         |
| ---------- | ------------------------------------------------------------------- | -------------------------------- |
| `main`     | 1:1 matching PS1 C + native-portability baseline                    | `bof3-classic`, release matching |
| `enhanced` | `main` + minimal hook, widescreen, and QoL seams (`include/hooks/`) | `bof3-enhanced`                  |

Every matching, portability, UB, header, and build fix lands on `main` first and merges forward into
`enhanced`. Both branches stay 100% byte-matching on PS1 (`make check` and `make gate`). See
[branches](docs/branches.md) for each branch's responsibilities and the merge workflow.

## Docs

The [documentation index](docs/README.md) lists every page. Key guides:

- [Build and verify](docs/build.md): requirements, `make` targets, native bundling, and build modes.
- [Layout](docs/layout.md) and [units](docs/units.md): where each subsystem and retail object lives.
- [Matching](docs/matching.md), [conventions](docs/conventions.md), and [naming](docs/naming.md): how to match, clean, and name code.
- [Portability](docs/portability.md) and [seams](docs/seams.md): how the same C builds for PS1 and 64-bit hosts.
- [Contributing](CONTRIBUTING.md), [tools reference](tools/README.md), and [CI runners](docs/ci.md): workflow, scripts, and check coverage.

## Credits

Thanks to the developers who contributed matching code, symbol naming, and reverse-engineering research to this decompilation:

- **Kevin Kline** ([@kerokline](https://github.com/kerokline)): function matching, `Coord` constructor frame analysis, and codebase refactors.
- **masentow** ([@masentow](https://github.com/masentow)): function matching and naming across SLUS, battle, menus, scenarios, and areas.
- **Landon Hobbs** ([@landonhobbs9-bit](https://github.com/landonhobbs9-bit)): battle mechanics reverse engineering, resistance/stat tables, and symbol naming.

## Provenance

This decompilation started over from a clean slate and contains no code from `loopyd`. Earlier work
by `loopyd` prior to that restart was limited in scope, consisting mainly of an EMI extractor
(`emi-ex`) alongside early code that required continuous cleanup and removal rather than being
carried forward.

Separately, [loopyd/bof3-decompilation](https://github.com/loopyd/bof3-decompilation) is an
unauthorized external project published from a snapshot of private `rebof3-simple` work (its
earliest 324 commits from April to July 2026 are authored by `raulcorreia7`) without permission. A
pull request to remove that private infrastructure
([loopyd/bof3-decompilation#2](https://github.com/loopyd/bof3-decompilation/pull/2)) was closed
without being merged. That repository is unaffiliated with this project.

## License

[CC0 1.0](LICENSE) for contributor-written code, to the extent contributors own the rights. *Breath
of Fire III* belongs to Capcom; this project claims no rights over Capcom's code, data, or marks.
The PsyQ headers in `include/platform/psx/psyq/` are Sony's, included unmodified for interoperability. See
[NOTICE](NOTICE).
