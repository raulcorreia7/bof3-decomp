# Portability seams

Game source reads like 1997 C: no conditional compilation, no platform or compiler knowledge. Every difference between the
1997 compiler on a PS1 and a modern compiler on any host lives in two headers. Each macro there has a matching form
(token-identical to the plain code, so bytes cannot move) and a portable form a port defines before the include.

| Seam     | Header                  | Vocabulary                                                                                                                                                                                                                                     |
| -------- | ----------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Memory   | `include/psx/mem.h`     | hook `PSX_ADDR(a)` (default `a`); `MEM`, `MEM_PTR`, `KERNEL_RAM`, `SP`, `SP_PTR`, `SP_REF`, `HW_REF` take a PS1 absolute address through it; `FIELD`, `FIELD_PTR` are plain pointer arithmetic on a pointer the program holds and never use it |
| Compiler | `include/match/match.h` | `FAKE_*` helpers, `FAKE_NO_PROTO`, `PACKED`, `INCLUDE_ASM`, `HAND_ASM_MODEL`                                                                                                                                                                   |

A port that maps PS1 memory elsewhere defines `PSX_ADDR` (for example `#define PSX_ADDR(a) ((void*)port_map(a))`) and
never edits a game file. The decomp holds no port hooks: `PORT_EMI_ARCHIVE_LOADED()` in `match.h` is the one left, listed as to be removed.

## Rules

`tools/check_portability.py` (the `portability` push check) enforces them:

1. No `#if`, `#ifdef` or `#ifndef` on `MATCHING`, a port symbol, a compiler or an OS outside the two headers.
   `#if HAND_ASM_MODEL` around the C model of a hand-written assembly routine is the exception.
2. No integer-literal-to-pointer cast and no raw RAM, scratchpad or hardware address literal outside the memory macros.
   A `#define` that names an address is the one other place.
3. No `__attribute__`, `asm`, `typeof` or statement expression outside `match.h`.
4. A new seam macro needs a line naming the compiler or platform cause, a site that needs it, and both definitions.
   Prefer standard C at the site when the bytes hold.

`config/portability-kept.tsv` lists each remaining violation as `rule<TAB>file<TAB>count<TAB>reason`. A count that differs
from the file's real count fails, so the list only shrinks. `tools/tests/test_mem_seam.py` compiles with a translating
`PSX_ADDR` and checks that no literal-to-pointer cast is left outside the hook.
