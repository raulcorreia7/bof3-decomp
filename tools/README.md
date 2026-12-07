# Tools

Every routine task is one command from the repository root. `<image>` is a target id with `/` written
as `+`. Run each Python tool with `.venv/bin/python tools/<name>.py` or directly (`tools/<name>.py`);
`--help` prints its verbs and examples. The Meson names run as `meson compile -C build/meson <name>`.

## Tasks

- Set up: `tools/setup.sh --dev` (`--matching`, `--no-payloads`, `--no-sdk`) ([toolchain: setup](../docs/toolchain.md#setup))
- Check the disc, extracted files, images: `tools/disc.py verify` ([toolchain: disc](../docs/toolchain.md#disc-manifest))
- Build and check every image: `meson compile -C build/meson check` ([toolchain: commands](../docs/toolchain.md#commands))
- Check one image: `meson compile -C build/meson check-<image>`
- List the open functions, shortest first: `tools/worklist.py -n 10 [--image <glob>]`
- List one lane's open functions in match order: `tools/worklist.py --image <glob> [--except <name>] --order strategy [--measure]`
- Write rows for another program: `<tool> --jsonl` (worklist, quality `--queue`, symbol refs)
- Run every check before a push: `meson compile -C build/meson pre-push` ([pre-push](#pre-push))
- Compare one function with retail: `tools/match.sh <target>@0x<ADDR>` ([match.sh](../docs/toolchain.md#matchsh))
- Permute a near match: `tools/permuter_import.py src/<path>/<Name>.c` ([permuter](../docs/toolchain.md#permuter))
- Run the near-miss loop: `tools/near_miss.sh <target>@0x<ADDR> src/<path>/<Name>.c [SECONDS]` ([permuter](../docs/toolchain.md#permuter))
- Compare one function by opcode, registers ignored: `tools/opcode_diff.py <target>@0x<ADDR> [context]` ([match tools](#match-tools))
- Show GCC's register-allocation dumps: `tools/rtl_dump.sh <file.c> [letters] [func]`
- Rank the values that live across a call: `tools/alloc_priority.py <file.c> <func>`
- Rewrite bodies by rule and keep what still matches: `tools/bodyfit.py [--apply] [--rules goto_skip,...] <file-or-dir>...` ([bodyfit](#match-tools))
- Print assembly, attempts and C file: `tools/match_context.sh <target>@0x<ADDR>`
- Append an attempts row: `tools/attempts.py add --function <target>@0x<ADDR> --tried TEXT`
- Try one C body for an assembly function: `tools/try_body.py <target>@<func> body.c` ([try body](#try-body))
- Draft one function with m2c, write its seed bundle: `tools/seed.py <target>@<func>` ([seed](#seed))
- Find twins in one image: `bin/coddog match <target> <func> -t 0.95` ([coddog](../docs/toolchain.md#coddog))
- Rename a function or global everywhere: `tools/symbol.py rename OLD NEW` (an address name: `--image <target> --local`); its layout rows and unit file follow, unless the unit holds other functions: it keeps its name ([rename steps](../docs/naming.md#rename-steps))
- Rename parameters: `tools/symbol.py params <func> old=new ...`
- Rank units to name first: `tools/symbol.py refs src/<path>`
- Find the symbol and member at an address: `tools/symbol.py at <target> 0x<ADDR>` ([lookup](#lookup))
- Find the member at a record offset: `tools/symbol.py member <Type> 0x<OFF>`
- List every reference to a symbol: `tools/symbol.py uses <Name>` or `tools/symbol.py uses <target>@0x<ADDR>`
- Find the name of a bare number: `tools/symbol.py value 0x<NN> [--image <target>] [--type <EnumOrPrefix>]`
- Add a symbol row: `tools/symbol.py add <target> <Name> 0x<ADDR> --source "<description>"` ([symbols](../docs/layout.md#symbols-and-the-link))
- Check the symbol table: `tools/symbol.py check` ([symbols](../docs/layout.md#symbols-and-the-link))
- Generate the message-id header: `tools/message_ids.py` (`--check`, `--rewrite`, `--seed`, `--list`) ([messages](../docs/conventions.md#message-ids))
- Count readability debt, gate touched files: `tools/quality.py`, `--queue`, `--diff BASE`, `--markdown [--update]` ([quality](#quality))
- Check, list or write the address breadcrumbs above every definition: `tools/check_crumbs.py [REF]`, `--tsv PATH`, `--fix`
- List every function's linkage and what differs: `tools/linkage_audit.py [--tsv PATH]`; make the extern functions only their own file uses `static`, one image-verified transaction each: `tools/static_transactions.py TSV PREFIX LOG.json`
- Check every source compiles as 32-bit C: `tools/check_c32.py [--list]`
- Check every function's signature against its callers (host gcc `-Wreturn-type -Wcast-function-type -Wuninitialized -Wincompatible-pointer-types -Wint-conversion -Wimplicit-function-declaration`): `tools/check_hazards.py [--list] [--count]`
- Check every prototype names its parameters as its definition does, with no `f()` declarations (`config/prototypes-kept.tsv`): `tools/check_prototypes.py [--list] [--count] [--fix CLASS --skip NAMES]`
- Check type loss between two revisions: `tools/typeloss.py HEAD~5 HEAD`
- Format: `meson compile -C build/meson format` (or `tools/format.sh`) ([toolchain: commands](../docs/toolchain.md#commands))
- Write the progress report: `meson compile -C build/meson report` ([toolchain: commands](../docs/toolchain.md#commands))
- Set up a worktree for parallel work: `tools/worktree.sh --from <checkout> [--dir <dir>] <branch>` ([worktrees](#worktrees))
- Read bytes through Rizin: `bin/rz <target> 'pdf @ <func>'` ([rizin](../docs/toolchain.md#rizin))

## Try body

`try_body.py` puts a C body in place of one `INCLUDE_ASM(<func>);` line, runs `tools/match.sh` and
keeps the edits only on `match`; otherwise it restores each touched file.

```sh
tools/try_body.py <target>@<func> body.c        # or `-` for stdin
tools/try_body.py --batch rows.tsv              # rows: <target>@<func> <TAB> body.c
```

A line `@decl <declaration>` in the body file (an `extern`, a prototype or a `#define`) moves to the
image header, the first include of the C file, unless an include already declares the name. Output:
`EXACT`, `FAIL` with the first difference, or `SKIP`.

## Match tools

Helpers for one function against the retail bytes; each prints its usage with `--help`.

- `opcode_diff.py` aligns the two sides of `match.sh --diff` on opcodes only; the last line is
  `hunks N retail R cand C`.
- `rtl_dump.sh` leaves the raw GCC passes and compiler log in the printed directory. Use an empty
  `OUT` for each trial; a failed compile is not a dump.
- `alloc_priority.py` lists each value that lives across a call, its estimated allocator score,
  final register or `STACK`, and first setter. Pass `--dumps DIR` to read the same `lg` snapshot
  without compiling again. The rows describe that snapshot, not later source edits.
- `bodyfit.py` parses each `MATCH` body into a statement tree, applies one rewrite rule at a time
  (`goto_skip`, `goto_jump`, `goto_loop`, `retcollapse`, `cast_drop`, `fake_drop`, `reg_plain`),
  compiles the unit through `match.sh` with `MATCH_SRC` and keeps a rewrite only when the function's
  bytes are identical and the compile adds no warning. A chain of steps must also read better than the
  original (fewer gotos, no deeper than 3, no new double parentheses or dead temporaries). Comments
  stay on the next surviving statement; only one that names a removed `goto` is dropped and logged.
  Misses go to `--tsv` with the first differing instruction. At most 6 workers compile at once.
  `--stats` counts candidate sites without compiling. Write a body variant by hand and test it with
  `MATCH_SRC=FILE tools/match.sh <target>@0x<ADDR>`; `MATCH_LOG=FILE` also keeps the compiler's warnings.
- `match_context.sh` prints the assembly, the last three rows of `config/attempts.jsonl` and the C
  file that holds the function's `INCLUDE_ASM`.

```sh
tools/opcode_diff.py exe/slus_004_22@0x801530D0 2
tools/alloc_priority.py src/engine/area/map/area_cell_draw_ring.c Area_CellDrawRing
```

## Seed

`tools/seed.py <target>@<func>` writes the m2c draft, callers and callees of one function into
`work/<image>/<ADDR>/`, and keeps a draft that `tools/try_body.py` proves exact. The m2c context
declares `g_SpadView`, a pointer to the mode's work record, so drafts name members instead of
`->unkN`; a context without a complete record keeps the raw cell.

## Lookup

`symbol.py` answers questions about the symbols; `symbol.py --help` documents each verb: `at`, `member`,
`uses` and `value`. The first `uses` query in an image analyses its Rizin project and caches the
references under `build/symbol-xrefs`.

## Quality

`quality.py` counts, per directory and in total: matched functions still named `func_<ADDR>`, `D_`
and `unk_` tokens, raw width casts, harmful fake helpers, bare integer literals at an enum argument (`literal_args`, roles in `ENUM_ARGS` and enum-typed prototypes), scalar arrays holding four or more retail addresses (`packed`), bare `do { } while (0)` blocks (`blocks`, trended), `FAKE:` notes, and bodies pasted into
several images under one name (`pasted`, one `Name.h` is the rule) or several names (`twins`).
`--queue` lists files worst first. `--diff BASE` compares BASE (at its merge-base with `--to`,
default `HEAD`) with `--to` and exits 1 when `casts`, `harmful`, `literal_args`, `packed` or `pasted` rose over the touched
files, when a function holds more `D_`/`unk_` tokens (`names`), or when a named body is now
`func_<ADDR>` (`addr`); a new `MATCH` body is exempt. `--gate` picks other metrics. A commit message
line `Quality-Allowed: <path> <metric>` accepts one rise in one file. Old debt in an untouched file
never fails. `report` stores the totals under `quality` in `report.json`.

## Pre-push

`pre_push.sh [BASE_REF]` (Meson target `pre-push`) runs the checks in `tools/gate.txt`, one line each,
and keeps the logs in `build/pre-push/`. CI runs it too. Commit first: the checks compare commits, so
a tree with uncommitted changes fails before any check runs. `BASE_REF` defaults to the newest of
`public/main`, `origin/main` and `main`. This table lists what fails each check.

| Check           | Fails when                                                                              | Needs      |
| --------------- | --------------------------------------------------------------------------------------- | ---------- |
| `check`         | an image differs from its retail SHA-1                                                  | disc       |
| `check-headers` | a public header does not compile alone                                                  | compiler   |
| `objdiff`       | a unit has no compiled object, or the objdiff project cannot be written (about 10 s)  | disc       |
| `check-plain`   | a source does not build as plain C                                                      | compiler   |
| `symbol-rows`   | an image references a readable name that no row of its symbol tables or layout defines, so the link has no address for it | compiler   |
| `check-tree`    | an added line has an asm label on a declaration (`__asm__("sym")` outside `include/match/match.h`), a register pin, decompiler local, stack name, task offset, m2c macro, raw address (a 7- or 8-digit hex literal inside the RAM, scratchpad or hardware ranges), duplicate prototype, wrong header guard or shared body; a prototype differs from its definition without a `sig-kept:` note; a tracked file is game data or over 1 MiB, a relative include or import, a `../` splat row, an old-style (K&R) definition, or an enum member | none |
| `check-asm`     | there are more `INCLUDE_ASM` lines or `extern` lines in `.c` files than at the base ref (`INCLUDE_ASM`: also per image) | none       |
| `check-format`  | C, Python, TOML or Markdown differs from the formatter                                  | none       |
| `shell`         | a script of `tools/` or `bin/` has a syntax error, or a `tools/` script a ShellCheck warning | none |
| `test`          | a tool test fails                                                                       | none       |
| `typeloss`      | a rename, move or retype weakens a type                                                 | none       |
| `markers`       | a definition in `src/` lacks exactly one status marker, a change adds a `NON_MATCHING` draft with no `config/attempts.jsonl` object, or an `attempts.jsonl` row carries other keys or another key order | none |
| `drafts`        | a `.c` file the change touches holds a `NON_MATCHING` draft that does not compile with `-DNON_MATCHING` | compiler   |
| `names`         | a new name carries an 8-digit address, a listed legacy one is gone, an added line (not one the change also removes, as when files fold into one unit) names a parameter `argN`, a changed image keeps an address-named layout row for a named symbol, or a renamed `func_<ADDR>` loses its `/* func_<ADDR> */` comment or its symbol row | none |
| `linkage`       | a function is `static` where a header, another unit or another image's table needs it extern; a header prototype has no body, symbol row or INCLUDE_ASM; a call has no header prototype; two headers differ on a signature; a header holds a non-inline body; a function has a prototype inside a .c, two header prototypes in one unit, no header prototype for a user in another file, an empty-parentheses prototype, or is `static` while another file uses it (a row of `config/linkage-kept.tsv` with a reason excuses one) | none       |
| `c32`           | a source does not compile as plain 32-bit C with the host gcc (a row of `config/c32-kept.tsv` with a reason excuses one; a stale row fails; skipped without a 32-bit gcc) | compiler   |
| `hazards`       | a function returns no value its callers read, is called through a cast to another function type, reads a value no path sets, takes an argument of another pointer or integer type than its prototype, or is called with no prototype (a row of `config/signature-kept.tsv` with a reason excuses one; `pending` rows mark families not processed yet; a stale row fails; skipped without a 32-bit gcc) | compiler   |
| `prototypes`    | a prototype leaves a parameter unnamed, names it other than its definition does, uses a placeholder (`argN`, or `unused` for a parameter the body reads) or is written `f()` (a row of `config/prototypes-kept.tsv` with a reason excuses one; a stale row fails) | none       |
| `portability`   | a platform `#if` (MATCHING, port, compiler, OS), dialect syntax (`__attribute__`, `asm`, `typeof`, a statement expression) or a raw RAM, scratchpad or hardware address outside `mem.h` and `match.h` (a row of `config/portability-kept.tsv` with a reason excuses one; a count that differs fails) | none       |
| `crumbs`        | a named definition lacks the `/* func_ADDR */` or `/* D_ADDR */` comment above it that spells the address of its symbol row, or carries a wrong one (a row of `config/crumbs-kept.tsv` with a reason excuses one; a stale row fails; the list only shrinks) | none       |
| `addrs`         | a symbol address that `config/symbols/<image>.toml` records on `main` is gone                   | none       |
| `kept`          | a named helper, define, global, type, member or function is lost or degraded; a `FAKE_` name may go | none       |
| `matches`       | a function that is `MATCH` C at the base is not at an address of its image, without `Match-Removed:` | none       |
| `quality`       | a touched file gains casts, fake helpers, `func_`/`D_` names or pasted bodies           | none       |
| `order`         | declarations or symbols in a changed file are out of their recorded order               | none       |
| `message-ids`   | `include/menu/message_ids.h` is stale, or a message id has no line in `include/msg/messages.def` | none       |

`check-plain` skips a source whose plain preprocessed text compiled before: the keys are empty files
under `~/.cache/bof3-cc/plain`, shared like the object cache, so a header change recompiles only the
sources that include it. `BOF3_CC_CACHE=0` turns that off, and `HEAVY_JOBS` caps its jobs.
`symbol-rows` compiles the same plain text to assembly and reads the names it references; its cache is
`~/.cache/bof3-cc/rows`.

## Worktrees

`tools/worktree.sh --from <checkout> [--dir <dir>] <branch>` adds a Git worktree under
`.worktrees/<branch>` (or `--dir <dir>`) and links the local inputs, toolchains, `.venv` and
extracted disc from a built checkout, so the new worktree builds without extracting again. Keep
that checkout while the worktree exists.

## Build plumbing

Meson, setup and the pre-push checks call every other script in `tools/`; a contributor runs none of them. The compiler wrapper `cc.py` keeps its object cache in `~/.cache/bof3-cc` (`--prune`, `--stats`). `bin/internal/` holds `find-tool` and the binutils wrappers the build uses. `maspsx_patch.sh` is a transitional stub that applies nothing (the fix is in the pinned maspsx); remove it after 12-14.

## Layout

One flat file per task: `tools/<name>.py`, in snake case, with verbs as sub-commands. Shared logic
lives in the `tools/bof3/` package, and the tests are in `tools/tests/`. The package is pure and typed:
it raises `bof3.errors.Bof3Error` and never prints, exits or starts a process. The only code that
reads files, runs Git or `match.sh`, or exits is `tools/bof3/adapters/` and each tool's `main`,
which parses its arguments, calls the package, prints and returns the exit code. A command with no
arguments that every contributor runs is also a Meson run target.
