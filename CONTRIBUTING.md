# Contributing to bof3-decomp

bof3-decomp is a 100%-matched decompilation of *Breath of Fire III* (US, PlayStation, `SLUS-00422`):
all 428 code images compile to the retail bytes and build cleanly as portable 64-bit C
(`-DTARGET_PSX=0`). A good contribution preserves every matched byte, improves clarity with retail
evidence, and passes `make gate`. Open an issue before a large structural change.

## Quickstart

With a retail US disc dump in `inputs/external/` ([sizes and hashes](inputs/README.md)):

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git && cd bof3-decomp
make setup
make check
```

Without a disc (docs, tools, naming, portable-C work):

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git && cd bof3-decomp
tools/setup.sh --dev --no-payloads --no-sdk
make test
```

Keep disc dumps, extracted data, and toolchain artifacts local (Git ignores them). See
[`tools/README.md`](tools/README.md) for the full command reference.

## Workflow

1. **Pick a target.** Browse open issues or run `tools/checks/quality.py --queue` to find
   readability debt. Check [naming](docs/naming.md) and [conventions](docs/conventions.md) before
   inventing names or types.
2. **Make the change.** Rename symbols via `tools/build/symbol.py rename` so symbol rows,
   breadcrumbs, and references update together. If you add or move a `.c` unit or header, re-run
   `cmake -G Ninja -B build/cmake -S .`. If you change symbol names or struct aliases, regenerate
   `exports/port_manifest.json` with `.venv/bin/python tools/build/port_manifest.py`.
3. **Verify and gate.** Run `make check-<image>` (with `/` written as `+`) during iteration.
   Commit the changes before running `make format CHECK=1`, `make check-fast` and the full gate.
   Use `make gate` for `main` and `tools/pre_push.sh origin/enhanced` for `enhanced`.
4. **Commit and open a PR.** Branch from `main` (or `enhanced` only for `bof3-enhanced` hook and
   widescreen seams; general fixes land on `main` first and merge into `enhanced`; see
   [branches](docs/branches.md)). Keep one topic
   per PR, commit as `type(scope): subject` without trailers or tool attribution, fill the
   [pull request template](.github/PULL_REQUEST_TEMPLATE.md) with retail evidence for new names or
   types, and add the `ci` label to trigger CI checks.

Never commit game data, extracted assets, executables, PsyQ objects, analysis databases, or build
output; update generated files through their generator.

## Gameplay and review evidence

Preserve retail timing, controls, progression and presentation for valid inputs. Reproduce the
failure, then compare the same inputs before and after the fix. For a stalled event, check that
the next step runs once and that the ordinary path still takes the same number of frames.
Report the 428 PS1 SHA-1 comparisons separately from native smoke and gameplay tests. Name
the platforms exercised and any skipped checks.

The decomp smoke target has no gameplay renderer or audio capture. For visual, runtime or UI
changes in a downstream port, embed the matched before and after previews in the port PR and
link the corresponding `bof3-previews` entry. Use the same save, inputs, camera and frame.
Prefer game textures loaded from the player's retail data over placeholders. Keep extracted
assets local. Capture lossless WebP stills, 2x crops and H.264/AAC MP4 clips at 1280x720 or
higher with `+faststart` and a 3.5 MB limit per clip. Use the engine's original `--audio-out`
track and omit audio only for genuinely silent scenes.

## Release cadence

bof3-decomp is source-only and never tags or publishes releases. Accumulate matching changes on
`main` and sync them into downstream ports in substantial batched releases; avoid one-change port
releases unless urgent (security, data loss, or a critical regression). Keep versions and
changelogs coherent per repository.

## Questions and license

Ask in [Discussions](https://github.com/raulcorreia7/bof3-decomp/discussions) or open an
[issue](https://github.com/raulcorreia7/bof3-decomp/issues/new/choose). Security and conduct
reports: [SECURITY.md](SECURITY.md), [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

Source is released under [CC0 1.0](LICENSE); third-party components keep their own terms
([NOTICE](NOTICE)).

## Worktrees, branches, and engineering rules

- Work in your own topic branch and Git worktree, not a shared checkout of `main` or `enhanced`.
  Keep `third_party/bof3-decomp` copies inside ports read-only.
- Retail game fixes land through a pull request to `main` here first. After matching and review,
  forward-merge into `enhanced`, then sync into the Classic and Enhanced ports; never keep a
  retail-only fix downstream.
- Mods target Enhanced and base hook/mod work on `enhanced`; pack sources live in
  `bof3-modpacks` and public releases in `bof3-mods`.
- Extend the existing subsystem, test harness and build target. Prefer native tools such as
  `rg`, `fd` and Ninja. Remove dead wrappers, redundant macros and duplicate tests in the
  affected area. Keep macros for matching constraints or shared operations that need them.
- Follow [the include layers](config/include_layers.toml). Public headers include only their
  own unit or lower layers. Format headers contain data layouts and assertions only.
- Keep [host interfaces](docs/seams.md) narrow. Use C functions, plain data records, explicit
  widths, lengths and ownership. Keep host types and allocation details behind the interface.
  Preserve retail layout assertions and test both pointer widths when changing memory access.
- Use explicit state machines or data tables for lifecycle transitions. Validate extension
  points, use domain names without redundant `Bof3` or `BOF3_` prefixes and test observable
  behavior deterministically.
