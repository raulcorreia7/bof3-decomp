# Agent rules

`bof3-decomp` is a 1:1 byte-matching decompilation of *Breath of Fire III* (US, PS1, `SLUS-00422`):
all 428 code images compile to the retail bytes (`TARGET_PSX=1`) and build as portable 64-bit C
(`TARGET_PSX=0`). Preserve every matched function's bytes. Follow [CONTRIBUTING.md](CONTRIBUTING.md)
for engineering rules and checks.

## Branches and workspace

| Branch     | Role                                                                   | Consumer                         |
| ---------- | ---------------------------------------------------------------------- | -------------------------------- |
| `main`     | 1:1 matching PS1 C + native-portability baseline                       | `bof3-classic`, release matching |
| `enhanced` | `main` + minimal hook, widescreen, and QoL seams (`config/hooks.toml`) | `bof3-enhanced` only             |

- Work in a topic branch and Git worktree under `../bof3-decomp-<topic>` with
  `git config --local core.fsmonitor false`; never edit a shared `main` or `enhanced` checkout and
  never create worktrees or build directories under `/tmp`. Keep `third_party/bof3-decomp`
  checkouts inside ports read-only.
- `config/hooks.toml`, `include/hooks/mods.h`, and `include/hooks/text.h` live on `enhanced`, not
  `main`. Land matching, portability, UB, header, build, and shared-doc fixes on `main` first; keep
  `enhanced` limited to hook, widescreen, and mod seams, integrating `main` via `git merge` (never
  rebase).
- Verify both `MATCHING=1` (428/428 PS1 retail SHA-1) and `!MATCHING` (native 64-bit build and
  smoke tests). Guard 64-bit widened-scratchpad offsets with `SP_PTR` helpers, and when fixing a
  bug, search for and fix every affected occurrence systematically with regression coverage.
- **Boy Scout zero sprawl:** `bof3-status` owns progress reporting only; `bof3-previews` owns visual
  previews. Prefer standard toolchain, `Makefile`, `CMake`, `rg`, `fd`, `ast-grep`, and existing
  check scripts over custom wrappers; delete dead wrappers, duplicate tests, and bloat when touching
  an area. Verify claims empirically and report caveats honestly.

## Code style and seam hygiene

- **No multi-statement inline `PORT(...)`/`FIX(...)` blocks:** Encapsulate every non-matching
  portability or bugfix seam behind a named helper or seam macro (in `include/platform/` or the
  owning header) so retail function bodies stay clean single readable statements
  (`tools/checks/port_guards.py`).
- **Explicit retail vs non-retail provenance:** Original PS1 retail definitions carry `MATCH`
  (`tools/checks/markers.py`). Every non-retail helper definition (in `include/platform/`,
  `include/hooks/`, or non-retail `#if` branches) must prefix its signature with a zero-cost
  provenance qualifier: `PORT_HELPER`, `FIX_HELPER`, or `MOD_HELPER`
  (`include/platform/attributes.h`, enforced by `tools/checks/port_guards.py`).
- **Domain-focused comments:** Explain what a function, symbol, or invariant means in game-domain
  terms (and why when non-obvious); never restate how the code executes line by line.

## Subsystem owners and entry points

All 428 images are configured under `config/exe/*/splat.yaml` and `config/emi/**/splat.yaml`. See
[docs/subsystems.md](docs/subsystems.md) for the full record table and debt ledger.

- **Engine (`src/engine/`):** `actor`, `area`, `camera`, `cd`, `emi`, `game/00`, `gfx`, `input`,
  `party`, `sdk`, `slus`, `sound`, `state`, `sys`, `ui`, `worldmap`.
- **Standalone, shared, and overlays:** `src/logo/`, `src/shared/` (`.inc.c` shared across overlay
  groups), and `src/overlays/` (`area`, `battle`, `bmagic`, `boss`, `commu`, `menu`, `plchar`,
  `scenario`, `title`).
- **Main executable (`exe/slus_004_22`, `0x80096800`):** `SYS_Main` in `src/engine/sys/boot/boot.c`
  initializes the runtime, runs the logo player, registers `SYS_StartFrontend`
  (`src/engine/sys/boot/sys_frontend.c`), and enters the frame loop.
- **Logo executable (`exe/logo`):** `__SN_ENTRY_POINT` in `src/logo/__SN_ENTRY_POINT.c` clears BSS
  and tail-jumps to `Logo_Main` in `src/logo/playback.c`.
- **Resident base overlay (`emi/etc/game/00`, `0x80195800`):** loaded by `SYS_EnterFrontend` in
  `src/engine/sys/boot/sys_frontend.c`; owns shared record tables (`config/link.toml`).

## Matching and decompilation workflow

Functions are addressed as `TARGET@0xADDRESS` (for example `exe/slus_004_22@0x8014AA04`).

1. Pick a target from open issues or `tools/checks/quality.py --queue` and inspect against retail
   with `make match FUNC=TARGET@0xADDRESS` (`tools/match.sh`).
2. Follow [docs/naming.md](docs/naming.md), [docs/conventions.md](docs/conventions.md),
   [docs/layout.md](docs/layout.md), and [docs/units.md](docs/units.md); rename symbols via
   `tools/build/symbol.py rename OLD NEW`.
