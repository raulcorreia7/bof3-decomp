# Tools

Every routine task is one command from the repository root. `<image>` is a target id with `/` written
as `+`. The CMake targets run as `cmake --build <build-dir> --target <name>`.

## Tasks

- Set up: `tools/setup.sh --dev` (`--matching`, `--no-payloads`, `--no-sdk`) ([toolchain: setup](../docs/toolchain.md#setup))
- Check the disc, extracted files, images: `tools/build/disc.py verify` ([toolchain: disc](../docs/toolchain.md#disc-manifest))
- Build and check every image: `cmake --build build/cmake --target check` ([toolchain: commands](../docs/toolchain.md#commands))
- Check one image: `cmake --build build/cmake --target check-<image>`
- List every image's C sources with no disc: `tools/build/emit_units.py [--output FILE]`
- Describe every image with no disc: `tools/build/emit_images.py --output-dir DIR`
- Export or verify the port manifest: `tools/build/port_manifest.py --check`
- Run every check before a push: `cmake --build build/cmake --target pre-push` ([pre-push](#pre-push))
- Compare one function with retail: `tools/match.sh <target>@0x<ADDR>` ([match.sh](../docs/toolchain.md#matchsh))
- Rename a function or global everywhere: `tools/build/symbol.py rename OLD NEW` ([rename steps](../docs/naming.md#rename-steps))
- Generate or check the message-id header: `tools/build/message_ids.py` (`--check`, `--rewrite`, `--seed`, `--list`) ([messages](../docs/conventions.md#message-ids))
- Count readability debt, gate touched files: `tools/checks/quality.py`, `--queue`, `--diff BASE`, `--markdown [--update]`
- Check, list or write address breadcrumbs: `tools/checks/crumbs.py`, `--tsv PATH`, `--fix`
- Check function linkage: `tools/checks/linkage.py [--count]`
- Check plain-C compilation and symbol rows (PSX compiler): `python3 tools/checks/psx_plain.py <build-dir>/plain-flags.txt`
- Check 32-bit host compilation and signature hazards: `tools/checks/host_c32.py [--list] [--count]`
- Check prototype parameter names: `tools/checks/prototypes.py [--list] [--count] [--fix CLASS --skip NAMES]`
- Format: `cmake --build build/cmake --target format` (or `tools/format.sh`)
- Write the progress report: `cmake --build build/cmake --target report`
- Set up a worktree for parallel work: `tools/worktree.sh --from <checkout> [--dir <dir>] <branch>`

## Pre-push

`pre_push.sh [BASE_REF]` (CMake target `pre-push`) runs the checks in `tools/gate.txt`, one line each,
and keeps the logs in `build/pre-push/`. Commit first: the checks compare commits, so a tree with
uncommitted changes fails before any check runs. `BASE_REF` defaults to the newest of `public/main`,
`origin/main` and `main`.

| Check           | Fails when                                                                               | Needs    |
| --------------- | ---------------------------------------------------------------------------------------- | -------- |
| `check`         | an image differs from its retail SHA-1                                                   | disc     |
| `check-headers` | a public header does not compile alone                                                   | compiler |
| `objdiff`       | a unit has no compiled object, or the objdiff project cannot be written                  | disc     |
| `psx-plain`     | a source does not build as plain C or references a symbol with no row or definition      | compiler |
| `check-tree`    | an added line breaks source-tree rules (asm labels, raw addresses, guards, K&R, enums)   | none     |
| `check-asm`     | there are more `INCLUDE_ASM` or `extern` lines in `.c` files than at the base ref        | none     |
| `check-format`  | C, Python, TOML or Markdown differs from the formatter                                   | none     |
| `shell`         | a script in `tools/` or `bin/` has a syntax error or ShellCheck warning                  | none     |
| `test`          | a tool test fails                                                                        | none     |
| `markers`       | a definition in `src/` lacks one status marker, or a change adds a `NON_MATCHING` draft  | none     |
| `names`         | a new name carries an 8-digit address, a baseline name is gone, or `argN` is added       | none     |
| `linkage`       | a function's `static`/extern linkage or header prototype disagrees with its uses         | none     |
| `host-c32`      | a source fails host 32-bit C compilation or has an unkept signature hazard warning       | compiler |
| `prototypes`    | a prototype omits/mismatches parameter names or uses `f()` without a kept row            | none     |
| `portability`   | a platform `#if`, dialect syntax, or raw address appears outside `mem.h` / `match.h`     | none     |
| `crumbs`        | a named definition lacks its `/* func_ADDR */` or `/* D_ADDR */` breadcrumb              | none     |
| `addrs`         | a symbol address recorded on `main` is removed                                           | none     |
| `kept`          | a named helper, define, global, type, member or function is lost or degraded             | none     |
| `matches`       | a `MATCH` function at base is no longer inside `MATCH` C; prints the count at HEAD        | none     |
| `quality`       | a touched file gains casts, fake helpers, `func_`/`D_` names or pasted bodies            | none     |
| `order`          | declarations or symbols in a changed file are out of their recorded order                | none     |
| `include-layers` | a public header includes a higher/peer layer or a format header declares state/code      | none     |
| `message-ids`    | `include/menu/message_ids.h` is stale or a message id is missing from `messages.def`     | none     |
| `port-manifest` | `exports/port_manifest.json` is stale relative to the committed config and sources        | none     |

## Layout

- `tools/harness/`: generic PS1 decompilation build, C-parsing, DMPSX, Splat, and link-script harness.
- `tools/bof3/`: BOF3-specific domain models (EMI/disc catalog, target manifests, layouts, symbols, status, diff report).
- `tools/build/`: build-time, manifest, and developer CLI entrypoints called by CMake and `Makefile`.
- `tools/checks/`: gate and quality checkers listed in `tools/gate.txt`.
- `tools/tests/`: unit tests run by `pytest`.
- `tools/*.sh`: shell entrypoints (`pre_push.sh`, `format.sh`, `setup.sh`, `match.sh`, `worktree.sh`, `check_tree.sh`, `check_asm.sh`).
