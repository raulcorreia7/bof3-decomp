# Portability seams

Game source reads like 1997 C: no conditional compilation, no platform or compiler knowledge. Every difference between the
1997 compiler on a PS1 and a modern compiler on any host lives in three headers. Each macro there has a matching form
(token-identical to the plain code, so bytes cannot move) and a portable form a port defines before the include.

| Seam     | Header                  | Vocabulary                                                                                                                                                                                                                                     |
| -------- | ----------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Memory   | `include/psx/mem.h`     | hook `PSX_ADDR(a)` (default `a`); `MEM`, `MEM_PTR`, `KERNEL_RAM`, `SP`, `SP_PTR`, `SP_REF`, `HW_REF` take a PS1 absolute address through it; `FIELD`, `FIELD_PTR` are plain pointer arithmetic on a pointer the program holds and never use it |
| Types    | `include/types.h`       | `s8`..`u64`, `f32`, `f64`, `bool`, `DECOMP_STATIC_ASSERT`; `s32` and `u32` are `long` where `long` is 32 bits (PS1, i686) and `int` elsewhere                                                                                                  |
| Compiler | `include/match/match.h` | `TARGET_PSX`, `USE_ASM`, `FAKE_*` helpers, `FAKE_NO_PROTO`, `PACKED`, `INCLUDE_ASM`                                                                                                                                                            |

`s32` and `u32` follow the SDK, which declares its 32-bit values as `long`, so `long*` and `s32*` are one type on the PS1 and on a 32-bit host.
They are per architecture so a 64-bit build still gets a 32-bit `s32` (as `int`); GCC 2.7.2 emits identical code for `int` and `long`.

A single mode switch controls the build:

- `-DTARGET_PSX=1` (the Meson matching build): retail PS1 MIPS GCC 2.7.2 matching mode (`USE_ASM=1`, matching `FAKE_*` helpers active, `AVOID_UB` unset). Legacy `-DMATCHING` / `-DMATCHING=1` maps to `TARGET_PSX=1`.
- `-DTARGET_PSX=0` (or omitting the flag, as in native/host builds): portable C mode (`USE_ASM=0`, `AVOID_UB=1` derived automatically, matching `FAKE_*` helpers inert).

A port that maps PS1 memory elsewhere defines `PSX_ADDR` (for example `#define PSX_ADDR(a) ((void*)port_map(a))`) and
never edits a game file. The decomp holds no port hooks.

## Rules

`tools/check_portability.py` (the `portability` push check) enforces them:

1. No `#if`, `#ifdef` or `#ifndef` on `TARGET_PSX`, `MATCHING`, a port symbol, a compiler or an OS outside the three headers.
   `#if USE_ASM` around a hand-written assembly routine and its C model is the exception.
2. No integer-literal-to-pointer cast and no raw RAM, scratchpad or hardware address literal outside the memory macros.
   A `#define` that names an address is the one other place.
3. No `__attribute__`, `asm`, `typeof` or statement expression outside `match.h`.
4. A new seam macro needs a line naming the compiler or platform cause, a site that needs it, and both definitions.
   Prefer standard C at the site when the bytes hold.

## AVOID_UB

The one conditional game code may hold: `#ifdef AVOID_UB` at the site of a retail defect that has no byte-keeping fix, with the
original lines as the `#else` branch and one comment line stating the defect. The matching build (`-DTARGET_PSX=1`) never defines it;
a native build (`-DTARGET_PSX=0`) derives `AVOID_UB=1` automatically in `include/match/match.h`. It is named after the defect, never after a port. Each site is an entry (`kind = "avoid-ub"`, `file`, `count`, `reason` naming the defect) in
`config/kept/portability.toml`, so the class cannot grow without a recorded defect. Every unit also compiles as plain C with `-DTARGET_PSX=0`.

`config/kept/portability.toml` lists each remaining violation as an entry with `kind` (the rule), `file`, `count` and `reason`. A count that differs
from the file's real count fails, so the list only shrinks. `tools/tests/test_mem_seam.py` compiles with a translating
`PSX_ADDR` and checks that no literal-to-pointer cast is left outside the hook.