3. Re-run `cmake -G Ninja -B build/cmake -S .` after adding or moving headers, `.c` units, or
   `asm/<target>/hand/<unit>.s`. Regenerate `exports/port_manifest.json` with
   `.venv/bin/python tools/build/port_manifest.py` after symbol or struct-alias changes.
4. Check the changed image with `make check-<image>` (write `/` as `+`), commit, and run gates. See
   [docs/matching.md](docs/matching.md) for GCC 2.7.2 diagnosis tactics.

## Native and port headers

Game code stays plain C89 without platform `#ifdef` blocks; platform differences live in seam
folders ([docs/portability.md](docs/portability.md), [docs/seams.md](docs/seams.md)):

- **Build axes (`include/platform/config.h`):** `TARGET_PSX`, `PSX_ABI`, `MATCHING`, `USE_ASM`,
  `AVOID_UB`, and `DECOMP_FEATURE_WIDESCREEN`.
- **Umbrella headers:** `include/types.h`, `include/common.h`, and `include/game.h`.
- **Platform and host headers:** `include/platform/` (`platform.h`, `types.h`, `mem.h`, `sdk.h`,
  `attributes.h`, `seams.h`, `runtime.h`, `assert.h`, `psx/psyq/`, `native/`), `include/hooks/`
  (`hooks.h`, `gameplay.h`, `overlay.h`, `runtime.h`, `viewport.h`), and `include/match/`
  (`match.h`, `bss_aliases.h`).

## Verification

Commit changes first (the gate compares commits), then run checks from
[tools/README.md#pre-push](tools/README.md#pre-push) (`tools/gate.txt`):

- Full gate (with US disc): `make gate` (`tools/pre_push.sh`); single image: `make check-<image>`.
- Disc-free: `tools/setup.sh --dev --no-payloads --no-sdk`,
  `cmake --build build/cmake --target native-smoke`, `make test`, `tools/pre_push.sh`.
- Formatting and lint: `make format` (`CHECK=1` to verify only) or `dprint check` for Markdown,
  TOML, and JSON. Cross-target compile probe: `python3 tools/checks/native_clang.py build/cmake <triple>`.

## Known limitations

- **Compiler residual:** `exe/slus_004_22@0x80162B08` has a delay-slot difference in raw GCC 2.7.2
  `cc1` ([toolchain](docs/toolchain.md#known-compiler-residuals)); `third_party/maspsx` requires the
  `aspsx-div-branch-delay-nop` fix ([toolchain](docs/toolchain.md#maspsx-fork-rationale)).
- **Assembly-linked units:** SLUS LZ77 (`LZ77_DecodeBegin`, `LZ77_DecodeStep`,
  `LZ77_RestoreRegisters`, `LZ77_CopyBytes`) and `src/logo/__SN_ENTRY_POINT.c` link assembly under
  `#if USE_ASM` with C89 models under `#else`.
- **Kept exceptions (`config/kept/portability.toml`):** `src/engine/sdk/SpuGetKeyStatus.c` keeps its
  verbatim PsyQ `long`/`unsigned long` signature (`direct-sdk`); retail UB sits behind `AVOID_UB`.
- **Tooling scope:** CI is disc-free (`make check` and `make disc` need a local US disc;
  [docs/ci.md](docs/ci.md)); `tools/checks/native_clang.py` checks codegen/layout only; `objdiff-cli`
  and Rizin are external ([third_party/README.md](third_party/README.md)).

## Git and pull requests

- `bof3-decomp` is source-only and never tags or publishes releases. Land all changes via PR; never
  push directly to `main`, amend, force-push, rebase, or stash.
- PR titles must follow `type(scope): subject` (no final period); PR bodies must have `## What`,
  `## Why`, and `## Checks` in that order (`tools/checks/pr.py`). Add the `ci` label to trigger CI.
- Never commit copyrighted disc data, extracted assets, PsyQ binaries, private runner labels, AI
  co-author trailers, or em/en dashes and spaced double-hyphens.
- Never read another decompilation of this game, except the 2001 PC port decompilation
  (`github.com/kerokline/BreathOfFire3PCPort`) as a guide to structure only.
- Only the owner adds a `Match-Removed` line.
- Companion public repos: `bof3-classic` (`main`), `bof3-enhanced` (`enhanced`), `bof3-modpacks`,
  `bof3-mods`, `bof3-downloads`, `bof3-tools`, `bof3-player`, `bof3-wiki`, `bof3-status`,
  `bof3-previews`. Start lookup at [docs/README.md](docs/README.md) and [llms.txt](llms.txt).

## Previewing changes and PR previews

Decomp verifies parity with `make check-fast` and `make check` (with a local US disc for full
matches). Visual PR evidence lives in [bof3-previews](https://raulcorreia7.github.io/bof3-previews/)
as pure data (`site.json`, `public/previews/catalog.json`, and track manifests for share, Open
Graph, and reproduction) with zero code edits; the canonical fleet flow runs local previews with
`make preview` or `bof3 studio`. CI publishes a PR preview summary and artifact; run
`make preview-pr PR=<N>` to reproduce that bundle locally. Keep previews free of retail data,
disc images, private repository names, runner names, and local paths.
