# Tools

Every routine task is one command from the repository root. `<image>` is a target id with `/` written
as `+`. The CMake targets run as `cmake --build <build-dir> --target <name>`.

## Tasks

- Set up: `tools/setup.sh --dev` (`--matching`, `--no-payloads`, `--no-sdk`, `--check`)
- Check the disc, extracted files, images: `tools/build/disc.py verify`
- Build and check every image: `cmake --build build/cmake --target check`
- Check one image: `cmake --build build/cmake --target check-<image>`
- List every image's C sources with no disc: `tools/build/emit_units.py [--output FILE]`
- Describe every image with no disc: `tools/build/emit_images.py --output-dir DIR`
- Export or verify the port manifest: `tools/build/port_manifest.py --check`
- Export or verify the canonical encounter table: `tools/build/encounter_table.py --check`
- Run every check before a push: `cmake --build build/cmake --target pre-push` ([pre-push](#pre-push))
- Compare one function with retail: `tools/match.sh <target>@0x<ADDR>`
- Generate or check the message-id header: `tools/build/message_ids.py` (`--check`, `--rewrite`, `--seed`, `--list`)
- Check function linkage: `tools/checks/linkage.py [--count]`
- Check plain-C compilation and symbol rows (PSX compiler): `python3 tools/checks/psx_plain.py <build-dir>/plain-flags.txt`
- Check 32-bit host compilation and signature hazards: `tools/checks/host_c32.py [--list] [--count]`
- Format: `cmake --build build/cmake --target format` (or `tools/format.sh`)
- Write the progress report: `cmake --build build/cmake --target report`
- Set up a worktree for parallel work: `tools/worktree.sh --from <checkout> [--dir <dir>] <branch>`

## Pre-push

`pre_push.sh [BASE_REF]` (CMake target `pre-push`) runs the checks in `tools/gate.txt`, one line each,
and keeps the logs in `build/pre-push/`. Commit first: the checks compare commits, so a tree with
uncommitted changes fails before any check runs. `BASE_REF` defaults to the newest of `public/main`,
`origin/main` and `main`.

| Check              | Fails when                                                                                                                                      | Needs    |
| ------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------- | -------- |
| `check`            | an image differs from its retail SHA-1                                                                                                          | disc     |
| `check-headers`    | a public header does not compile alone                                                                                                          | compiler |
| `objdiff`          | a unit has no compiled object, or the objdiff project cannot be written                                                                         | disc     |
| `native`           | the native host program fails to compile, link, or boot to the first frame boundary                                                             | none     |
| `psx-plain`        | a source does not build as plain C or references a symbol with no row or definition                                                             | compiler |
| `check-tree`       | an added line breaks source-tree rules (asm labels, raw addresses, guards, K&R, enums, `.c` externs, signature mismatches)                      | none     |
| `check-format`     | C, Python, TOML, Markdown or shell scripts fail formatting, type-checking or ShellCheck                                                         | none     |
| `test`             | a tool test fails                                                                                                                               | none     |
| `markers`          | a definition in `src/` lacks one status marker, or a change adds a `NON_MATCHING` draft                                                         | none     |
| `linkage`          | a function's `static`/extern linkage or header prototype disagrees with its uses                                                                | none     |
| `host-c32`         | a source fails host 32-bit C compilation or has an unkept signature hazard warning                                                              | compiler |
| `portability`      | a platform `#if`, dialect syntax, or raw address appears outside the seam headers                                                               | none     |
| `addrs`            | a symbol address recorded on `main` is removed                                                                                                  | none     |
| `matches`          | a `MATCH` function at base is no longer inside `MATCH` C; prints the count at HEAD                                                              | none     |
| `include-layers`   | a public header includes a higher/peer layer or a format header declares state/code                                                             | none     |
| `message-ids`      | `include/menu/message_ids.h` is stale or a message id is missing from `messages.def`                                                            | none     |
| `mod-hooks`        | an inventory or zenny write is missing from `docs/mod-hooks.md`, a reward site loses its hook, or a hook site's arguments disagree with `config/hooks.toml` | none     |
| `port-manifest`    | `exports/port_manifest.json` is stale relative to the committed config and sources                                                              | none     |
| `alias-offsets`    | a host interior alias in `include/match/bss_aliases.h` lands at the wrong retail byte offset, or a host `extern` names an undefined address     | none     |
| `array-sizes`      | a game array has an empty or literal bound                                                                                                      | none     |
| `layout-ownership` | a gated image has an unowned data/BSS gap, overlap, or missing symbol size                                                                      | none     |
| `port-guards`      | a source uses a multi-statement/braced inline `PORT(...)`/`FIX(...)` block or an untagged non-retail helper function                            | none     |
| `branch-hygiene`   | a `HOOK_PROVIDER_ENABLED` guard lacks `#else`, a `HOOK_*` macro call omits `hooks/*.h`, or (`--diff`) `enhanced` drifts outside the allowlist   | none     |

## Layout

- `tools/harness/`: generic PS1 decompilation build, C-parsing, DMPSX, Splat, and link-script harness.
- `tools/bof3/`: BOF3-specific domain models (EMI/disc catalog, target manifests, layouts, symbols, status).
- `tools/build/`: build-time, manifest, and developer CLI entrypoints called by CMake and `Makefile`.
- `tools/checks/`: gate checkers listed in `tools/gate.txt`.
- `tools/tests/`: unit and runtime regression tests run by `pytest`.
- `tools/*.sh`: shell entrypoints (`pre_push.sh`, `format.sh`, `setup.sh`, `match.sh`, `worktree.sh`, `check_tree.sh`, `fetch_verified.sh`, `psyq.sh`).
