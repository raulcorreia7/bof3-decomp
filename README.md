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

## Previews

- [BOF3 Previews workbench](https://raulcorreia7.github.io/bof3-previews/): live before/after previews for the remaster work and ports.
- No preview image is committed in this repository.

## Requirements

Linux `x86_64` (or WSL2), Python 3.12+, `uv`, a C compiler, CMake 3.24+, and your own US disc.
`make doctor` lists what is missing; [build and verify](docs/build.md#requirements) has the full
list.

## Developers

Clone, then place your US disc (the `.cue` and both `.bin` tracks) in `inputs/external/`:

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git
cd bof3-decomp
make doctor   # list missing host tools
make setup    # install the toolchain, extract the disc, configure CMake + Ninja
make check    # build all 428 images and compare each with retail
make gate     # every check a push needs
```

No disc? Clone the repository, run `tools/setup.sh --dev --no-payloads --no-sdk`, then run
`make test` to cover docs, tools, and portable-C work. Functions are addressed as
`TARGET@0xADDRESS`, for example `exe/slus_004_22@0x8014AA04`.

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
- [Mod hooks](docs/mod-hooks.md): host value and lifecycle hook seams.
- [Contributing](CONTRIBUTING.md), [tools reference](tools/README.md), and [CI runners](docs/ci.md): workflow, scripts, and check coverage.

## Credits

Thanks to the developers who contributed matching code, symbol naming, and reverse-engineering research to `bof3-decomp`:

- **Kevin Kline** ([@kerokline](https://github.com/kerokline)): 123 commits matching functions across `SLUS`, battle, menus, fishing, spells, scenarios, and areas; discovered how `Coord` constructor locals explain spare PS1 stack frame bytes (eliminating 30+ `FAKE_STACK_PADS`); also authored [BreathOfFire3PCPort](https://github.com/kerokline/BreathOfFire3PCPort).
- **masentow** ([@masentow](https://github.com/masentow)): 22 commits matching and naming functions across `SLUS`, battle (`Battle_TurnNextPick`, `Battle_CellAddPrims`), fishing (`Fishing_FishStepHeading`, `Fishing_ShopDrawLureList`), menus and shops (`Menu_DrawGlyphAt`, `Menu_DrawGenePanel`, `Menu_SkillInkSub3Step2`), Fairy Village (`Fairy_DrawMusicRoom`), battle magic (`BMagic_TornadoStart`, `BMagic_IdentifyDrawResistances`), scenarios (`Scene_BuildSphereMesh`), and areas (`Area_BuildMinimap`, `Area_LiftBeamDraw`, `Area_HeShellsDrawGate`, `Area_MyriaStationSetTileCodes`).
- **Landon Hobbs** ([@landonhobbs9-bit](https://github.com/landonhobbs9-bit)): 14 commits and research reverse-engineering and naming battle mechanics, stat change tables (`g_BattleStatChangeStats`), dragon transformations, enemy skill learning, resistance rate tables, Influence and Examine flags, enemy event triggers, area-entry party spawn/placement, and Myria Station panel shifts.

Community research and PS1 decompilation tooling referenced by this project: [BoF3-Data-Doc](https://github.com/GlitchedDragon-dev/BoF3-Data-Doc) (GlitchedDragon-dev), [bof3-notes](https://github.com/glitch-in-the-herring/bof3-notes) / save and script editors (glitch-in-the-herring), [vast_violence](https://github.com/abyssonym/vast_violence) (abyssonym), `decomp-permuter` and `asm-differ` (simonlindholm), `m2c` (matt-kempster), `maspsx` (mkst), and `psx_psyq_signatures` (lab313ru).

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
