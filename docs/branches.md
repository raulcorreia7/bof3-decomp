# Branch model (`main` and `enhanced`)

`bof3-decomp` maintains two long-lived branches. Both compile all 428 PS1 code images to exact retail
bytes (`TARGET_PSX=1`, `make check`) and build cleanly as portable 64-bit C (`TARGET_PSX=0`,
`native-smoke`).

| Branch     | Role                                                                   | Downstream consumers             |
| ---------- | ---------------------------------------------------------------------- | -------------------------------- |
| `main`     | 1:1 matching PS1 C, naming, types, UB/portability fixes, shared docs   | `bof3-classic`, release matching |
| `enhanced` | `main` + minimal hook, widescreen, and QoL seams (`config/hooks.toml`) | `bof3-enhanced`                  |

## Responsibilities

### `main`

`main` is the canonical, minimal, retail-faithful baseline. Land all general work here first:

- **Decompilation and readability:** naming `func_80*` functions, `D_80*` globals, and `unk_*`
  struct fields; removing `FAKE_*` workarounds and raw width casts while preserving 100% SHA-1
  byte match.
- **Types and headers:** struct layouts, `ASSERT_SIZE`/`ASSERT_OFFSET` checks, `include/` cleanup,
  and regenerated `exports/port_manifest.json`.
- **Portability and UB:** cross-OS CMake/header fixes (Linux, macOS, Windows MSVC/MinGW/Clang),
  64-bit pointer-width safety, strict-aliasing fixes, and guarded retail defects (`AVOID_UB` +
  `config/kept/portability.toml`).
- **Build, tooling, and shared docs:** `Makefile`, `CMakeLists.txt`, `cmake/`, `tools/`, and
  shared documentation under `docs/`.

Do not land `bof3-enhanced`-only gameplay hooks, widescreen extensions, or QoL seams directly on
`main`.

### `enhanced`

`enhanced` tracks `main` and carries only the minimal opt-in compile-time seams needed by
`bof3-enhanced` (mod hooks in `include/hooks/mods.h`, `include/hooks/text.h` and `config/hooks.toml`,
widescreen culling/layout seams, and QoL hooks). Every seam on `enhanced` must remain inert when
`TARGET_PSX=1` (`MATCHING=1`) so `enhanced` stays 100% byte-matching with retail.

## Merge `main` into `enhanced`

Keep both parents of each forward merge so the next integration starts at the last shared commit.
Create a topic worktree from the current `enhanced` tip.

```sh
git fetch origin
git worktree add -b merge/main-into-enhanced ../bof3-decomp-forward origin/enhanced
cd ../bof3-decomp-forward
git merge --no-ff origin/main
```

1. Resolve any conflicts in favor of keeping `main`'s cleanups/renames while preserving
   `enhanced`'s hook/widescreen seams (update seam call sites to use the new symbol names).
2. Regenerate derived manifests if symbol names or hooks changed.
   - `.venv/bin/python tools/build/port_manifest.py`
3. Check the committed merge against the correct base.
   - `make format CHECK=1`
   - `make check-fast`
   - `tools/pre_push.sh origin/enhanced` (428 PS1 hashes, native smoke, portability and tool tests)
4. Open a PR targeting `enhanced` with the `ci` label. Wait for the checks on the final revision,
   then select **Create a merge commit**. Squashing or rebasing drops the second parent.
5. After fetching, run `git merge-base --is-ancestor <merged-main-sha> origin/enhanced` before
   updating downstream pins. A successful check confirms that the source commit is reachable.
