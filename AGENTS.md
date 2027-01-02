# Agent rules

`bof3-decomp` is the 1:1 byte-matching C89 source of truth for *Breath of Fire III* (US, PS1,
`SLUS-00422`): all 428 code images compile to retail bytes (`MATCHING=1`, `TARGET_PSX=1`) and build
as portable 32/64-bit and `wasm32` C (`TARGET_PSX=0`). Follow [CONTRIBUTING.md](CONTRIBUTING.md) and
start lookup at [docs/README.md](docs/README.md) and [llms.txt](llms.txt).

## Branches and canonical exports

| Branch     | Role                                                                   | Consumer                         |
| ---------- | ---------------------------------------------------------------------- | -------------------------------- |
| `main`     | 1:1 matching PS1 C89 + portable native baseline                        | `bof3-classic`, release matching |
| `enhanced` | `main` + minimal hook, widescreen, and QoL seams (`config/hooks.toml`) | `bof3-enhanced` only             |

- Work in a topic branch and Git worktree under `../bof3-decomp-<topic>` with
  `git config --local core.fsmonitor false`; never edit a shared `main` or `enhanced` checkout and
  never place worktrees or build directories under `/tmp`. Keep `third_party/bof3-decomp` read-only
  in downstream ports.
- Land retail, matching, portability, UB, header, export, and shared tooling fixes on `main` via PR
  first, then forward-merge `main` into `enhanced` with a true 2-parent merge (never rebase). Keep
  `config/hooks.toml`, `include/hooks/mods.h`, and `include/hooks/text.h` on `enhanced` only.
- **Canonical data exports:** `bof3-decomp` owns `exports/port_manifest.json`
  (`tools/build/port_manifest.py`) and `exports/encounter_table.json`
  (`tools/build/encounter_table.py`, recording all 55 scripted encounters, 35 bosses, 19 party
  archives, 200 areas, 228 abilities, and retail camera defaults). Regenerate through the generator
  after symbol, layout, or encounter changes and verify with `--check`.
- **Entry points:** `exe/slus_004_22` (`SYS_Main` in `src/engine/sys/boot/boot.c`), `exe/logo`
  (`src/logo/playback.c`), and resident `emi/etc/game/00` (`src/engine/game/00/`). All 428 images
  live under `config/{exe,emi}/**/splat.yaml`; see [docs/subsystems.md](docs/subsystems.md).

## C89 parity, ABI, and seam hygiene

- **Strict 428/428 + 64-bit/wasm32 ABI hygiene:** Preserve every matched PS1 byte (`MATCHING=1`)
  and keep `!MATCHING` clean across 32-bit, 64-bit, and `wasm32`. Every cross-overlay prototype
  must match its definition's exact return type and parameter list (`void` vs `s32` mismatches like
  `Battle_InitEncounter` trap `wasm32` at runtime and are rejected by `tools/checks/sources.py`).
- **Narrow C/POD seams and provenance:** Keep game C plain C89 without platform `#ifdef` blocks
  ([docs/portability.md](docs/portability.md), [docs/seams.md](docs/seams.md)). Guard widened
  64-bit scratchpad and struct offsets with typed members or `SP_PTR` helpers, encapsulate
  non-retail fixes behind named macros or `PORT_HELPER`/`FIX_HELPER`/`MOD_HELPER` functions
  (`tools/checks/port_guards.py`), and keep `MATCH` on retail definitions.
- **Systematic fixes and known exceptions:** When fixing a UB or bounds bug, audit every sibling
  site and add regression coverage in existing `tools/tests/` files. Assembly-linked units (SLUS
  LZ77 and `src/logo/__SN_ENTRY_POINT.c`) keep C89 models under `#if USE_ASM` / `#else`;
  `src/engine/sdk/SpuGetKeyStatus.c` stays in `config/kept/portability.toml` (`direct-sdk`).

## Tooling and verification

- **Physics-limit engineering on tooling and native hot paths:** compute hardware floors (memory
  bandwidth, cycles per frame, core scaling, p99 latency) before optimizing; reject caches,
  timeouts, limits, and caps as crutches until the underlying code is fast; keep only paired
  measured wins.
- **Aggressive `tools/` zero-sprawl ablation:** enforce `ripwire --quality-delta` 0 gating and
  `ripwire --dead-code` 0 without waivers, `ast-grep` structural invariants, and continuous
  deletion of dead scripts, stale docs, and duplicate tests. Keep `tools/` lean and load-bearing.
  Prefer native toolchain primitives (`CMake`, `Ninja`, `Makefile`, `rg`, `fd`, `ast-grep`) and
  existing scripts over wrappers. Re-run `cmake -G Ninja -B build/cmake -S .` after adding or
  moving `.c` units or headers.
- **Shift-left gates (commit first):** Run `make format CHECK=1`, `make check-fast`, and the full
  gate `make gate` (`tools/pre_push.sh`, or `tools/pre_push.sh origin/enhanced` on `enhanced`)
  before pushing; verify `428/428` PS1 SHA-1 (`make check`, or `make check-<image>` per image) plus
  `native-smoke`, `psx-plain`, `host-c32`, `port-manifest`, and
  `tools/build/encounter_table.py --check --verify-disc build/disc/BIN`.
- **Disc-free environment:** CI is disc-free (`tools/setup.sh --dev --no-payloads --no-sdk`,
  `cmake --build build/cmake --target native-smoke`, `make test`, `tools/pre_push.sh`). Diagnose a
  single-function PS1 diff with `make match FUNC=TARGET@0xADDRESS` (`tools/match.sh`) and verify
  release pins with `tools/checks/markers.py` and `tools/checks/matches.py`.

## Pull requests and previews

- **Consolidated PRs, source-only repo:** `bof3-decomp` never tags or publishes releases. Batch
  related changes into clean, consolidated PRs; never push directly to `main`, amend, force-push,
  rebase, or stash. Only the owner adds a `Match-Removed` line.
- **PR metadata and privacy:** Titles use `type(scope): subject` (no trailing period); bodies
  contain `## What`, `## Why`, and `## Checks` in order (`tools/checks/pr.py`); add the `ci` label
  to trigger CI. Never commit copyrighted media, PsyQ binaries, local paths, private runner or repo
  names, AI co-author trailers, or em/en dashes. Never read another decompilation of this game
  except the 2001 PC port (`github.com/kerokline/BreathOfFire3PCPort`) for structure only.
- **Pure-data `bof3-previews`:** Decomp verifies parity via `make check-fast` and `make check`.
  Downstream visual PR proofs live in [bof3-previews](https://raulcorreia7.github.io/bof3-previews/)
  as pure JSON data (`site.json`, `public/previews/catalog.json`, and track manifests) with zero
  source edits; in `bof3-previews`, run `make preview` for local previews and
  `make preview-pr PR=<N>` to inspect CI bundles (`bof3 studio` runs from `bof3-tools`). Companion
  repos: `bof3-classic`, `bof3-enhanced`, `bof3-modpacks`, `bof3-mods`, `bof3-downloads`,
  `bof3-tools`, `bof3-player`, `bof3-wiki`, `bof3-status`, `bof3-previews`, `openbof3`,
  `bof3-studio`.
