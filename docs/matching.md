# Matching

Match, diagnose and polish one function (`TARGET@0xADDRESS`). The retail bytes are the verdict; a
score, a marker or a disassembler opinion is a lead. The steps are in
[match](../.agents/skills/decomp/references/match.md); this page holds the facts and tactics they
point to.

## Route

`tools/worklist.py --order strategy --image <glob>` lists a lane's open functions by payoff:
promote, twins, near misses, medium shapes, undrafted, hard. Every open function has a draft: start
from it with `tools/seed.py`, `tools/match.sh`, [diagnose](#diagnose) and [permuter](#permuter).
After three structurally different tries (another instruction count, call sequence or branch
sequence) keep the closest draft under `NON_MATCHING` and record the attempt.

An `EXACT` draft still needs `check-<image>`, a name from evidence and the
[shared-body](conventions.md#shared-bodies) treatment.

Fix causes before functions:

- Group the open functions by cause (their `INCLUDE_ASM` rows). A shared fix that unblocks a
  group (header type, struct layout, prototype, data declaration, compiler flag) comes before
  per-function tries.
- Reuse matched twins and idioms ([coddog](toolchain.md#coddog)); a matched twin is shared, not
  lifted again. A cluster is worth a look only while one member is still `INCLUDE_ASM`:
  `bin/coddog cluster <target>` names the lead, `bin/coddog match <target> <lead> -t 0.99` lists
  the members. Every cluster in the 64 area images is fully matched, so the twin route is spent
  there.
- Take functions whose callees are exact first, then the smallest, then the highest scores. Run the
  permuter on near matches while working others. Park a stuck function with its cause
  ([residuals](#residuals)).
- A reviewed span that is the head of a longer function is fixed by a `splat.yaml` merge.
- An SDK, BIOS or hardware unit is classified (`sdk`, `hand-asm` in `tools/objdiff_config.py`) and
  counted, never recovered as game source.

Only the image link proves bytes. A new header, `hand/` file or `NON_MATCHING` marker changes the
build graph ([reconfigure](toolchain.md#reconfigure)).

## Gates

`check-<image>` proves one image (`sha1sum -c` accepts the linked payload), `check` every image.
Hygiene gates (`format-check`, `check-asm`, `markers`, `addrs`, `kept`) are listed in
[tools: pre-push](../tools/README.md#pre-push). A failed build or an unsupported flag is a failure,
never a match; a percentage only ranks work.

## Markers and unmatched bodies

Every function links from its `.c`. A function without C is one `INCLUDE_ASM(<row>);` line (splat's
`create_c_files` writes it). Every lifted function carries one status marker at the start of its
definition line, so `git grep -c '^MATCH '` counts the matched functions. The markers expand to
nothing and take no `FAKE:` note.

- `MATCH`: this C is the original and compiles to the retail bytes; a plain definition; a C match.
- `NON_MATCHING`: a C draft; the split assembly builds until it matches; debt.
- `HAND_ASM`: the original was hand-written assembly and this C is equivalent; same shape as a
  draft, the `INCLUDE_ASM` is the original; done, counted apart. `check_markers.py` requires it on
  every function in `asm/<target>/hand/` and nowhere else. The model sits under
  `#if HAND_ASM_MODEL` (true under `NON_MATCHING` or `BOF3_PORT`), has the assembly's inputs,
  outputs and effects, and keeps a note on why C89 cannot express it.

A draft builds only with `-DNON_MATCHING`; the matching build links the split assembly:

```c
#ifdef NON_MATCHING
NON_MATCHING void func_<ADDR>(void) {
    <body>
}
#else
INCLUDE_ASM(func_<ADDR>);
#endif
```

Every unmatched function keeps its closest draft; a later pass replaces it only with a closer one.
Attempts go to `tools/attempts.py add --function <target>@0x<ADDR> --tried ... --first-diff ...
--score ...` (append-only `config/attempts.jsonl` and `config/attempts/`), never into source; the
row states the form reached and the first differing instruction, and `check-markers` refuses a new
draft without one.

The build passes the image's asm folder as `-DASM_DIR="build/asm/<target>"` (`asm/<target>/hand`
for authored assembly), so `INCLUDE_ASM` takes only the unit name. A match removes one
`INCLUDE_ASM` line; `check-asm` fails when the tree has more than the merge base with
`origin/main`.

## Jump tables

A dense `switch` compiles to a jump table in the unit's `.rodata`. Most overlays keep it in the
leading data run, before any code, so a lift matches only when the image layout puts the C table
there:

1. The assembly names the table `jtbl_<ADDR>`. Each entry is a word that points into the function;
   the table ends at the first word that does not (two tables can share one data unit).
2. In `config/<image>/splat.yaml`, order `.rodata` where retail has the table (usually
   `section_order: [.data, .rodata, .text, .bss]`) and place the table as its own subsegment at its
   file offset: `- [0xOFFSET, .rodata, <function>]`.
3. Delete those bytes from the data unit that held them.
4. Write the `switch`. splat emits the table into the function's own asm file; the compiler's table
   replaces both once the function is `MATCH`.

`tools/match.sh` measures such a function once its `.rodata` row exists but does not compare the
table's contents; `check-<image>` is the proof. Examples: `world04/area168/13@0x801F4A0C`,
`world02/area079/13@0x801F2D20`, `world03/area141/13@0x801F2F14`. An image whose `target.toml` has
a `[[matching.section_placements]]` row repeats the address there (`emi/battle/battle/03`).

### A function in a file with other functions

The row pairs the table with the function's own C file: the linker selects `<function>.c.o(.rodata)`.
A function inside a multi-function unit needs its own file first. Units are contiguous and define
no statics or data, so split the unit at the table functions:

1. One `.c` file and one `c` row per block that defines a table function; adjacent blocks without a
   table stay together in a run named after its first function. Copy the unit's preamble into
   every file and keep each block's comments.
2. Replace the unit's row with one `c` row per piece at the piece's first function address.
3. Place each table as above.

Examples: `scenario/scena06/00` unit `6A0`, `bmagic/magic060/00` unit `BMagic_Effect`. A table in a
different segment from its function does not pair (`etc/start/08`): it needs the table bytes in the
function's own C file until the switch is written.

## Helpers

Shared helpers, inline functions and macro forms: [helpers](conventions.md#helpers).

### Address seams

The only spellings that carry a literal address or offset; each is a seam to replace with a symbol
or member once the evidence exists.

- `MEM(type, addr)`, `MEM_PTR`: a fixed RAM address with no symbol yet.
- `FIELD(type, base, off)`: one access at an offset of a base whose type is not proven.
- `HW_REF(type, addr)`: a hardware register (`include/psx/hw.h` names them).
- `SP*`: the scratchpad (`include/sys/scratchpad.h`).
- `FAKE_VOLATILE(type, x)`: a volatile access the hardware or a shared buffer needs; not a fake helper.

### Fake-match helpers

Idiomatic C that matches comes first. A fake-match helper is a measured constraint for compiler
behaviour C cannot express; `include/match/match.h` defines them and they are inert outside the
matching build (`check-plain` proves the sources build that way). Try in order: correct types and
signedness, the original control flow, temporary lifetimes and declaration order, casts and
grouping, the unit's compiler profile, then a helper. Prefer benign over harmful: a pointer local,
a recomputed address or a statement reorder usually moves the allocator before a pin does.

- Benign: `FAKE_VOLATILE_PTR`, `FAKE_BARRIER`, `FAKE_ORDER_FENCE` (the empty boundary), a bare
  `do { ... } while (0)` block, `FAKE_STACK_PADS` (retail frame bytes nothing explains).
- Harmful: `FAKE_REG` (register pin), `FAKE_CLOBBER_*`, `FAKE_OPAQUE`/`FAKE_USE`.

Each use carries an adjacent `/* FAKE: <reason>. */`; a dummy local counts as one, and its note
carries the best pure-C score. A statement run the scheduler must hold in place is a plain
`do { ... } while (0)` block; one that stands in three or more functions becomes a named statement
macro (`SYS_DISPATCH_INDEX`, `COPY_TAIL_WORD`). Each block level adds to the loop weight of the
values inside and can change register allocation; `quality.py` reports bare blocks by nest depth.
A raw `__asm__`, a bare `register ... asm("reg")` or a `.word` is not source.

## Diagnose

`objdiff-cli diff` reports the first hunk; label it. Common causes outside the labels: types and
ABI (widths, signedness, pointer vs array, prototype, argument count, return type), expression
lifetime (hoist, survivor copy, cache vs reread, direct call arguments), storage (`const`,
`volatile`, local vs file-local symbol, declaration order) and the compiler profile (the `cc`
wrapper).

### `branch`

Polarity, if/else order, loop form and the delay slot, which executes before the transfer. If
retail shares a tail that ours cross-jumps, reorder the arms so only the shared instruction merges.
A volatile narrow global read through its non-volatile view (`LOHU`/`LOBU`) can restore a missing
mask.

### `imm`

Shape and registers match, an immediate differs. Try the address spelling first (symbol, pointer
local, `FAKE_VOLATILE`, `MEM`), then access width and signedness, then whether the value is a
position, address, mask, count or index and which symbol owns the base register.

### `insert`

Extra instructions in the candidate. Check access width and symbol spelling before control flow;
compare code size, stack frame and saved registers; separate a slot-count change from register
pressure. If retail loads before the prologue, try if/else of two calls before a ternary. Confirm
the reviewed range and boundary.

### `delete`

Instructions missing from the candidate. Keep the store order of a slot write; otherwise as `insert`.

### `opcode`

Instruction shape differs. Read load width and signedness off the retail bytes; check the declared
global width; keep retail's left-to-right grouping. `lwl/lwr` and `swl/swr` are one aggregate
access, not a byte loop; when retail keeps the source and destination of such a copy in two
registers, write one struct assignment (`chr.base = chr.stats`), not `Cpy16u` halves on one base.
A constant table pointer that retail loads in the loop preheader with the offset left in the
displacement is a pointer local assigned inside the loop body. Check constant division/modulo and
multiply-high operand order. COP2 uses the PsyQ `gte_*` macros, never scalar code. A plausible
instruction can be data: confirm the range is code.

### `regalloc`

Shape matches, registers differ. Try a pointer local or an address recomputed from the index, keep
retail's home order for more than four arguments, and write an index initialised once and stepped
in the back-edge delay slot as a `for` counter. Compare frame size and saved-register set. Use the
permuter late; pin a register only with a FAKE note and byte proof.

#### Replacing a pin or other matching aid

1. Compare candidate and retail before changing code. A frame or opcode mismatch comes before
   register work. A discrepancy that appears only in cc1's `.s` is the assembler's.
2. Read `.lreg` and `.greg` with `rtl_dump.sh`. For a saved-register swap, find both pseudos,
   their first definitions, uses across calls and conflicts. Change a real source lifetime: split
   a temporary by branch, narrow only at its use, or move an invariant's definition to where it is
   needed. A `register` declaration is a probe, not proof.
3. A branch that jumps to the wrong shared tail: read the jump dump (`-dj`), give genuinely shared
   stores or rejection paths one source block, then try retail's block order. A memory scheduling
   mismatch: test typed member access and the real load/store dependency before a barrier; `-dS`
   shows what the scheduler saw.
4. Run the alternatives through `try_variants.py -j N --output PATH`, shortest clean form first. If
   a candidate matches with aids, remove one aid at a time and compile again, recording the first
   instruction that changes. Land the smallest exact form and run `check-<image>`.

The [GCC 2.7.2 sources](https://ftp.gnu.org/old-gnu/gcc/gcc-2.7.2.tar.gz) explain why this works:
`global.c:allocno_compare` ranks by weighted references, live length and allocation size, with an
allocation-number tie-break; `local-alloc.c:combine_regs` coalesces compatible quantities; `jump.c`
looks for identical tails; `sched.c` builds instruction and memory dependencies. The
[PSX build recipe](https://raw.githubusercontent.com/decompals/old-gcc/0.13/gcc-2.7.2-psx.Dockerfile)
starts from that tarball. None of this promises a register: the pinned compiler and the image check
decide. The current GNU manual limits local hard-register variables to extended asm operands; it is
not the contract of the historical compiler.

### `scheduling`

Same instruction multiset, different order; this label wins over the others. Write commutative
operands in retail load order, move a counter decrement into its branch, keep retail's
load-then-store order of adjacent globals. For one unfilled delay-slot nop, one sinking store or one
merged reread, try `FAKE_BARRIER()` before more reorders. Several no-effect reorders mean a
priority tie.

### `compiler`

Source model, size, control flow and accesses are right; scheduling, allocation or profile remains.
Test one supported profile at a time against the same source ([compiler
chain](toolchain.md#compiler-chain)). Never rewrite C to fake an assembler expansion.

## Tactics for GCC 2.7.2

Asm shows, then what to write. The compiler rules behind these, ordered by pass, are in
[match](../.agents/skills/decomp/references/match.md#compiler-rules-by-pass).

- the scratchpad pointer loaded once, then reused after a call → assign the pointer to a local after the call, then use the local
- `andi a0, 0xff` on an argument → parameter `s32`, cast at the use: `(u8)dir`
- saved registers off by one value in a function whose repeated block is a `do { ... } while (0)` macro: the values used in the block outrank a pointer used everywhere → write the macro body as a plain `{ ... }` block: GCC 2.7 counts `do while (0)` as a loop, so each reference inside it weighs more (Battle_RunEnemyEvents)
- a fixed-address base (`g_ScratchPadVectors`) loses its saved register to a loop counter or offset: the base is set once to a symbol, so the allocator doubles its live length → spell the base as a pointer local set before the loop and take the call's other corner arguments from it (`RotTransPers4(v, &v[1], &v[2], &v[3], ...)`): the extra references lift it over 32 uses, a step in the log2 weight (area105 func_801F2D9C)
- `negu` + `andi 0x7` of a byte flag reads the raw register where retail negates the zero-extended copy that a call argument or a compare beside it uses → write the colour as `flag ? 7 : 0`, not `-flag & 7`: the conditional negates the extended copy as retail does (start/08 func_801EAA14, battle/15 func_800B2C90)
- a `u8` stack argument whose first word use after a call zero-extends it (`andi t,t,0xff`), and the value takes a saved register above a parameter's → assign the argument to an `s32` local before the first call (`flag = second;`): the load becomes the one zero-extending `lbu` into the word value, the `andi` disappears and the value ranks as a word
- a prologue that stores `a0`/`a1` into its own frame and reads them back with `lhu`/`lw`, or copies them to saved registers in another order, while every caller passes a full word → the narrow ANSI prototype, `f(s16 x, u8 n)`, in the header too, when every caller keeps its bytes: the call site narrows as well (`andi` for `u8`/`u16`, `sll`/`sra` for `s16`); a caller sum that folds (`(t + 128) << 4`) is written `(t + 128) * 16` (area048 Area_ShowPartyMessage1); else wide parameters with `s16 x = raw_x;` locals first
- two loop counters cleared in the other order before a counting loop (`move a1,zero; move a0,zero` against retail's `a0` first) → both in the `for` header in retail's order: `for (i = 0, count = 0; i < n; i++)`; a `count = 0;` statement before the loop clears `count` first (area030 `func_801DCFD0`)
- a saved register (`s7`) holds a value set before a loop that a spilled local copies at the loop entry and again mid-body, with the copy read back where the draft reads the register (`sw s7,56(sp); lw t0,56(sp)`) → two locals: the register value is its own local set before the loop (`span = timer * 2`), the spilled one copies it (`join = span`) before the loop and where retail stores the copy; each vector's members stored x, y, z (magic167 `0x801EFC44`)
- a loop over records at a fixed slot offset from a pointer the function already holds (`addiu a3,s0,-252` before the loop, `addu v1,stride,a3` inside), where the draft folds the offset into each pass (`addiu v1,v1,-252; addu v1,s0,v1`) → set the shifted base in the `for` header and use its members by index, no element pointer: `for (i = 0, cards = closed - 7; i < 6; i++) if (cards[i].active ...) cards[i].state = 1;`; a constant written first in an index sum (`FIRST - 1 + row * 2 + col`) keeps its fold (start/08 `Menu_UpdateFormation`)
- a loop with no entry test, its back edge in the delay slot → `i = 0; do { ...; i++; } while (i < N);`
- a load, an add, a store, then a test of the old value → `val = *p; *p = val + 1; if (val < N)`
- one `lui` base for a read-modify-write → `p = &GLOBAL; *p += k;`
- two `jal`s with the same arguments → write the call twice, no cached local
- N words copied from rodata to the stack, then `jalr` → `Callback h[N]; __builtin_memcpy(h, TABLE, sizeof(h)); SYS_DISPATCH_BYTE(h, mode);`
- a store, then a reload of the member for the test → `g_Self->m = f(); if (g_Self->m != 0xFF)`
- the argument setup disagrees with the prototype → cast the callee at the call with a `FAKE:` note; the shared prototype stays
- the callee masks (`andi`) or extends an argument that its callers pass whole; the retail unit had no prototype → declare `T name();` with the callee's return type; the unit that defines the function keeps the true prototype, and an image whose callers narrow differently keeps its own with a `sig-kept:` note
- a frame 8 bytes per read larger than retail, one symbol-plus-index table read twice → cast the index of the second read, `D_TABLE[(s16)(g_Self->unk_06 * 3)]` (`rtl_dump.sh l` shows a pseudo that "dies in 0 places")
- a compare tree of `beq`, `slti`, `beq` whose arms jump to one shared store → `switch` with the cases in descending order, so the last arm falls into the shared store
- a `switch` tree tested `==1`, `<2`, `!=0` → `case 0:`, `case 1:`, then `case 2: default:` last
- a `switch` tree whose last test (`bne v1,<n>,default`) falls straight into one case body, with the other cases after it → write that case first: GCC lays the case bodies out in source order after the tree
- `andi 0xff` then `negu` on a byte member stored back to the byte → `u32 m = (u8)member; member = -m;`
- a `beq` chain on a state byte → `switch` with dense small cases
- an `andi` mask after a counter update → the local is `u8` (likewise `u16` or `s16` for their shifts); plain `char` is unsigned (`-funsigned-char`)
- a decrement, a store, then a test of the new value → decrement inside the test: `if (--x == 0)`
- a register differs through a whole basic block, nothing else does → delete the pin: plain declarator, another width, the computation inline
- a `FAKE_BARRIER` between two statements → delete it and compare; keep it only when a store or reload order changes
- a sum shifted into the same destination (`addu s0,sX,sY; sll s0,s0,N`) where the draft shifts a temp → two statements, `x = a + b; x <<= N;`: the one value written twice keeps its own register
- a masked sum added into the register of its last operand (`addu v1,v1,v0`) where retail adds into the first (`addu v0,v0,a0`), before a `<< 8` → write the shift as a multiply, `(x & 0xF) * 256`: the sum then keeps the register of its first operand (magic041 `func_801EF670`)
- `bgez` and a `negu` on one value → `abs(v)` or `ABS(v)` from `<abs.h>`; retail never calls libc `abs`, so the pair is the inline form and either spelling gives it; it also leaves a leaf an empty 8-byte frame
- `bgez` and a `negu` after one computation of a difference → `abs(a - b)`: `ABS` would recompute the difference on the negative path
- `bgez` and a `negu` that writes the destination variable → the hand-written `if (v < 0) v = -v;`; `ABS(v)` gives a different register
- `slt` with `beqz` and a `move` → `MAX(a, b)` or `MIN(a, b)`; the compare-and-assign `if` gives the same bytes
- two `GetGraphType()` calls (or a call and a discarded second call), then a page constant for type 1/2 and one for the others (`0x125`/`0x55`, `0xA5`/`0x35`, `0x225`/`0x95`, `0x2D`/`0x1D`, `0x8F`/`0x2F`) → the SDK macro: decode the pair with the two formulas to `tp, abr, x, y`: `0x125`/`0x55` is `getTPage(0, 2, 320, 256)`, `0xA5`/`0x35` is `getTPage(0, 1, 320, 256)`, `0x225`/`0x95` is `getTPage(1, 0, 320, 256)`; one value on both sides still decodes (`0xF` is `getTPage(0, 0, 960, 0)`); a mode built from variables or a retail-held `one` stays open-coded
- parameters copied to saved registers in another order in the prologue, every other instruction equal (retail `move s2,a3`, `move s3,a0`, `move s4,a1`, then `move s1,a2` for the clut; the draft copies the clut first) → the SDK macro for the clut field, `getClut(clut * 16, 494)`, not its open form `(clut & 0x3F) | 0x7B80`: the value is the same, but only the macro gives retail's copy order, and no width of the parameters does (scena17 func_801F90BC)
- stores to `x0,y0,x1,y1,...`, `r0,g0,b0` or `u0,v0,...` of one primitive in field order → `setXY0/2/3/4`, `setRGB0..3`, `setUV0/3/4`; a quad from one corner and a size is `setXYWH`/`setUVWH`; a run in another order is written by hand; `b0` first: `p->r0 = p->g0 = p->b0 = v`
- constant offsets added to the corners of one primitive in an interleaved order (`x0`, `x1`, `y0`, `x2`, `y1`, ...), where the draft writes the adds in that order → write the adds in field order (`x0`, `y0`, `x1`, `y1`, ...): sched interleaves the loads and stores itself and comes out in retail's order; the emitted order written as source is moved the other way (shisu/00 func_801D2308: 18 rows in the emitted order)
- three stores `vx,vy,vz` to one `SVECTOR`/`VECTOR` from values → `setVector(&v, x, y, z)`; a copy from another vector, or a run ending in a literal `0`, often needs the plain assignments
- a fixed address `g_Battle+0xDE` that sits among other stores → the struct member (`g_Battle.unk_DE`); GCC orders a member access against other stores as retail does, a raw global it does not
- `bne` with a constant in a register for two calls that differ in one argument → `if (x) f(1, 2); else f(0, 2);`; a bool argument `f(x == 4, 2)` gives `xori` or `sltiu`
- a store in a branch delay slot → write the store before the test
- a read-modify-write that reuses the base in one place and reloads it in another → `w = g_Self; w->mode++;`, then a direct global store
- the second of two stores written first → `a = b = v;` stores `b` first
- one base register for two stores is the address of the one stored second (`sb v0,36(s6)`, `sb v0,0(s6)`) → `a = b = v;`: expand takes `a`'s address first, so `a` is the base and `b` is stored first
- a branch layout `if`/`else if` does not give, on a 0/1 state byte → `switch` on the byte
- a second base pointer kept at slot+2 → put the access through that member last in the source; GCC takes the last-accessed member as the base
- a flag held in a callee-saved register across early calls → set the flag before the first call
- a frame size no local explains, and the callee takes a buffer → `u8 scratch[N]` passed to the callee; use `FAKE_STACK_PADS` only when no callee takes one
- `ptr++` and `i++` in one order, stack slots, or register order that differs from the source → `for (...; ptr++, i++)` fixes the increment order; local declaration order sets the slot order; inline temporaries instead of named locals change the register order
- `a0` and `v1` alternating between values → separate small locals, one per value
- a function with a matched neighbour or twin in the same file → copy the neighbour's body and diff call by call; the swapped constants and callees are the difference
- a twin's body that walks two records with one `u8*` local, where typed `Character*` locals move the loop counter to another saved register → keep the twin's single byte pointer for both records and change only the copy sizes; the shared pseudo sets the allocation order (Battle_ApplyEquipment)
- two branches that set different constants, then one shared store → each branch jumps to a block that assigns one local; a shared block stores it
- two loop values derived from `i` held in swapped saved registers (the `(s16)` x in `s1`, the index in `s2`) → assign both inside the `if`, the index first: `j = i + 1; x = (s16)(0x30 + i * 0x20);`; GCC sets them up in reverse statement order
- a parameter in a higher saved register than the ones stored first, with both a raw and a masked use → store the short-lived values first (`setXY0` before `setWH`): a saved register goes by uses over live length, and the scheduler moves the stores back
- `andi` on the raw argument beside an `andi 0xFF` copy of it → an `s32` parameter with a `u8` local for the masked uses; take the low bits from the parameter
- the scratchpad pointer reloaded after a loop that hoisted it → write the loop as `for`: its entry test makes the code after the loop a join, so the load is not reused
- a flag in a saved register whose clear sits above earlier calls, and `li v0,1` loaded beside it for a compare → a `u8` flag set to 1 before the call in the loop: a value live across a call may move above other calls, and a `u8` 1 is not reused for an `int` compare
- a load-delay `nop` the scheduler could fill, with later loads kept behind a global store → read the member through `LOW()`: a scalar load cannot move above the store, a struct member load can
- a read of `g_AreaScrollTargetX`/`Y` moved above a store through a task pointer, or a `FAKE_VOLATILE`/`FAKE_BARRIER`/`LOW()` that keeps it behind → read and write `g_AreaScrollTargetCoordX.fixed`/`Y`: a union member read stays behind a pointer store, a plain `s32` read moves ahead; it does not replace a re-read right after its own store (volatile)
- a global read again for a call's arguments after a test that loaded it (`lw a0,X`, `lw a1,Y` before the `jal`), where the draft passes the registers of the test, or loads the pair in the other order → read one use through the global's `Coord` alias (`g_AreaScrollTargetCoordX.fixed`) and the next through the plain scalar (`g_AreaScrollTargetX`): two symbols at one address are not one value to cse, so the second read stays (Script_OpsRunStage; scena17 func_801F8B10, X before Y)
- an address built once with `lui`/`ori` and reused through a register, or two addresses related as "register minus N" → `lui`/`ori` is a literal address (`SP_REF`, `MEM`): GCC keeps it in a register; `lui`/`addiu` is a symbol. One address derived from another by a constant means both are offsets of one symbol; independent `lui`/`addiu` pairs are separate symbols
- every register shifted across a long function whose draft reuses `v` or `tmp` for unrelated values → one local per value; a reused scratch variable lives across the function and takes a register the short values should have
- `col*4 + base`, then `row*112` added → index the real 2-D array, `&g_AreaCells[row][col]`, not `base + (col + row * 28) * 4`
- a callee that reads no argument while its prototype has one → check every caller; if none passes it, the parameter is not there (`void`) and the callers stop loading `a0`
- a multiply result that takes `a1` or `a2` while `v1` is free → products go to the global allocator after the block-local values, and the highest-ranked one is parked in LO and moved last; read the order in the `.greg` dump ("regs to allocate") before changing forms
- table bytes loaded one by one between the stores that use them, where the draft loads them all first → the table is `const`: a read of unchanging memory may move above any store. Read it through a plain view, `((u8*)g_Table)[i]`
- two stores of one value, the later field first (`sb v0,28(s0)` then `sb v0,12(s0)`) → a chained assignment, `p->u0 = p->u2 = v;`: the right-hand store comes first
- packet fields at their own offsets from the walking pointer, where the draft bases them on a shifted pointer (`sb v0,-17(s0)`) → derive the pointer from the loop counter each turn, `p = &prim[j];`, not `p++`: the loop pass then walks the pointer itself
- a small constant loaded inside a loop (`li v0,128`) that the draft keeps in a saved register → hold it in a local that the loop also assigns other values (`value = table[i]; ...; value = 128;`): a value set more than once is not moved out
- a constant added to its own term first (`addiu v0,v0,72`, then `addu`), where the draft adds it to the other term → cast the first sum to the type of the store: `(s8)(row * 12 + 72) + (height - offset)`. The cast leaves no instruction in a byte store, and GCC no longer regroups the constant
- one address built once (`lui`/`addiu`) and read at `0(reg)` several times, while the fields 4 to 16 bytes above it load direct → the fields belong to one block that starts at the lower symbol: read them through it (`BLOCK->window.text.x`). Offset 0 of a symbol shares an address register inside a block; other offsets load direct
- a parameter masked after a call, where the draft masks it before the first call → assign the masked value to a new local after the call (`index = color & 0xF`): the parameter already lives across calls, so its own update may move above them; a new value may not
- an argument copied to a second saved register at entry (`move s2,s6`), halfword stores from the copy and arithmetic from the original → the parameter is `s16` (or `u8`): its narrow home and the incoming word are two values. A local copy (`s16 left = x`) gives the same registers but not the same operand order later
- a masked size kept on the stack as a halfword (`sh`, later `lhu`) where the draft keeps a word (`sw`/`lw`) → copy the `u8` parameter into a `u16` local and extend it differently at the first use (`(s16)width + 1`): two uses with the same extension share one 32-bit value, and that value is what gets spilled
- a value stored as a halfword and then sign-extended in its own register for a call, where the draft copies it to a second register first → write the expression at each use (`x - 1` in the stores and in the call) with no 16-bit local: a named `s16` splits into a word value and a halfword copy
- rectangle sizes stored height first (`sh v0,6(s0)` then `sh v0,4(s0)`) → a chained assignment, `rect->w = rect->h = 16;`, not `setWH`
- the same `g_Self` pointer reloaded for each group of stores, each group in its own scratch register (`a0`, `v0`) where the draft keeps one register → one `Actor*` local per reload group (`task`, `task2`, `task3`): a local assigned at every reload is one pseudo and keeps one register
- several byte stores through `g_Self` after one load of it, where the draft reloads `g_Self` after every byte store → a chained assignment, `t->step = t->unk_03 = t->unk_04 = 0;`: one expression loads the pointer once, while a byte store between statements forces a reload
- one member held in different registers in two `switch` cases, where the draft's shared local keeps one register and merges the cases' tails → read the member directly in the short case (`if (rec[i].flags & 1) ... if (rec[i].flags & 0x10)`) and keep the local for the long case: one local is one value across every case
- loop-invariant addresses of one symbol set up before the loop in first-use order, each derived from an earlier one (`addiu s1,a0,82`), and stores through them (`sw v0,8(s1)`) where a draft with a pointer local stores to the symbol (`lui at`) → no pointer local: write each field as its own lvalue of the global (`g_Battle.member`). Every access makes its own address, cse relates the later ones to the first of its block, the loop pass moves that first one out and the second cse pass ties the moved ones together. A pointer local set in the same block as its uses folds back to symbol stores
- a global record pointer reloaded after each byte store through it and kept across word stores; two zero stores where the byte goes first and the word still uses the old pointer (`sb zero,5(v1)`, reload into `a1`, `sw zero,8(v1)`) → a byte store through a pointer makes cse forget the pointer global, a word member store does not. Chain the two, `rec->word = rec->byte = 0;`: the left address is loaded before the inner store. The word must be a record member (`((View*)rec)->word`): a store through a cast of a byte member's address (`*(u32*)&rec->byte`) also blocks the reload from moving above it
- a load or store through a base register in the block that loads the base, beside `lui at` accesses to other members of that record (`la a1`, `sh v0,0(a1)`, `sb v0,272(a1)`), where the draft reads or stores it absolute → a pointer local holding exactly that address, of the base's symbol, set in that block and set again before its next use (`frame = &g_T[19]; frame->active = 1;`, later `frame = &g_T[19];`): cse2 finds the live local in the constant's class and takes `base+272` back. Not across a join or a call path: cse1 folds there first (func_801D8390, commu00 func_801EEEF0)
- a global's address kept in a register and later members of that symbol read or written at N(base) (`la v1`, then `12(v1)`), where the draft reaches every member absolute → each access a direct member of ONE symbol: cse makes a later `sym+N` the first register plus N; a pointer local folds to absolute, two symbols never relate. If cse2 folds back what cse1 related, `FAKE_ORDER_FENCE()` after the first access ends cse1's path and cse2 relates across it (sisyou/00 Master_LessonGrant; battle/15 Battle_CanTarget: 83 rows without it)
- a store at a fixed offset from an address loaded in the same block (`la v1`, `sb zero,0(v1)`, `sb v0,-36(v1)`), where the draft's `p[-1].field` or the member of the global stores absolute → step the pointer, `p -= 1; p->field = v;`: the step stays an add, combine merges it into the store, and the first store keeps the register because the step still reads it. An offset from a pointer cse knows folds to the constant (func_801D8390)
- a value stored to a scratchpad halfword and shifted again for the call argument (`sll v0,a0,8`, `sh`, later `sll a0,a0,8`) → pass the cell to the call, `f(*cell)`, not the expression that was stored: the stored halfword is extended again and combine rebuilds the shift in the argument register
- one `addiu v,i,-3` and one stride product for an enemy row read at two members, where the draft multiplies `i` again for the second member → assign the row to an `s32` local, `slot = index - 3;`, and index `g_BattleEnemyBattlers[slot]`: GCC folds `[index - 3]` into the symbol offset at a second use and recomputes the product
- an array element's address rebuilt from the index after both arms of an `if` (`andi`, the stride product, `addu` of a hoisted base), where the draft reuses the arm's address → write the stores the arms share once, after the `if`/`else`: the join ends the block, so the address is computed again; cross-jumping still merges the arms' identical last statements
- element fields stored through `base + index * stride` with the base in a saved register, where the draft stores through `lui at` and the symbol → `(&g_Table[i])->member`: the address of the element is a value the loop pass can hoist the base of; `g_Table[i].member` folds the symbol into each store
- `lui at` stores to `g_Game.current` beside a separate `lui`/`addiu` of `g_Game`, where the draft builds the member base from the store address (`addiu v1,a0,-960`); a global reached directly where the draft goes through a struct base register → store through an alias symbol (`g_GameState`), or declare an alias extern at that member's address: two symbols are not related values, one symbol's members are
- a read-modify-write of a scalar with both accesses absolute (`lui v1; lhu`, `lui at; sh`) ordered before a later indexed member access, where the scalar lets the scheduler lift that access and a member or pointer form keeps a base register → read the scalar and store through an alias symbol at its address declared as a one-element array (`g_Gauge[0] = D_X - n;`): two symbols are not related, so both addresses fold, and the in-record store stays ordered against the indexed member; the same alias keeps other members absolute while a pointer is live (area075 func_801F45A8)
- a global's address in one register at the first test, copied to a second before the loop (`move t1,a0`) → a second pointer local assigned the same address inside the loop (`current = &g_Global;`): the loop pass moves that set out and the next pass makes it a copy. One local gives one register
- one `move v0,s0` return shared by the found path and the path after a call → a `u8` result local set after the inner loop and `goto done;` to one `return result;`: a second `return` is folded to the constant the test proved
- an add into a saved register that nothing reads (in the delay slot of the next test), and the register cleared before its next use; the draft's flow pass deletes the add → read the sum once in a form only combine folds: a `u16` total and the following count seeded with `count = (u8)total >> 8;`; flow keeps the add, combine turns the read into the clear. The read is always zero: what the bytes need, not known source (battle/03 `Battle_BuildCommandOrder`)
- constants stored by a per-quad loop (`li v1,1`, `li v0,0x20`) held in extra saved registers s3/s4 for the whole loop → name the scratchpad cells as globals, not through a pointer local: their address moves out first and lowers the loop threshold (`tools/rtl_dump.sh L`); a `u16` local adds the instruction still missing. A `goto` loop also stops the move, but outside a loop every use counts once and two temporaries swap registers (func_801EF750)
- two temporaries of one loop body swap registers (`lh a2`/`lhu a3`) and no expression order moves them → local allocation ranks a value by `floor_log2(uses) * uses / life`, and a use inside a real loop counts twice: write the `for` or `do`-`while`, never a `goto` loop, and compare the two ranks in `tools/rtl_dump.sh l`
- one store of a run sits behind another store and its reload (`sh s1,26` before `sh s2,16`), where every order of the stores keeps it ahead → the same sum written twice with a local for the second (`p->y2 = y + 2; ... middle = y + 2; p->y3 = middle;`) leaves a no-op move that pass 2 still schedules: the first store waits for it. `tools/rtl_dump.sh SR` prints both passes' ready lists (func_801D2D98)
- the second `sll a0,v0,6` of an angle is shared with the angle stored to the scratchpad, retail computes it twice → declare the angle source (`phase`) as `u16`: the stored `phase << 6` is then a halfword shift that cse cannot share with the call argument (func_801EF750: 114 rows to 51)
- two loops in a row whose counters share one register → one counter variable for both loops
- a value kept unmasked in its register and masked at every use (`andi t4,t8,0xff`), the masks moved out of the inner loop → a `u8` local: it lives in a byte register, so the store is a plain move and each word use extends it. An `s32` local with `(u8)` casts gives the same instructions but is set once, so the scheduler moves it
- one `sb` shared by two arms (`j` with `li v0,4` in its delay slot), and the pointer in a lower register than the draft's → store in each arm (`*flag = 4;` / `*flag = g_Mode;`): the arms merge after allocation, and the second store is one more use that ranks the pointer. A local for the value loads the constant early
- words of one global record read through one hoisted address (`0(s0)`, `4(s0)`, `-0x29(s0)`) → members of the record (`g_Game.base_x`), not a symbol per word: the first address of a block goes to a register and the next ones of that symbol become offsets of it
- stores through a pointer (`sh t0,8(s2)`) and direct scratchpad stores kept in source order, where the draft moves the direct ones first → write the direct stores as members of the scratchpad record (`SPAD(0)->vectors[1].vy`): a member store through a pointer and a scalar store at a fixed address (`SP_REF`) are taken as independent and reordered
- `i * 32 + 32` computed every turn (`sll`, `addiu`), where the draft keeps a second counter stepped by 32 → two statements, `step = i * 32; step += 32;`: a value set twice is not an induction value. A constant folded into the sum makes one of benefit 4, which is reduced
- a call result negated at entry (`negu`) and sign-extended only beside its reader, where the draft moves the whole run down → an `s32` local set twice (`height = f() / 2; height = -height;`) and cast at the use (`(s16)height`): a value set once is scheduled next to its reader
- an `andi 0xff` after the `andi 0xf` of a `u8` member, before its `sll 8`, where retail shifts the masked value at once → multiply by the power of two: `(task->unk_0B & 0xF) * 256`; `<< 8` and the casts keep the narrowing
- `addiu v0,v0,7` then `subu a0,v0,s7`, where the draft subtracts 7 from the variable first → group the constant with the variable in the source, `(7 - i) * 8 + (7 - phase)`: the sum `x + 7 - phase` is regrouped as `x - (phase - 7)`
- a store address summed into a third register (`addu a0,a1,v1`) in two cases of one switch, where the draft reuses an operand's register → one pointer local for the final address in both cases (`slot = dst + n; *slot = v;`): one value across the cases gets one register, and each sum is tied to it
- `beqz` on a count before a loop whose own test is a signed `slt`, where a `while` gives `blez` → an explicit guard and a `do`-`while`: `if (count == 0) return; do { ... } while (i < count);`
- a loop whose call argument is `(i<<21)+0x100000 >> 16` with `lui 0x20` re-created each pass (no register holds the step) → write the argument as `(i * 0x200000 + 0x100000) >> 16` and let the loop pass reduce it; a hand-kept `x += 0x200000` is hoisted into a saved register
- a retry loop whose first pass (index 0) has nothing to compare: `beqz` over the compare loop straight to the next index → `do { v = f(); *p = v; if (i == 0) break; for (j = 0; j < i; j++) { if (tbl[j] == v) break; } } while (j != i);`, with `i = 0; p = tbl;` as separate statements before a `for (; i < n; i++, p++)`; the global read-modify-write through `s32* zp = &g_Zenny` when a store to another global sits between
- a value read from a global before each of three primitives gets a scratch register (a2) where retail uses v1 → one local per primitive (`c`, `t`, `n`), not one reused local: the merged live range takes the argument register
- a `mult` by a small constant (`li v0,0xE; mult a0,v0`) where the draft emits shifts and adds → the factor is a local assigned the constant (`s32 k = 0xE;`) in the block that uses it: expand sees a register, `mult` stays, cse then folds the register to `li`
- a loop bound `start + (count + 9)` added as `addiu v0,v0,9` on the count and then `addu` with the start (`s2`), the start also copied to `s7`, where the draft adds 9 to the start first (`addiu v1,s2,9`) → hold the constant in a local set at entry, `rows = 9;`, and write `i < start + (count + rows)`: with the literal, fold and combine regroup the sum so 9 joins the start, and the start loses its copy (shop func_801E45C0)
- two loop values that swap saved registers through the whole body (the count in `s2` and the index in `s3` in retail, the reverse in the draft), the sort walkers in saved registers where the draft gives them temporaries → one variable per role as retail reuses them: the sort walks with the index and the count, the later loops count with the count, and a value that two loops share in the draft (the level rank) gets a variable per loop; each change moves uses between the two priorities (battle/03 `Battle_BuildTurnOrder`)
- a scan constant set in the entry block ahead of the panel base (`li a2,7` after `move a0,zero`) and kept in a register across the loop, where the draft sets it after the base or pins it → hold it in an `s32` local set right after the counter, `i = 0; terminator = 7;`: a `u8` local narrows the compare and the constant is set again beside its use; the order of the two sets is the order of the two instructions (bate func_801D1C90)
- the scratchpad cell loaded before the slot-index store and again for a later member update (the first load stored into the slot) → store the cell into the slot first, then the byte clear: `slot[i].target.party = g_Self; slot[i].header.mode = 0;`
- a swap of two values through memory that retail does with three `xor` and reloads; a table index that copies the counter before it steps → `a ^= b; b ^= a; a ^= b` on the members; `table[j++]`
- a facing byte stored in each arm of a two-level side test, each arm re-reading the actor and storing through the task cell, with one shared tail → write four arms, each `g_Self->facing = X->facing [^ 2];`; a local `facing` or a `?:` merges the arms
- a slot loop storing the task cell first, then a derived value computed at its store, with no local → store `target.party = g_Self` first, then the mode, then compute the derived value inline in the last store
- two `Coord` members written as halfword pairs, the table load landing between the two stores → write the integer part before the fraction: `pos.x.part.integer = table[i]; pos.x.part.fraction = 0x8000;`
- an `lbu` from a volatile global used directly in `sltiu` with no following `andi` → read the byte through a non-volatile pointer cast and hold it in a `u32` local
- `setRGB0` to `setRGB3` on one primitive with the same three values → `GFX_SET_RGB_ALL(poly, r, g, b);`: a statement macro in `gfx/prim.h`; quads with a colour per vertex keep the four calls
- a repeated run of statements (`prim = (POLY_G4*)g_GfxPrimCursor; SetPolyG4(prim); SetSemiTrans(prim, 1);`, a `rsin` and `rcos` pair) that a statement macro would put on one source line → keep them written out: `-g` line notes keep the instructions of a source line together, so the macro, or the same statements joined on one line, changed the code at all 211 such primitive starts and all 99 polar pairs; test each site, and keep only the runs that match
- scratchpad vertex 0 zeroed, vertex 1 copied from vertex 2, vertex 2 set from `rsin`/`rcos` of one angle → `GFX_STEP_TRIANGLE_FAN(angle, radius);`: a statement macro in `sys/scratchpad.h`; the `setVector` form keeps its own stores
- `g_ScriptVars[0]`, `[1]`, `[2]`, `[3]` each stored 0 → `SCRIPT_VARS_CLEAR_ALL();`; without the choice variable, `SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();`: statement macros in `game/script.h`
- a loop over `BMAGIC_EFFECT_COUNT` rows storing 0 to `header.flags`, `header.mode` and `header.step` → `BMAGIC_CLEAR_EFFECTS(i);`: a statement macro in `bmagic.h`; `magic003/03` keeps the loop written out because its bytes change
- `i = 0`, then the working palette row 26 and the arena row 26 loaded into two `u16*`, in that order → `BMAGIC_POINT_AT_PALETTE_ROW(dst, src, i);`: a statement macro in `bmagic.h`; the loop that follows stays in the member
- `SetDrawMode` on the cursor, then `GFX_AddPrim` of a `DR_MODE`, in a straight run → `GFX_ADD_LAYER_DRAW_MODE(layer, tpage)`, `GFX_ADD_DRAW_MODE(tpage)` (slot 1) or `GFX_ADD_DITHERED_DRAW_MODE(layer, tpage)`: statement macros, so the bytes stay where the written-out pair put them; the inline `GFX_AddDrawMode` can move a load
- `lui 0x1F800044` and a load before every access → a symbol for the cell (`tools/symbol.py add`), read directly each time; a cast of a constant address or of `g_ScratchPad` makes GCC hoist the base into a register
- a local set to `g_Self->unk_09 - 1` or `g_Self->timer - 1`, then stored back into that field → `ACTOR_COUNT_DOWN(remaining, field);`: a statement macro in `sys/actor.h`; the test of `remaining` stays in the caller
- `Effect_SetActorMatrix();`, one draw call, `PopMatrix();` → `BMAGIC_DRAW_IN_ACTOR_MATRIX(draw);`: a statement macro in `bmagic.h`
- `if (g_Self->header.flags != 0)` around that run → `BMAGIC_DRAW_IF_ALIVE(draw);`
- `if (g_Self->header.flags != 0 && g_Self->header.step != 0)` around that run → `BMAGIC_DRAW_IF_RUNNING(draw);`
- `SYS_DISPATCH_BYTE(table, g_Self->header.step);`, then the draw while the effect is running → `BMAGIC_DISPATCH_AND_DRAW(table, draw);`
- `if (g_Self->header.flags != 0 && g_Self->header.step != 0)` around a call that pushes the effect's own matrix, a draw call and `PopMatrix();` → `BMAGIC_DRAW_IF_RUNNING_IN_OWN_MATRIX(set_matrix, draw);`
- `SYS_DISPATCH_BYTE(table, g_Self->header.step);`, then that guarded draw → `BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(table, set_matrix, draw);`
- `UI_MessageStartArea(id)`, then `g_GameStateIndex = GAME_REQUEST_MESSAGE`, then the scene step → `SCENARIO_MESSAGE_WAIT(id, step)`; without the step store, `MESSAGE_START_WAIT(id)`: statement macros that expand to the written-out stores in order
- `g_ScenarioState.step_05 = 0;`, then `g_ScenarioState.state_04 = 0;` (the scene's opening position) → `SCENARIO_RETURN_TO_START();`: a statement macro in `scenario/state.h`
- a call result narrowed into a fresh register (`andi a0,v0,0xff`) where the draft narrows it in place → declare the slot `u32` and mask the call with `& BYTE_MASK`: the wider pseudo no longer ties to `v0`
- a palette scaler whose green channel is copied unscaled (`andi a1,v1,0x1f`, `sll a1,5`, two `mult`) → scale red and blue, take green as `(color & 0xFFFF) >> 5 & 0x1F`; declare `color, red, green, blue, dst, i` in that order: the order alone moves the pointer and colour registers
- a byte-or-0xFF copy where retail loads into `v0`, tests, puts `li v0,255` in the `beqz` delay slot and reloads in the fall-through, one `sb` after the join → an `s32 letter` local: `letter = tbl[...]; if (letter == 0) { letter = 0xFF; } else { letter = tbl[...]; } *dst = letter;`; a `u8` local or the ternary leaves the result in `v1`
- `li -1` for a 0xFF cap (`li 255` in the draft), or the reverse → an `s8` local gives `li -1`, a `u8` local `li 255`
- a `bnez` over an `li` where the draft branches the other way → invert the `if`/`else`
- a loop value in its own incrementing register (`li s3,16`, `addiu s3,8`) while its sibling is recomputed from the index (`sll a2,s2,3`) → write the repeated expression, `(i << 3) + 8`; a local counter takes the other register and reorders the preheader
- a loop over battlers with a hoisted byte offset (`s1 += 0x118`) and a separate counter in `s0` → an `s32` counter, the slot id cast at the call, `(u8)(i + 3)`; a `u8` counter forces `andi` on every use and a second pointer
- register swaps in one branch (`sltiu v0,a0,111` against retail `sltiu v0,a1,111`) → trace the retail compare register to its local: retail tests `old_cursor >= 111`, not `first_row`; a second `u8` local per branch moves the register too
- a store of the unmultiplied operand between `mult` and `mflo`, while the sum uses the product → keep the raw member in the local and multiply at the use (`step[0] = task->unk_64; cur[0] = to[0] + step[0] * frame;`): storing the product puts `mflo` before the store
- two `u16` members decremented, loaded in address order, both stored after the subtracts, the tested one in the `bnez` delay slot → one `u16` local per member, minus 1, stored in load order, then test the second: `count = a - 1; timer = b - 1; a = count; b = timer; if (timer == 0)`
- a store of one member through the task pointer loaded at the top of the block, then a reload for the next member → a local `Actor* task = g_Self` for the stores that share the load; the step increment reads `g_Self` again
- a prim-cursor bump that stores `g_GfxPrimCursor` before the rect words and reloads it as the `SetDrawArea` argument after a `memcpy` → `cursor = g_GfxPrimCursor; g_GfxPrimCursor = cursor + sizeof(RECT);` first, then the rect stores, then `SetDrawArea((DR_AREA*)g_GfxPrimCursor, cursor)`
- sprite record stores in retail order (`u0 v0`, `w h`, clut, the `0x80` colour bytes last) with the prologue copying `a0`, `a1`, `a2` in order → permute the store groups with `match.sh` (24 orders); copy the last parameter first in the body (`slot = index;` ahead of the `GetGraphType()` test)
- init stores where the scale pair and a flag byte swap places → permute the 3-4 stores that share a `g_Self` load with `match.sh`; one order is exact
- a frame 8 bytes larger in retail than the draft, every instruction equal, no callee takes a buffer → `FAKE_STACK_PADS(u8, 8)`; pure C leaves the three frame rows and the saves. One `Coord x = {value};` on almost any argument gives the same 8 bytes, so a single union is no evidence: replace a pad only when the union count equals the plain-word arguments of its position calls (game/00 func_801B0E44, 64 bytes, 4 calls)
- frame bytes no local explains, above the spill slots or at the bottom, and `rtl_dump.sh l` lists a pseudo `ST_REGS or none` that no insn uses → an orphan: combine folded that pseudo's insns away and kept its reference count, so reload gives it a slot (4 bytes, 8 when it was narrow): an `s16` compare's `sll`/`sra` pair, or a symbol-plus-index table read before a call and again after it; change the form that makes it, never pad
- a frame 8 bytes larger in retail with the extra slot above every spill slot, in a function that adds a constant to fixed-point members after its projection calls → a brace-built `Coord v = {value};` for the constant, in a block opened after the last spilled value is set: slots follow pseudo order, so it lands above the spills; declared before the first `RotTransPers` it takes a lower slot (shisu/00 func_801D2308, frame 240 without it). Either edge constant fits, so the slot is evidence, not the value
- frame bytes per call of a small helper, below the spill slots → a `static inline` helper whose local is a record or has its address taken: each inline site keeps its own slot, and addressed locals in disjoint blocks never share one
- a frame 8 bytes off retail per narrow counter or table member stepped by one, nothing else differing → switch the step's form, `x--` against `x -= 1` (`++` against `+= 1`): one of them leaves a dead narrow pseudo that reload still gives a slot; it went either way (palette fades `--`, bate `+= 1`, scena08 `--`)
- untouched bytes at the bottom of the frame, just above 0x10(sp), in a function whose calls take 4 arguments or fewer → the outgoing-argument area of a call the compiler deleted: a call with 7 or 8 arguments under a constant-false test gives retail's frame (area077 func_801F4078 0x28, area148 0x801F4DF0 0x40); use it only when a sibling makes that call live
- a draft frame 8 bytes larger than retail, a symbol-plus-index row read before a call and its member read after it → read the member after the call through its own byte view and narrow the last read's index, `D_COUNT[(s16)(i * sizeof(Row))]`: the row base shared across the call is the orphan (Fishing_FishAppear)
- a draft frame larger than retail by 8 bytes a slot, every instruction equal, two `Coord` unions set half by half in registers → change the order of the half stores between probes (`b.part.fraction` before `a.part.fraction`): each order leaves a different count of dead mask pseudos with a slot; try every subset of the swaps by script (game/00 func_801C41D0: 72 to 48)
- frame bytes above the spill slots, one slot for each read of a `u8 [][3]` table but the last → how the reads view the table: each read through a cast record pointer (`((Rgb3*)T)[i].g`) or an offset base (`(&T[0][k])[i * 3]`) keeps an orphan address pseudo; a typed table or separate byte symbols keep none (area148 0x801F4A50)
- frame bytes no local explains, 8 for each fixed-point argument of a call (0x10 per `Area_HeightSample` or `Area_CellAddPrim` call), often with a load or the `addiu sp` one cycle off → a brace-initialised union local per argument, in a block at the call: `Coord x = {value}; Coord y = {value}; f(x.fixed, y.fixed);`. The constructor of a union held in a register leaves a `(clobber (reg x))` that no pass deletes; the pseudo gets no hard register and reload gives it an 8-byte slot. It also fills a scheduler cycle. Never pad (area042 func_801F2C84)
- an unused or oversized array local that sizes a draft's frame (`u8 scratch[32]`, `s32 point[8]` for three words) in a function with position calls, often beside a `FAKE_BARRIER` or a store order that will not settle → the constructors above in disguise: size the array for its use and write `Coord x = {value}; Coord y = {value};` at the call, 16 bytes a call. Their clobbers take scheduler cycles, so the barrier and the order difference go with the array (area111 func_801F2DA0; scena15 func_801F97CC; area196 Area_DrawRingCone, one call of three)
- a frame 16 bytes larger than the locals and calls need in a function that draws or places at a cell, or an empty function with a 16-byte frame → a position pair built for a call that compiles to nothing: two unused `Coord x = {v};` locals reproduce it with any value, so nothing shows which; keep `FAKE_STACK_PADS(u8, 16)` and say so in its note (area139 `Area_GaistPulsePlace`)
- a load on the other side of a store than in retail, or two stores swapped (`rtl_dump.sh S`): class each access fixed (global plus constant) or varying (a register in the address), record (member, element) or plain (a name, `*p`, `LOH()`) → fixed and fixed pass when the symbols differ; varying and varying never do unless each names its own global (`gA[i]`, `(&gB)[i]`, a cast view); fixed and varying pass only when the fixed one is plain (a scalar, `LOH(g)`) and the varying one a non-char record access (`p->m`, `p[i]`, `gA[i]`). Store pairs follow the same rule
- the fix for that order: a later load or store that retail keeps behind a store, or moves ahead of it, where the draft does the other → to hold it, read the fixed global as a member or element (a record alias, a one-element array), or store through a plain view where the code writes half a cell (`LOH(prim->y3)`); a char-typed varying access passes nothing. To let it pass, the reverse. `volatile` orders only against `volatile` (area067 func_801F38A0)
- an angle byte sign-extended then shifted (`sll a0,v0,24`, `sra a0,a0,16`) ahead of `rsin` → `rsin((s8)phase << 8)`, while the scratch cell stores the unsigned `phase << 8`
- `quality` counts a raw `*(u8*)&x` cast after a draft becomes `MATCH` → the draft body is not counted while `NON_MATCHING`; write `LOBU(x)` and measure again
- a per-actor record read as `lui at; addu at,at,idx; lw lo(at)` for every member → byte arithmetic from the array start, `*(s32*)((u8*)g_Actors + ofs + 0x34)` with `ofs` a `u32` byte offset
- two address adds in retail order `addu v1,v0,a1` (offset, base) where the draft emits `addu v1,a1,v0` → write the sum as integers, `(u8*)(offset + (s32)dst_base + i)`: pointer arithmetic canonicalises the base first
- `y + n * 13 + 26` where retail adds `26` before the base → parenthesise `base + (n * 13 + 26)`
- a table read as `lw sym(reg)` where the draft loads the symbol into a register first → declare the table as an array of its record and index it (`g_Lists[row][list].tail`); a cast of the symbol to a pointer type makes the address a pointer value, which GCC loads and hoists
- two stack words advanced by the same constant at the end of an outer loop, one copied to a saved register before the inner loop → a two-dimensional array indexed by the outer counter (`[row]`, `[row - 1]`): the loop pass turns each row offset into its own induction value; explicit offset variables give the same code only by accident
- a constant or address rebuilt with `lui` at every use in a loop, where the draft keeps it in a saved register (or the reverse) → the loop pass moves a value out when `threshold * uses * life >= loop size`, and lowers the threshold by 3 for every value it moves, in source order; `-dL` prints each decision. Reorder or respell the earlier statements so the earlier values move (or stay) as retail's do
- a hoisted `lui`/`ori` constant that takes a saved register from a loop counter → a moved one-instruction constant or symbol is re-created at each use when it gets no register; a `lui`/`ori` constant is two sets and competes for one. Stop its move (row above): five identical uses combine, four may not reach the threshold
- a value copied to a second saved register before a loop (`move s5,s0`) while the first register goes on with a sum (`addu s0,s0,v0`) → two locals of two widths: the `s32` one is stepped and stored (`y += FIXED_MUL(...); v.vy = y;`), an `s16` copy taken before the step is what the loop reads (`centre = y;`). One `s32` local read on both sides keeps one register (func_801F01AC)
- two word globals at adjacent addresses stored to `x` and `y` members, the second global loaded after the first store (`sw v0,52(v1)`, `lw v0,%lo(G+4)`, `sw v0,56(v1)`), where the draft loads both first and the registers shift → read them as one record, `((AreaScrollTarget*)&g_AreaScrollTargetX)->y`, with the stores in `x`, `y`, `z` order: a member load stays behind a word member store, a scalar load crosses it; a byte store holds both kinds (`rtl_dump.sh S` lists each load's stores)
- a pointer local built as `addiu reg,other,-N` from another scratch address → assign the pointer local after the statement that reads the other address of the same symbol; before it, the later address is built from the local instead
- two arms that compute the same expression of a parameter separately (retail), one from the incoming register and one from its copy, where the draft shares the constant and merges the stores → the parameter is narrower than `s32` (`s16 degrees`): its incoming word and its narrow home are two values, so the two arms are not one expression. Check the callers' argument code before changing the prototype
- a distance test whose `bgez`/`negu` is right but whose registers differ (retail subtracts into the first operand's register: `subu v1,v1,a0`) → write the test on `abs(a - b)` with no local: the built-in is one instruction for the allocator, tied to its operand, and does not split the block. A local with `if (d < 0) d = -d;` or `ABS(d)` is a branch, so the difference takes the other register
- a two-part test that ends `slt v0`, with `move v0,zero` early in the first block and no temporary in `v0` after it → `if (a) { if (b) { return 1; } } return 0;`. `return b;`, a result local and `a && b` each keep `v0` free for temporaries, and the frame or a `FAKE_REG` pin then hides the miss (`Actor_IsInRange`)
- a global read again after a store to an array element, and the element just stored loaded again → the store goes through a pointer local: `p = &table[i]; *p += n;`. A store through a plain register address drops every remembered memory value; `table[i] += n` drops only other array and struct values, so the reads after it are reused
- two thresholds chosen by a flag run one shared body (`bnez flag` over a `sltiu`, then a `j` past the body) → one condition: `if ((flag == 0 && n >= A) || (flag != 0 && n >= B))`; an `if`/`else if` with the body written twice is merged differently
- a call's constant arguments (`move a0,zero; li a1,491`) sit above the copies of two `s32` parameters (`move v1,s1; addiu s1,s1,64`) → the parameters are `s16` and the corners are one `setXYWH(prim, x, y, w, h)`: the narrowed copies and the sums are then new values, which pass 1 places next to their stores and under the argument loads. `left = x; x += 64;` on `s32` parameters keeps the copies first (func_801F4E8C)
- a packed value stored to a global, then its low byte tested from the register → build it in a local, first operand first (`v = (a << 15) | (b << 8) | c;`), store the local and test `(v & 0xFF)`; testing the field local instead moves the first shift out of the join block
- `g_Self` (or another scalar global) loaded again after byte stores to an indexed record, held so far by a `FAKE_BARRIER` → order the stores: the word store that reads the global first, the byte stores after it. A byte store to a varying address drops every remembered value, a word store into a record does not, so the next read of the global reloads by itself
- `andi 0xFF` on a `u8` counter before `sll 3`, stored to a byte → `count * 8 + 1`; with `count << 3` the mask is folded away because only the low byte is stored
- a clamp of bytes against one level: `sltu`, `beqz`, then `move` of the unmasked level, the store in the next test's delay slot → a conditional expression per store: `dst[i] = (src[i] < level) ? level : src[i];`. A value local with an `if` gives each channel its own register and moves the base-address loads
- a case of a loop's switch whose own `j top` carries the cursor step in its delay slot, where the draft is one instruction short → end the case with `break` and let the step after the switch run: the jump to a tail that is only `step; j top` copies the step into its own delay slot. A second `p++; continue` in the case merges with the tail and drops one jump
- a parameter copy (`move s7,a0`) placed after the zero inits, next to the first statement that reads it → a local assigned once is moved by the scheduler to just before its first reader in the block; a local assigned twice keeps its statement order. A first statement that copies the last parameter stays at the function entry
- a walking pointer initialised in the loop preheader (`move t1,t0` after the count test) and a count re-read as `lhu 2` → index the outer pointer (`record[i + 1]`, `((u8*)record)[i * 4 + 5]`) and let the loop pass make the pointer; test the count as `(s32)(word >> 16)` with the word re-read at the loop end
- a table address summed in another order (`x*4 + base` first, where retail adds the column to `row*4 + base` last) → build it in two statements with a row pointer: `row = base + y * width; cell = (T*)(x * 4 + (u32)row);` one expression is re-associated before the instructions are made
- `lw` of a whole word followed by `sll`/`sra` pairs where a draft with 8-bit members or bitfields loads bytes → the source shifts the word: `((w) << 16) >> 24` per byte. Both operands of an `||` then share one early `lw`, and a read after a store is narrowed again (`lb -1`, `lhu 2`, `lbu 3`): copy each site's width and cast from retail
- a callee-saved counter stepped in a call's delay slot or between its argument loads → put the step after the call statement: an instruction after a call that the call does not touch can fill its delay slot, and the scheduler may lift it among the argument loads; zero-inits and a parameter copy too (area174 `Area_BlockRoomGateWaitFlag`)
- a global's address held in a register and stepped (`addiu v1,v1,0x30`, `addiu s0,a0,0xB4`), where the draft addresses each neighbour by its own symbol → the source walks a pointer local: `p = &D_A; i = *p; p += 0x30; state = (s32*)p + i;` and `ring = &g_Base; sizes = (s32*)((u8*)ring + 0xB4);`. A pointer local to one byte (`bank = &D_B;` read as `*bank` at each use) gives the callee-saved address register with a fresh `lbu 0(s0)` per use
- a call's `short` result stored to a byte and tested with `sll 24`/`sra 24`, with no `sll 16`/`sra 16` → hold the result in an `s8` local: an `s32` local keeps the 16-bit extension of the return value
- a draft more than 10% off in size, or over 60 diff rows → it may hold another function's body: compare with the target asm and rewrite from it
- callee-saved registers saved in another order in the prologue → make one local 8-bit (`u8`, `s8`): its width changes the allocation order
- an `li` in a delay slot after a global store, where the draft loads the constant earlier → assign the constant to a local before the global store
- a constant loaded at the head of a run of stores (`li a1,7` above unrelated stores), where the draft loads it just above its first store → hold it in a local the function sets twice or more: a pseudo with one set is placed right above its first use (`birthing_insn_p`); one with two sets keeps no boost and floats to the block top
- constants loaded at the top of a run of literal stores (`li v1,1`, `li a0,2`, `li a1,-100` at entry) and one register reused for each value, where a draft in retail's store order or through a walking pointer loads each beside its store → write each record's fields as literal stores in member order, record by record (`g_UIPanelTasks[1].active = 1;` ... `g_UIPanelTasks[1].pos.vy = -0x64;`): the scheduler then hoists the shared constants as retail does; locals for them are folded back to the constants (shisu func_801D1D1C)
- an `sra`/copy for a call argument placed above the other argument's `move`, where retail computes it last → the value is a local with several sets (it floats to the block top); give that use its own once-set local: it then sits right above its first reader
- an invariant divisor lifted into a saved register → compute the divisor into the result local first, then divide by it: `r = d; r = x / r;`
- one `sll` then two `sra` on one value → an `s16` local set from `(s8)x`
- a `u8[3]` copied into a stack local → `memcpy(local, src, 3)`
- a bounds test with two `sltu` or-ed into one branch → `|` of the two unsigned compares: `(u32)x >= w | (u32)y >= h`
- a `beq` chain where retail has a jump table whose other entries go to the default → empty `case N:` labels until the switch has five case nodes; adjacent labels on one body merge into a range that counts as two, so space them out (scena12 `func_801F7F78`)
- a `.rodata` row followed by a `bin` row in `splat.yaml`, and the table lands after the bin's bytes → `bin` rows link into `.data`: make every row after the first `.rodata` row a `.rodata` row of a C unit
- a jump-table function's asm keeps no `.rodata` section after its row is added → name the row after the function and give the function its own `c` unit; splat moves a table only into the function its row names
- a spawned-actor pointer in `a0` where retail has `v0`, set in several arms → declare the pointer inside each arm's `if` block, so each copy stays local to its block
- `andi x,x,0x8000` of a loaded value after the `multu`, and the quotient in the wrong register → compute the mask into a `u32` local before the division
- one constant loaded early into another register before a run of global stores → permute the order of the stores; the scheduler moves the constant only for some orders (scena12 `func_801F8A04`)
- a constant in the branch delay slot, then the `g_Self` load, a `nop` and the store; the draft with the volatile cell loads `g_Self` first and leaves the slot empty → that read is not volatile: the delay-slot pass never moves an instruction across a volatile load. Keep the volatile cell for the stores that must stay and read through a plain view, `((Actor*)*(struct Self**)&g_Self)->header.mode = 0x17`
- a prim byte read back right after its constant store (`sb v0,12(s0)`, `lbu t1,12(s0)`), the copies stored at the end → plain field statements (`prim->u2 = prim->u0`) with a store to another field between the store and the read, so the value is not folded; search the order by moving one statement at a time from retail's store order (two rounds found tpage, u0, u1, clut, u2, v0, v1, u3, v2, v3)
- `addu` operands swapped in a sum with a `short` (`y + height`), or `x + 2 + half` folded to `x + (half + 2)` → both operands `s16` variables keep the source order (an `s32` operand is narrowed into a temporary that goes second): `s16 x, s16 y` parameters; `(s16)(x + 2) + half` keeps the inner sum
- three saved registers rotate among values that live across calls → `tools/alloc_priority.py`: the order is uses over life; store a value's last use later to lower it, or compute the other value later to raise it, and read the new numbers before the next try
- two values that live across calls swap saved registers (`s1`/`s2`), same instructions otherwise → global allocation takes values by `floor(log2(uses)) * uses / life`, highest first, a tie to the lower pseudo, each into the lowest free `s` register (`tools/alloc_priority.py`); uses count 2 inside a loop; change the source's count: re-read or reuse, inline or a local, an earlier or later last use
- a saved register taken by a value that lives in one block (`b<N>` in `tools/alloc_priority.py`) before a longer-lived one → local allocation runs first, block by block, by the same priority over the value's span in the block; the global values then take the `s` registers left free over their whole life
- a tie between two equal-priority values goes the other way → pseudo numbers follow creation at expand: parameters, then named locals in declaration order (not first assignment), then temporaries in evaluation order; swap the declarations or the operand order
- a block-local value in `v1` where retail has `a0` (or `a0` for `a1`) → a value copied to or from a hard register takes it when free over its life: an argument it is passed as, the parameter it came in, `v0` it returns; else values take `v0`, `v1`, `a0` up by priority; pass the value straight as that argument or reuse the parameter
- a value kept in `a0` across an if/else (`sll a0,a0,9`, `andi a0,a0,0xfff` in one arm) where the draft keeps it in `v1` → one variable of its own, updated in place in each arm and passed as the argument (`angle = f * 512; if (i == 0) angle &= 0xFFF; else angle = ...; rsin(angle)`); a variable shared with an earlier block gets one register for both
- a clamp whose bound sits in the argument register and the clamped value in `v1` (`move v1,a3`, then `andi a3,v1,0xff`) → assign the clamped variable in each arm (`if (limit < box.h) h = limit; else { h = box.h; ... }`), not load then overwrite: the bound dies into the copy and takes the argument register's preference
- a case's block-local values one register up (`a0` for `v1`, `v1` for `v0`) before a `j` to the epilogue with `andi v0,...` in its delay slot → `break` to the function's own `return value;`, not `return value;` in the case: the in-case return sets `v0` in the block and the scheduler hoists it, so the block's values cannot take `v0`
- a constant multiplier in `a0` that retail loads into `v0` beside `mult`, in two calls that each scale by their own pair of steps → one pair of step variables per call: one pair reused for both calls lives across the first call and moves every constant down a register
- a step-switch local (an actor pointer, a slot) in a saved register, or in v1 where retail has v0, in only some cases → declare the local inside each case's block: one function-scope local is one pseudo for every case, so a call in one case moves it in all of them
- two bounds of one value tested as two `slt` against `lui`/`ori` constants, where the draft folds them into one `sltu` range check → nest the second bound in its own `if`: GCC merges adjacent `>=` and `<=` tests of one value into an unsigned range
- a byte tested `beqz` to one arm, then `beq 1` to another, then `j` out, with both arms after the tests → a `switch` on the value with `case 0` and `case 1`, not an `if`/`else if` chain
- a `beqz r,case0; beq r,1,out; j default` dispatch where the draft's `switch` inverts the first test to `bnez` → list `case 1: break;` before `case 0` (which falls into `default`); the case order sets the compare chain
- the timer and the flags it guards reached from one base register (`addiu a0,s0,0x63A`) → both are members of one symbol (`g_SaveData.scene_event_timer`, `.scene_event_flags`), not two globals
- an operand of the next test computed in the delay slot of the previous `bnez` (`andi v0,a0,6`), where the draft computes it after → nest the test and assign that operand to a local first (`phase = frame & 6; if ((mode & 3) == phase >> 1)`)
- a frame 16 bytes larger than the draft's, with row products kept in stack slots (`mflo t0`, `sw t0,40(sp)`) while loop constants hold the saved registers the draft gives the products → store each product once per primitive: `prim->y0 = prim->y1 = base - row * step;` in place of `setXY4`, which reads it twice. The allocator ranks a value by its uses, and a store between two reads stops the reads from merging
- two prim fields reloaded into `a2` and `a3` right after their first stores and written back after later in-place adjustments, where the draft adjusts every field through `v0` and `v1` in pairs → hold the two adjusted values in typed locals (`bottom_y = prim->y2 - 1; bottom_v = prim->v2 - 1;`) and store them after the adjustments they span: the first scheduling pass keeps a load two instructions before its use, so only a local keeps a value live across other statements
- equal values that alternate between two registers in the opposite phase to the draft's (`a0`, `v1`, `a0` against `v1`, `a0`, `v1`), a third register taken near the end → declare the locals in the reverse order: values of equal allocator priority are placed lowest pseudo number first, and locals get their numbers in declaration order
- `bnez v0,L` with `ori v0,s0,2` in its delay slot and `move v0,s0` after it, a symbol address rebuilt after the join, where the draft has `beqz` around `ori s0,s0,2` and keeps the address in a second saved register → an `if`/`else` that assigns a second local, the plain copy in the taken arm, and the first value in an `s16`: `odd = f() != 0; if (g() == 0) { row = odd; } else { row = odd | 2; }`. The extension stops the jump pass from folding the arms, and the join stops the address reuse
- two arms that each load every argument of one shared `jal`, the argument `(s16)x` shifted in both and not strength-reduced → two calls, with the stepped values written from the counter (`left + i * 32`, `table[first + i]`) and `s16`/`u8` parameters; a hand-stepped `x += 32` used twice is reduced to a `lui` step
- `beqz` to the epilogue with `move v0,zero` in its delay slot, then `bnez` with `li v0,1` in its delay slot and `move v0,zero` after it → `if (!a || !b) { return 0; } return 1;` written with the negated tests; `if (a) { if (b) return 1; }` folds the second test into `sltiu`
- an address rebuilt in one arm (`addu v0,t5,a3`, `lw a1,4(v0)`) with the index first, where the draft reuses the pointer that already holds base + index → put the stepped index in a local (`next = width + 1; next_offset = stride + 4;`) and index with it: the sum of local and base is not the earlier pointer plus a constant when the common-subexpression pass runs, and the combine pass folds the constant into the load afterwards
- arguments copied to `t0` and `t1` and a constant base in `t3`, which the draft reaches only with register pins → write the address sums as retail evaluates them, one local per partial sum (`column_offset = column * 4; row_cells = row_start * 4 + BASE; cell = column_offset + row_cells;`), the base added last inside the other sum: the partial sums then hold `a0` to `a3` while the arguments live, and the pins go
- a parameter lands in a saved register where retail consumes it straight from `a0`/`a1` (`move s5,a0`, `sw s5,44(sp)` before the use), and a pinned copy only adds `move t0,s5` → the parameter's own pseudo is allocated before any local exists, so `FAKE_REG` and local copies cannot reach it: compare the entry block's other consumers (`tools/alloc_priority.py` shows the parameter at uses 2, life 6, priority 3333) and lower the pressure around it, or accept the frame word
- a 0/1 flag or a byte argument made in `v0` or `a0` and copied to an `s` register (`sltu v0`, `move s2,v0` in a delay slot), where the draft computes it straight into the `s` register or swaps two `s` registers → declare the flag `u8` (`u8 blocked = F() != -1;`) and the parameter at the width it is stored (`u8 type` for an `sb`): the narrow pseudo keeps its own copy and its retail priority. It replaced 28 pins and uses in four plchar shared bodies (`PlChar_SpawnActor`)
- a counter cell re-read after each slot store through an index (`lh` again before each `g_Actors[n].m = v`), where the draft reads it once through a plain `s16*` to the cell → read the cell as its record member (`g_ScratchPad.cells.halves[0]`): a fixed member is forgotten at every store through an index, a plain scalar is not. It replaced the barriers and the volatile increment in the game spawners (`Actor_SpawnNoRoute`); keep the pointer where retail holds it in a register
- a read-modify-write of a scalar global through a built address (`la v1`, `lhu v0,0(v1)`, `addiu`, `sh v0,0(v1)`), where the draft reads and stores it absolute (`lui; lhu`, `lui at; sh`) → a pointer local to the global, set just before the update (`substate = &g_GameEntrySubstate; *substate += 1;`): the address stays in one register for both accesses. It replaced `FAKE_VOLATILE` in `Game_ShopLoadOverlay`, scena17 `Scene_EnterSaveMenu` and `func_801BFF9C`
- back-to-back stores to the task cell kept (`sw` to `0x1F800044` three times, the middle value dead), where the draft drops the overwritten store and needs `FAKE_DECL_SELF_VOLATILE` → store the overwritten value through the cell's untyped view (`*(void**)&g_Self = g_Game.members;`): the dead-store pass keeps a store whose lvalue type differs from the next one. It replaced the volatile cell in 14 area134 handlers; `SELF_SET` stays plain, since the view moves code in 5 other images
- an `s8` table value shifted left (`lb`, `sll 7`) where the draft loads it `lbu` and sign-extends with `sll 24`/`sra 17` → multiply instead of shift: `table[i][0] * 128`
- an absolute difference whose compare loads the second operand first (`lh v1,second`; `lh v0,first`; `slt v0,v0,v1`) → name the operand retail loads first first: `(second > first) ? second - first : first - second`
- an `s16` member loaded `lhu` inside a sum stored back to an `s16`, where the draft loads it `lh` → cast that operand: `error += (u16)delta.vy * 2`
- a position pair stored with `addiu` then `sh` of a negative constant and read with `lhu`, where `u16` members need `LOH(x)` at every store → count the casts each declaration needs across the matched users and keep the smaller: signed `DVECTOR` with `(u16)` at the `lhu` reads for `MenuPanelTask.pos`, `Vec2U16` for records whose users read it unsigned
- an index table read that retail keeps below a store through an indexed record (`lbu` of `g_CharSlot[6]` after `sb` to `g_Characters[...]`), where the draft hoists it and needs a barrier → drop `const` from the table's declaration: a const load passes every store, a plain one stays behind a char store at a varying address (g_CharSlot: 7 barriers and one register pin)
- a table byte loaded `lbu` then `sll 24`/`sra 24` into a `mult` with an `lhu` halfword, where the draft reads the byte through `FAKE_VOLATILE` → a 16-bit multiply: `s16 product`, `s16 offset` and an `s16` member; an arm that adds the offset writes the corner into an `s16` local first and then adds (`corner = base; corner += offset;`), which keeps retail's `addu` operand order (Area_Update, area147)
- a record set up through one base register at offset 0 (`sb 0(a0)`) and once more at a later record's offset (`sb 0x6C(a0)`), every other member by `%lo`, where the draft pins the base → write every store through one record pointer and step it to the next record (`panel = &g_UIPanelTasks[16]; panel->active = 1; ...; panel += 3; panel->active = 0;`): cse folds the other members to the symbol and keeps the register only for offset 0; a random statement-order search then settles the schedule
- a packed word turned into a coordinate as `srl 8` and `and 0xFF0000` (or `and 0xFF0000` alone), where `TO_COORD(word >> 24)` gives `srl 24`/`sll 16` → write the mask form: `(word >> 8) & 0xFF0000`, `word & 0xFF0000`
- a 0/1 result in `v0` set to zero before the tests (`move v0,zero` at the top, temporaries in `v1`/`a0`-`t0`) and the last test's flag computed straight into `v0`, where the draft's `result` local lands in another register → write the tests as one condition and return constants: `if (a && b) return 1; return 0;`; each `return` sets `v0` itself (8 register pins, battle/15 range tests, game/00 height probes, start/08)
- a store at an if/else join kept before the next statement's loads or call setup (`sw` then `addiu a0,sp,16`), where the draft lets them float into the join block above it → write the store in both arms: sched1 then sees an arm-end store and a join with nothing to move, and the cross-jump pass merges the two stores into retail's single one (14 barriers: scena15, battle/15, magic064, shisu)
- values read again after an `if (c) v = a + 1;` join (the self pointer, the direction byte), where the draft's cse carries them across the join → invert the test so the copy is the then-arm, `if (!c) v = a; else v = a + 1;`: jump1 turns an else-arm register copy into `v = a; if (c) ...` and cse then skips the label; with the copy first the join stays and cse stops at it (game/00 Party_GetWalkTypeWide)
- the same block copy at the end of both arms in block-local registers (source in `v0`, destination reusing `a2`), with the byte stores before it left unmerged → write the copy in each arm: jump2 cross-jumps the two copies into retail's one, and the stores before them stay per arm (battle/15 Battle_CanTarget's 32-byte stats copy)
- a byte loaded above a joined style store, with the window base still in a register from before the branch → set the default style before the branch and read the byte in both arms, then store the style once after the join. CSE keeps the window base and cross-jumping merges the two loads (start/08 `func_801D759C`)
- one case's test exits by `bne` into another case's identical test, where the draft exits to the end → drop the `else` so the case ends with the same statement as the other case and the two tails cross-jump
- two cases that end in the same variable clears and `j` to the shared reset tail, each with its own inline stores, where the draft jumps one case into the other's stores → write each case's ending in full (the clears, `Game_ClearScriptActive()`, the step stores) instead of `goto` to the shared label: each tail then cross-jumps only against the label's fall-through, which differs in its last store (Scene_RhapalaDockPart1BeginAtStep10, scena01)
- a scene switch whose table points several cases at one body, and counter bumps that `j` to one shared `sb` step, `addiu`, `sb` counter tail → stack those case labels on one body; write each case's own ending in place (`step = N;` then `g_ScriptVars[0]++;`, or `step++`) with no shared label, so cross-jumping builds the tails; write the reset as `state_04 = 0;` then `step = 0;` when retail clears `state_04` first (scena14 func_801F9834)
- a `lui` constant added after `sll 16` and rebuilt after each call (`sll v0,v0,16; lui v1,0x100; addu`), where the draft holds it in a saved register → write the sum inside the shift, `TO_COORD(f() + 0x100)`: the constant splits out after the pass that shares constants
- an index multiply formed well before the indexed loads that use it (`lui at; addu at,at,t2; lw` much later), where the draft forms it at the first load or reads through a base register → an unused pointer at that point, `actor = &g_Table[i];`, with the reads written `g_Table[i].member`: the address is dropped and its index is kept for the reads
- a table offset (`sll v1,s3,2`) formed before two nested scans, copied to a saved register only for the inner scan (`move s2,v1`) and formed again at the bottom of the outer one, where the draft keeps one saved register or hoists it twice → `if` + `do`-`while` scans with the offset in a local set before the outer scan and again after its step (`x++; rect = i * 4;`), and a second local set inside the inner `if` (`scan = rect;`) for the inner condition
- a record's base hoisted before a loop (`lui`/`addiu s2`, then `lw 8(s2)`) while stores before the loop use `lui at`; a draft with a pointer local set before the loop builds the earlier store address from it → read the global's members directly in the loop, with no pointer local: each constant address starts in its own register, cse derives the later ones from the first in the block, and the loop pass hoists that base out of reach of the second cse pass
- the loop setup (`move s4,zero`, hoisted constants) after the stores that precede the loop, where the draft floats it above them → first look for an `if`/`else` before the loop whose arms can each end with that store (next row); else `FAKE_ORDER_FENCE()` before the `for`: a loop note is a scheduler barrier; a task register that survives an `if`/`else` join before it is a pointer local
- two arms that store through different registers (`sw v0,8(at)` / `sw v1,8(at)`), then one shared load and store after the join; a draft with the shared store after the `if`/`else` swaps the arm registers or merges the arm stores → write the shared statement at the end of both arms (`words[2] = x * 4; words[3] = x;` / `words[2] = x * 6; words[3] = x;`): the arms merge only after allocation, so each product is local to its arm, written plainly, and the loop setup stays after the merged tail
- an `lh` into `v1` copied to a saved register before a loop (`lh v1,54(v0)`, `move s4,v1`), and a second saved copy of the other coordinate (`move s7,s5`), where the draft loads straight into the saved register → `s32` locals for the coordinates and an `(s16)` cast at each use (`Area_HeightSet((s16)x, (s16)(i + y), 0)`): the loop pass hoists each sign extension and combine turns it into the copy; `s16` locals give one register each
- the copy of the second argument (`move s3,a1`) in the middle of the first block, just before another value takes `a1`, where the draft sinks the copy to the first call → the parameter is reused: copy it to a local first, then assign the new value to the parameter (`layer = row; ...; row = index - 0x80;`); the scheduler must keep the copy above the reassignment, and the new value is allocated to the argument register
- `x + 2` formed in a second saved register and copied back (`addiu s1,s4,2`, `move s4,s1`), the second register later stepped on its own (`addiu s1,s1,126`) → `x += 2; right = x;` with `x` a `u16` parameter and `right` a `u16` local, then `right + width - 1` at its use
- constant addresses kept in saved registers across several calls, where the draft uses one saved register more (or a wider frame) and gives the constants other registers → write each block's stores in member order, not in retail's scheduled order: the allocator ranks a constant by its live length counted before scheduling, from the statement that first uses it to the one that last does; the scheduler then produces retail's order by itself
- one walking register for a row loop, pointing at the row's last written member with negative displacements (`ori a0,a0,0x481b`, `sb a3,-3(a0)`), where a per-row pointer local leaves a second walking register → index the typed array in every store (`g_Rows[i].active = 1;`) with an `s32` counter tested as `(u16)i < n`; plain literals for the stored constants
- a spilled argument reloaded (`lw t1,24(sp)`) between two primitive stores, every other store order tried in vain → the reload lands right before the first use and loads keep their place against earlier stores: write the corners as `setXY4`/`setUV4` (or the store order that puts the reload's first user where retail reloads)
- a read-modify-write member loaded right after its first store into its own register (`a2`, `a3`) and stored back late → `prim->y2--;` as a statement, not `prim->y2 -= 1;`
- `x - 2` in a second register while `x` stays live, where the draft reuses the register → store the `x - 2` corner before the last `x` corner, so `x` is still live when `x - 2` is made
- a call result negated in `v0` and moved to `a0` (`negu v0,v0` ... `sra a0,v0,0x10`) where retail negates straight into `a0`, after two arms that call one function → assign each arm's result to one `s16` local and make the call once after the `if`/`else`
- an argument copy (`move a0,s1`) after the arithmetic on a call result, where retail has it right after the call → write the bound as an assignment inside the store expression (`- (lower = offset - 0x40) + 8`, `+ (upper = offset + 0x40)`) instead of a statement between the calls
- a pointer that gets the register after a block copy's temporaries (`a3` behind `v1`, `a0`-`a2`) where the draft gives it the first free one → retail's pointer lives in more than one block: assign the same local before the loop too (here the record passed to the rebuild call)
- a table offset added after the `- 0x80` bias (`addiu v1,v1,-128` then `addu v0,v0,v1`) where retail adds the biased cell to the table byte → keep the cell sum first and the bias next: `((pos + offset) - 0x80 + table) * 128`; `table - 0x80 + (pos + offset)` and the grouped forms reorder it
- `u16` copies of `s32` parameters (`left = x`) that a narrower prototype seems to explain → measured on `Menu_DrawHeaderBar`: `s16` or `u16` for x, y, width and height each add 0x10-0x20 bytes of entry extensions; the `u16` locals stay
- the loop preheader computes the hoisted invariants (scratchpad addresses, a constant `1`) before the starting values of the counters it steps, where the draft sets the counters first → write each stepped value from the loop counter (`i * 18`, `(i - 1) * 18`) and each constant as a literal: strength reduction places its starting value after the hoisted invariants
- two invariants of an inner loop hoisted to its preheader in the other order (retail `sltu t5,v1,t8` before the row address, the draft after), and the outer preheader's two values swapped with them → assign both as locals at the top of the inner loop body in retail's order, `has_member = row < count; table = g_FormationCells + row * 3;`: the loop pass hoists in scan order; then a sum of a `u32` and a `u8` local puts the narrowed one second, so give both `u8`
- a loop-invariant address or constant in a saved register (`lui s7; addiu s7`) that retail forms at each use inside the loop, or the reverse → `tools/rtl_dump.sh <file> L <func>` prints `N real insns` and what moved. A one-use value moves while the threshold (58; 29 with a call in the loop; 3 less per move) is at least N. Change N by an instruction combine deletes later: a wide local narrowed at its use (`w = *width; if (x >= (u8)w)`) adds one; a stepped value written as `x + i * 48` adds its multiply
- the counter kept beside a register stepped by an invariant (`addu s2,s2,s8`) and `j * 8` rebuilt from a spilled value each pass, where the draft reduces `z - j * 8` into a decremented register → derive the stepped value from the counter, `j = i * steps;` at the loop top, not `j += steps`: the product is reduced to the stepped register, and a constant multiple of it is no longer an induction value (area103 func_801F5174)
- the counter kept and `i << 6` rebuilt in each half of a loop with calls, where the draft turns both shifts into one angle stepped by 64 → an `angle = i << 6;` local assigned in each half: a value set twice is not an induction value, so the counter stays and each shift is formed in place (magic114 func_801F0FBC)
- a record member or array element re-read every pass while a global scalar is held in a register, or the reverse → the loop pass hoists a global scalar past array and member stores (`g_Out[i]`, `p[i]`, `p->a`) and a member or element only from a loop with no store; a plain `*p` store or any call reloads both (loop-pass-1127 table)
- `lw sym+4(reg)` with the counter gone and the test against `n << 3`, or the counter kept beside a byte offset stepped by the stride → the counter goes only for a power-of-two element size and an `s32`/`u32` counter used only as the index; a stride of 3, 6, 12 or 36, a second use of `i`, or a bound re-read after a call keeps it; a `u8` or `s16` counter stops the reduction
- `lbu`, `sll 24`, `sra 24` for a signed byte factor in a product stored to a halfword, where the draft loads it with `lb` → make the product narrow: `(s8)table[half] * (s16)actor->screen_y` with `s16` locals in the sum; with `s32` operands combine folds the extension into `lb` (area148 func_801F37B8)
- scratch vector stores `lui at; addu at,at,v1; sh 20(at)` with the offset stepped by 8, where the draft stores through a stepped pointer (`sh v0,0(a1)`) → store each member, `g_ScratchPadVectors[j].vx = ...;`, not `setVector(&g_ScratchPadVectors[j], ...)` or `SPAD(0)->vectors[j]`: the element's address as a value is a pointer the loop pass reduces (area106 func_801F31DC)
- a table read in a loop through byte arrays and a hand-stepped row (`row += 3`), where retail keeps the counter beside the stride-3 offset and stores each vector member before the next table load → declare the table with its real shape and index it, `D_801F3F34[i][j][0]` or `D_801F4F14[part].cells[i][0]`: one symbol and its element math give the counter, offsets and store order (area106 func_801F31DC, area173 Area_MyriaStationDoorDrawPart)
- a local array's element address rebuilt each turn (`addiu v0,sp,24`, `addu s1,v0,s2`) and a second copy of an argument stepped by a constant (`move s0,a0`, `addiu s0,s0,48`), where the draft walks a pointer through the array → write the stepped value as the product (`x + i * 48`), with `s16` locals for the narrowed arguments: the product's instructions put the loop over the threshold, the array base stays inside it, so the element address is no induction variable; the product itself is reduced to the stepped register
- a parameter copied to a caller-saved register and from there to a saved one just before the first call (`move v1,a2` ... `move s3,v1`) → the first call reads the parameter and everything after it reads a local copy (`top = y;` at the top, `(u16)(y + 3)` in the first call, `top` afterwards); a table read through a pointer local set before that call is indexed directly instead (`D_801DB038[row]`)
- the same pointer in different registers in two blocks (`a0` after the first allocation, `v0` in the loop), or a `move a2,v0` before a record copy → declare the pointer inside each block that uses it: one function-level local is one register for every block, and it is allocated after the block's own values
- a global read, changed and stored with its own `lui` at every access, where the draft builds one address (`lui`/`addiu`) and uses `0(reg)`, or the reverse → the first is a scalar variable, the second a member of a record or an array element: a read-modify-write of `g_Record.member` or `table[0]` shares one address register, a scalar never does. Spell the address the way retail uses it (the scalar symbol at that address, or the member), not a pointer local or a `volatile` cast (`commu05` `func_801D0D4C`)
- a global loaded again after an `if` whose body only stores to another global, where the draft keeps the first load → the store in the body is a member store (a record, a union or an array element): after a skipped block a member store drops every remembered memory value, a scalar store drops only its own. Store through the record, `((ScriptVarsRecord*)g_ScriptVars)->word = 0` (`scena03` `Scene_ModeEnterArea`)
- a value loaded again in an `else` arm or after a test where the draft reuses its register, and the draft compiled with `-fno-cse-follow-jumps -fno-cse-skip-blocks` comes within a few rows of retail → the label has more than one jump into it in retail: write one condition, `if (a && b) { } else { }`, or nest the later `if` inside the earlier one. A value is carried across a jump only into a label that nothing else reaches (`area140` `func_801F3E30`). The flags are a probe for a one-off `tools/cc.py` compile, never a build setting
- `addiu v0,a0,-21` before each table compare after a `cell_x == 22` test (`lb v1`, `bne v1,v0`), where the draft folds the difference to a constant and compares against the register that holds it (`bne v0,a3`) → write the compare as the source has it, `cell_x - delta[dir][0] == 21`: written `delta[dir][0] == cell_x - 21`, cse takes `cell_x == 22` from the jump it follows, folds `cell_x - 21` to 1 and reuses the register of an earlier compare with 1 (area111 func_801F4140)
- a member read through a pointer or the SELF macro loaded again right after its store or an earlier load, where the draft reuses the register → cse forgets a value at a varying address at the next store of any kind, even to a scalar global; a scalar or the task pointer word survives word and halfword member stores, not a byte or `*p` store or a call. Put retail's storing statement between the two accesses before any `FAKE_VOLATILE`
- an `andi 0xffff` or `sll`/`sra 16` on a stored sum where the draft loads the halfword again (`lhu`), or the reverse → a narrowing store remembers the wide register for every read width and sign, so the reuse needs no statement that stores between: move the read above the next store; a reload needs one (row above)
- a value loaded again at the join of a clamp, where the draft's conditional expression reuses it, or the reverse → `if (x > k) { x = k; }` reloads `x` at its join; `x = x > k ? k : x;` keeps the register and stores once
- a global word re-read every pass of a loop through an address hoisted before it (`la a2`, `lw v0,0(a2)`), where the draft loads the word once → the pointer to it is not `const`: a load through `const T*` is unchanging and passes every store, so the loop pass hoists the value; a plain `T*` keeps the load in the loop (start/08 `func_801EAF98`)
- a retry loop whose label is one store (`sh v0,144(a3)`) both the first value and the decrement jump to, the member loaded again right after it → store the first value before the label and the decrement at the bottom, read the member after the label: the two stores cross-jump into one at the label, and the label's two entries make cse load the member again (`Fishing_SpawnFish`)
- each arm of an `if`/`else if` sets its own call arguments (`move a0,s0; li a1,1`) before a shared tail it jumps into → write the whole tail in each arm (`setRGB0(...); SetSemiTrans(p, 0); Area_CellAddPrim(...);`): cross-jumping merges the identical end and leaves the differing argument set-up in each arm
- a value set in both arms of an `if` takes a later register than a pointer loaded before the branch (`a0`/`a1` swapped in the arms) → one local per arm (`edge_x` in one, `edge_y` in the other): each stays inside its block, so local allocation gives it the first free register before global allocation places the pointer
- an absolute difference kept with its `sll`/`sra` to `s16` so the returns share one `sra` tail, where `if (d < 0) d = -d` drops the extension → the SDK `ABS(d)` macro: its conditional leaves the sign bits unknown, so the conversion stays and the tails cross-jump
- an `or` of a shifted byte, a constant and a sum built in another operand order (`lui` joined with the wrong term) → try each order of the three terms with `tools/try_variants.py`; `(dir << 21) | WORD | (x + i)` matched where the grouped forms did not
- a `u8` parameter whose entry copy and byte variable sit in swapped `t` registers (`t8` for the `& 1` test, `t7` for the `& 0xFF` one) → widen the parameter once into a `u32` local before the test (`turn = mode;`): the byte variable keeps one use and ranks below the entry copy
- `lhu` or `lbu` and an `andi` on a global, or a `LOHU()`/`LOBU()` view that removes the `andi` and then keeps one address register for every read → a shared header declares the global `volatile`. Make the shared declaration plain and read the global directly; the one unit whose bytes need the volatile read defines the header's opt-in macro before its first include (`FAKE_DECL_GAME_AREA_ID_VOLATILE`) (`g_GameAreaId`, `g_GameLastCellType`)
- a value of the outer counter stepped in one saved register and copied to another before the inner loop (`move s4,s6` ... `addiu s6,s6,512`), with the inner counter cleared before the copy, where a local for it gives one register → no local: write the expression at each use inside the inner loop (`rsin(j * 0x200 - 0x100)`, `rcos(j * 0x200 - 0x100)`). The inner loop's pass moves it to the preheader as a compiler temporary, and the outer pass reduces a temporary to a stepped register plus a copy; a named local costs the copy and is folded or left unreduced
- error arms that each load their own constant (`li v0,45; j L`) before one shared store and call, where the draft merges the arms or keeps one constant per label → write each arm in full (`D = 0x2D; SND_SEPlay(se);`): cross-jumping folds each tail into the block that falls into the next label and keeps each arm's constant; a shared label or message local merges them
- a branch delay slot filled from the fall-through where the draft copies the target's first `li` into it and branches one instruction later → order the target block so it starts with a global load (a `lui`+`lbu` pair cannot fill a slot): try the statement orders of the block
- a `bnez` whose delay slot holds the first instruction of its target (`li v0,3`) and that branches one past it, where the draft fills the slot from the fall-through (`sll a1,s2,16`) → test the call result as an `s16` local, `height = f(); if (... height >= 0x41)`: with `probe = f() << 16;` and `(probe >> 16) >= 0x41`, reorg fills the slot from the fall-through instead (game/00 Party_GetWalkTypeSingle)
- `x - (n * 4 - 70)` kept as an `addiu -70` and a `subu`, where the draft folds it to `(x + 70) - n * 4` → the inner term in a local first: `shift = n * 4 - 70; f(x - shift);`
- a table byte read `lbu`, then `sll`/`sra` 24 around the next loads, where the draft folds the load and the cast into `lb` → cast the other operand of the multiply to its width (`(s16)task->screen_y * factor`); a `volatile` read splits them too but is not source
- a source index stepped beside the loop counter, its address rebuilt (`sll`, `addu`) at each read, where the draft walks a pointer → index from the counter, `src[cell + j]`: the reduced value is the index; pointer bases assigned inside the loop move after its guard
- `lui at; addu at,at,a1; lhu %lo(T)(at)` with `a1` stepped by a record size, or a table read absolute at `%lo(T+k)` per field, where the draft hoists one base register per field → declare the table as records in the image's header (`Vec3S16 T[3][4]`) and read `T[i][j].x`: the symbol folds into each read; one symbol per field, or `T[i * 3 + k]`, gets a hoisted base each (area085 Area_GarrFightBlinkStart)
- a word store at `lui at` plus an index sum whose terms are formed apart (`sll a3,s1,2` hoisted before the inner loop), where the draft keeps the table base in a register or reloads the task pointer each pass → store through a member of a record cast from the constant address, `((AreaCellCorners*)((MAP_BUNDLE_BASE + 0x30) + (y * w << 2) + (x << 2)))->word = v`: the constant folds into the store, the shifts keep the terms apart, and a member store does not alias the fixed scalar reads (area112 func_801F2EA8)
- a scratch array's address built in `v0` and copied (`move s5,v0`), where the draft loads it straight into the saved register → read the array itself (`D_1F800034[0]`) with no pointer local: the loop pass hoists the address and copies it
- `p + (r * 3 - 0x4000)` computed as `r * 3`, `addiu -0x4000`, then `+ p`, where the draft folds the constant into `p` first → cast the inner term to the field width, `p + (s16)(r * 3 - 0x4000)`: the cast keeps the constant with its term; swapping the operands alone is not enough
- three colour channels lowered by 0x10 together (`addiu` on each before the first test), then clamped into a temporary, where the draft tests each right after its subtraction → subtract all three first, then clamp each as a ternary, `c = (c < 0) ? 0 : ((c < 0x100) ? c : 0xFF);`; the `if`/`else if` form branches the other way
- a parameter copied to a second saved register before a branch, the branch still using the parameter, where the draft's branch uses the copy (cse after loop picks the copy) → reuse the parameter for a later value (`y = (s16)(panel_y + 3);`) so it outlives the copy; an index used as `andi` at each use is a `u8` local
- corner and colour stores whose order differs between primitives of one function, a helper or macro fixing one order → rewrite from the assembly: each scratchpad access a direct `g_ScratchPad.cells.halves[n]`, one nested expression for the swing, corner and colour stores written member by member in each primitive's retail order, `timer == i` not `i == timer`
- a `for (;;)` walk whose first step and test are copied to the loop end (a second `sltiu`/`bnez` at the latch) where retail's latch is a plain `j` to the loop head → leave the loop with `goto done;` to a label after it, not `break`: `expand_end_loop` rolls a leading test to the latch only when it jumps to the loop's own end label. The loop pass still runs, so an always-run first load moves out and a later one stays
- a sum tested and then copied to its variable in the branch delay slot (`addu v1,t0,v0`, `andi v0,v1,0xff`, `sltiu`, `beqz`, `move t0,v1`), where the draft copies first and tests the variable → step inside the test: `if ((u8)(x += step[facing]) >= 7)`. The test reads the sum and the copy to `x` follows it; `x += ...; if ((u8)x >= 7)` tests the copy
- a table read at `lui at` per use where the draft loads the table symbol into a saved register once (`D[dir * 2]` read again after later `D[turn * 2]` reads), with a spill slot the retail frame lacks → index with a shift, `D_80181B00[dir << 1]`: the scaled index is one legitimate sum, so cse has no symbol register to carry to the later reads (game/00 `Area_TestCellCodeAheadSingle`)
- a counter zeroed after the first call (`move s0,zero`) that still takes a saved register though it lives across no call, and the frame saves one register more than the draft → zero it before the call, as the first statement: the first scheduling pass sinks the zero below the call, but the value was counted as crossing it
- a table load in a loop as one `lui at; addu at,at,a1; lbu v0,D(at)` where the draft moves `D + index` out into a register (`addu a3,v0,v1` before the loop, `lbu v0,0(a3)` inside) → keep the scaled index in the local (`facing = (direction & 7) * 2;`, then `D[facing]`): the address is one legitimate sum from the start, and `D[facing * 2]` expands to a symbol register the loop pass moves
- a constant stored in a loop with a call (`li v0,1` before six `sb`) that the draft moves to one more saved register, the loop one instruction under the threshold (`102 real insns`, `17 * 6`) → a statement the body runs and nothing reads counts at the loop pass, and flow deletes it later: `prim++` after the add of a primitive the next turn loads again from the cursor adds one. `otz = RotTransPers4(...)` does not: cse deletes a value nothing reads before the loop pass
- one saved register counts every loop of a function (`move s4,zero` before each) with the first bound in `s0`, where the draft gives each loop a counter → one `u8 i` for all the loops: its uses add up and its life covers them, so it leaves the low registers to the bounds and the inner counters
- a raw copy of `i + 1` into a second saved register before an inner loop (`addiu s1,s4,1` for a call, `move s2,s1`, then `andi a2,s2,0xff` each turn) → write `i + 1` at both uses, the inner one `(u8)(i + 1)` for an `s32` parameter: the loop pass moves the byte add out and cse turns it into a copy of the first. A `next` local for both merges the two registers
- `move s6,s1` copies a value two calls share into one more saved register and the frame grows, where retail offsets one register (`addiu a0,s2,26`, `addiu a0,s2,34`) → the value is no local: write its expression (`(i % 4) * 0x34`, a macro) at each use and cse shares one register
- a global's address loaded again after a loop (`lui s2; addiu s2`) though the code before it held it in `v0`, and an address formed from another after a call (`addiu s0,s0,-1616`) → cse relates addresses only inside one extended block: name the global's members before and inside the loop, assign the `work`, record and row pointers after it, and write `(u8*)&g_Global` again after the call that took its member
- the starting values of two stepped registers set after the hoisted addresses in the preheader (`li s4`, `li s3` last), in a long loop with calls where `i * 0x100 - 0x2740` written at its store stays a shift and an add each turn → set each value from the counter in a local at the loop top (`top = i * 0x100 - 0x2740;`) and store the local later: a derived value is reduced when `threshold * benefit * lifetime` reaches the loop size, and its lifetime runs from the set to the last use (func_801F3CA8, area135)
- the entry test of a second loop skipped outright (`blez v0` to after both loops) and the count's address copied before the first loop (`move t1,v1`), where a pointer local to the count gives a jump into the second test → read the count as its record member at every use (`g_UIPanelTasks[n].unk_0A`), no pointer local: the two entry tests are then the same expression and the jump is threaded past the second (Menu_OpenPartyChange)
- a value set in both arms of an `if` and copied at the join (`move v1,v0`) before its test, where the draft masks it (`andi v1,v0,0xff`) or ties the copy away, and a loop one instruction short of keeping a load inside → an inline getter with a `return` in each arm and a narrow return type, tested directly: `static inline s8 Cell(s8 x, s8 y)`, `if (Cell(x, y) == 0xF)`. An `s32` set in the arms and copied to a `u8` local at the join keeps the copy only while the local is read in a later block too (func_801F3BC0, area111)
- the prologue stores the step constants of three counters (`li 16`, `li 1`, `li 64`) after the hoisted addresses; the draft stores them first → the counters as expressions of the loop index, `(ring + 1) * 16`: induction values are set up after the loop invariants. A counter stepped by 2 set in the `for` init (`i = 1, k = 1`) spills like retail
- two angles stepped by `0x100` in two saved registers, the loop test on one, and a register swap left after every declaration order → one counter, the angles as its expressions `(ring + 4) * 0x100` and `(ring + 5) * 0x100`: the reduced induction values count fewer uses and shorter lives than named locals
- `lui at` stores for `vy` and `vz` of a vector copy where retail stores through the base register (`sh v1,2(s2)`) → three member assignments, `v[0].vx = v[1].vx;` and so on: `setVector(&v[0], ...)` makes only `vx` relative to the hoisted base
- one sum stored at two corners in corner order (`sh v1,8(s1)` then `sh v1,24(s1)` between the other members), where the draft chains `q[3].vx = q[1].vx = x + w;` → each corner's members in order, the sum written again at each corner (`q[1].vx = x + w;` ... `q[3].vx = x + w;`): CSE keeps one register (area167 func_801F39BC)
- `sra` `srl 31` `addu` `sra 1` then `negu` on a sampled height, where the draft negates inside the division (`-((s16)h / 2)`) → halve and negate in two statements (`z = (s16)h / 2; z = -z;`): the separate negation keeps the halving before the call arguments (area103 func_801F53F0)
- one test of `i == 0` per corner (`bnez s1` repeated, one jump threaded twice), where the draft groups the corners under one `if` → a ternary per corner member (`v[2].vy = (i == 0) ? y + span : y;`); each select keeps its own test and the loop invariants spill as retail's (area120 Area_GaistDrawPulse)
- a `divu` of two masked values (`andi v1,s4,0xffff`, `andi a1,s1,0xffff`), its quotient copied (`move v1,a0`) for the test and the glyph while the `mult` uses the quotient; the prologue copies `a0` first → an `s32` parameter masked at each use (`value & HALF_MASK`) where a `u16` one copies last; a `u16` digit from the masked quotient, and the quotient written again in `value -= (value & HALF_MASK) / (scale & HALF_MASK) * scale`
- a table index loaded straight into the saved register that then takes the product (`lbu s0,rate(at)`, `lb v0,table(s0)`, `mflo s0`) → one local for both: `value = rate; value = table[value] * scale;`. A separate index local takes a scratch register
- one value stored to two primitives (`sh v0,8(s0)` then `sh v0,8(s1)`), the second primitive first in the draft → a chained assignment, `shadow->x0 = quad->x0 = v;`: the inner store is emitted first
- a rectangle's width and height stored from one register after the value was reloaded for each earlier member → `move.h = move.w = d;` after the `x` and `y` stores; `setRECT` evaluates `w` and `h` apart and reloads
- an index masked and scaled in one register (`andi a2,a2,0xf`, `sll a2,a2,0x3`) where the draft masks into `v0` first → write `(j + 1) & 0xF` in each subscript instead of a local: the shared value then dies at the shift and keeps its register
- the second of two projected positions summed in a branch delay slot (`addu a1,v1,a1`), both products formed before the first test, where the draft forms the second after it → sum both positions into locals before the `&&` test (`ahead_x = pos.x + dx * n; ahead_y = ...;`), not inside the compares: an operand written in the test is formed after the branch
- a row offset stepped after its first use (`addiu s0,s0,16` in a `jal` delay slot) while the same block passes it as a constant (`li a1,44`), where the draft folds the step into `li s0,60` → draw the row in both arms, `if (n == 1) { Draw(y, Text(A)); } else { Draw(y, Text(B)); }`, then `y += 0x10;`: the join after the arms starts a new cse block, so the step is not folded, and cross-jumping merges the arms; a `?:` argument folds it (Battle_DrawLevelUpRows, batl_end)
- a pointer's address set between a call and the copy of its result (`jal`, `lui s0; addiu s0`, `move v1,v0`) in a saved register, though it is read once and crosses no call; the draft sets it before the call or in `a2` → its own local, assigned before that call (`panel = &g_UIPanelTasks[17];` between the two calls): it counts as crossing the call and takes the saved register, and the scheduling passes sink the set below the call, ahead of the result copy (Battle_SelectEquipChoice)
- a run of flag stores to panel records that no statement order of the header's scalar globals gives (two `sb v1` swapped), or a cursor stepped through a pointer local → the globals are members of one record array: write `g_UIPanelTasks[18].state = 1;` and the rest in retail's order, the first store of a shared constant first, and `g_UIPanelTasks[18].unk_0A--;` for the step; plain member stores keep their order where `volatile` scalars do not (Battle_SelectEquipItem)
- an offset built in each arm of an `if` and added after the join in `v0` (`addu v0,v0,v1` before the store), where the draft's one local for both arms lands in `a1` and pushes a `mfhi` to `a2` → give each arm its own block-scope local, `{ s32 offset = (RANDOM_MOD(6) << 16) + C; x = base + offset; }`: each pseudo stays in its block, so local allocation gives `v0` and cross-jumping merges the arms' tails (func_801EF134, magic057)
- a branch's address sum takes the actor's dead register where retail reuses the column's (`addu a1,v0,v1` against `addu v1,v1,v0`), the local it is written to also being written again in a later section → the local's two lives are one multi-block pseudo, so global allocation places it by the later section's conflicts; give each use its own single-block local and consume the column term first: local allocation coalesces the sum into the dying column's register (func_801F3318)
- failure paths that branch to one `move v0,zero` at the end and a `return 1` that jumps over it (`li v0,1; j epilogue`), where the draft's `if (n == 0) return 0; return 1;` if-converts to `sltu v0,zero,v0` → an `if`/`else if` chain whose success arms `return 1` and whose failures fall out of the chain to one final `return 0`; `if ((u8)count != 0) return 1;` inside the first arm keeps the branch (Battle_RollDeathTouch, battle/15)
- `lbu` then `sll`/`sra` 24 on a byte term of a sum (`(s8)mod`), where the draft loads it with `lb` → the sum is 16 bits: an `s16` local or member takes it (`s16 delta; delta = delta + hp + (s8)mod;`, `t->m = (t->m + (s8)p[1]) << 8;`). GCC narrows the addition and extends the byte in a register; an `s32` local or a product folds the cast into `lb`
- `lb` where the draft loads `lbu` and extends with `sll`/`sra` 24 before a halfword store → the reverse: the sum goes through an `s32` local before the 16-bit store, so the addition stays 32 bits and `(s8)` folds into the load
- a halfword sum built in a temporary and copied back (`addiu v1,s1,21`, `addiu v0,v0,-1`, `sll 3`, `addu v1,v1,v0`, `move s1,v1` in a delay slot), where the draft updates `s1` in place or folds the constants to `addiu v0,v0,13` → an `s16` local (`s16 y`), so each narrowing assignment makes a new value and a copy, and the sum as two statements, `y = y + 0x15; y = y + (n - 1) * 8;`: one expression folds `+ 0x15` and `- 8` into `+ 13` (battle/15 Battle_PlaceEnemyPanels)
- `lhu`, `sll 16`, `sra 24` on a halfword member added into another halfword, where the draft loads the high byte with `lb` → the member is `s16` and the source shifts it: `track->sample[0] += track->weight[0] >> 8;`. `(s8)(u16 >> 8)` reads only the high byte
- `lbu` and a later `sll`/`sra` 24 with a store or a branch between the load and the signed use → the byte is read into an 8-bit local before the store and used signed after it: combine cannot move a load past a store or into another block. The same byte used both unsigned and signed also keeps `lbu`
- a count global reloaded in each pass of a loop that stores through a struct pointer, where the draft keeps it in a register → the count is a member of a struct (`D_801F6298.count` beside the row pointer): GCC 2.7 lets a loop store to a struct member pass a plain scalar, so a scalar global is moved out of the loop
- a panel's open byte stored after the load that follows it (a scalar alias of a record member sinks below the next load), or an address kept in a register for one store where retail stores absolute → the store as a member of the same record as its neighbours (`g_UIPanelTasks[20].active`, not `D_80148600`); a pointer to the slot before typed as the record (`frame[1].active`) where cse must not reuse the first address (start/08 Menu_UpdatePartyChange)
- a stack argument stored first in a block that both arms of an `if` jump into (`sw v0,16(sp)` before the register arguments), where the draft's one call after the join stores it in the `jal` slot → one call in each arm with its own last argument; cross-jumping merges the tails from the stack store on. An offset into a block as `offset = n * 5; names = base + 0xE96; &names[offset]` (commu02/08 func_801D830C)
- each stored vertex member reloaded right after its own store, in source order, where the draft stores the y pair first and hoists the reloads (`y1 = y0 = y`, `y3 = y2 = y0 + 8`) → each member written singly in retail's store order, a copy read from the stored member: `x0`, `x1`, `y0 = y`, `y1 = y`, `x2 = x0 - 4`, `x3 = x1 - 4`, `y2 = y0 + 8`, `y3 = y2` (commu03/06 func_801D1714)
- scratchpad cells read off one saved base register (`la s1,0x1F800008`, then `-8(s1)`, `4(s1)`) beside absolute reads, where the draft pins a pointer local with `FAKE_OPAQUE` → every cell read and store as a `g_ScratchPad.cells` member, no pointer local: cse keeps one symbol+offset base and relates the nearby members to it. A second value that reuses the switch key gets its own local (game/00 func_801B0E44)
- a record store kept above the scratchpad stores that follow by a `volatile` on the member, beside a word-view scratchpad → the scratchpad as `g_ScratchPad.cells.words[n]` members, the plain member store: a struct store does not pass struct accesses (sce10eff, magic099). A function whose cells retail reads absolute beside a base pointer keeps the scalars
- a sum with a parameter as the first operand (`addu a2,s4,a2`: `x + (r * 100 + 100)`), where the draft adds the constant to the parameter first or puts the parameter last, and the parameter's register ranks below the call constants → the inner sum narrowed, `x + (s16)(r * 100 + 100)` (no code where the result is cut to 16 bits; fold then keeps the grouping), and the adjusted parameter as its own local, `panel_x = x - 1`, so each live range ranks as retail's (area170 func_801F31DC)
- one scratchpad cell held in a saved register (`la s0,0x1F800006`) and the others read absolute, each reread after the next store, where the draft needs a fence per store → a pointer local to that cell's member (`shade = &g_ScratchPad.cells.halves[3]`) and every other cell as a member, no `volatile`: the member reads keep their order against the primitive stores (magic069 BMagic_InfluenceDrawCross)
- the held scratch cell's address built first after a call (`lui s1,0x1f80`, `addiu s1,s1,12`), ahead of the frame-counter and `g_Self` loads, where the draft builds it later among the other cell stores → compute the value stored through the cell's pointer local before the other cell stores, `tick = timer * 3;`, and store it at any point after (`*shade = tick;`): `*shade = timer * 3` written among the stores builds the address there too (magic059 func_801EF70C)
- a map-bundle cell read whose `addu` chain adds the `0x80104000` base last (`goff*4 + y*w*2`, `+ x*2`, `+ base`), where a typed index or a local `map` pointer adds it first or sums `y * w + x` before the scale → the grid through the constant pointer, one term per pointer step: `AREA_MAP_GRID_ROW(y)[x]` for `y*w*2` before `x*2`, `*(AREA_MAP_GRID + x + y * width)` for `x*2` first; never `grid[y * w + x]` (Area_CellUpload, Area_CellGet)
- a key-table scan pinned to `a1` with a byte-offset cast and a `volatile` `g_Self` (the world-map key script, 11 area images) → the table typed (`WorldMapKey keys[n]`, split out of its blob), the found path inside `for (i = 0;; i++)` with its own call and `return`; the 0x10000 in a local set before the reload, and `scratch = SELF(Actor); scratch->timer = 8` after the byte store
- a record base kept in a saved register across calls with one store at an offset (`sb v0,252(s1)`), then rebuilt after a later call (`addiu v1,s1,252`, `addiu s1,v1,-252`) → a second pointer stepped from the base for the store and the base copied back from it: `frame = panel + 7; frame->active = 1;` ... `panel = frame; panel -= 7;` (two sets keep the base out of the constant pool; other cells as members or their own symbols) (start/08 func_801D5E90)
- a loop counter step held in the first load delay of a primitive's corner stores, where the draft's step sinks to the last free delay before the loop test → write the macro's stores out, step the counter after the first one and put `FAKE_ORDER_FENCE()` after the step (area098 Area_DeisDrawWall)
- two equal arms (one `lbu`, `slt`, `j`) kept as two copies in retail, where cross-jumping merges the draft's into one → read the arm's operand through `FAKE_VOLATILE` in one arm only; a fence or a bare block does not stop the merge (magic079 func_801EF458)
- a pair of calls shares an add and shift for its second argument, with the first argument copy ahead of both instructions (`move a0,s1`, `addiu s0`, `sll s0`) → keep the unscaled row in a local and write its conversion inside both calls, `Area_HeightSample(x, (row + 0x4000) << 9)`: the first call's argument copy now precedes the conversion, and the second call reuses it (area171 `func_801F3070`)
- an effect slot's stride (`sll/subu/sll`) before the acting battler byte load, then the effects table base, where an array element address keeps its stride and base together → compute the byte offset as `slot * sizeof(g_BattleEffects[0])`, read the battler index, then add the offset to the effects table through a byte pointer. Copy through the typed destination (`BattleWorkImage*`) so the copy uses words (magic067, magic137)
- a row offset `i + 4` formed first (`addiu v0,s1,4`) and then added to the row (`addu a3,a1,v0`) in each of two loop nests, where the draft adds the 4 to the row first (`addiu v0,a1,4`, `addu a3,v0,s1`) → hold the sum in a local declared in each loop's own block, `s32 row = i + 4;`, and write `y + row`: fold regroups `y + (i + 4)` as `(y + 4) + i`. One local at function scope lives across both nests and changes the allocation of the whole tail; a block local lives as briefly as the temporary (area060 func_801F2C90)
- the primitive cursor read once before a loop and stepped by its size at the loop branch (`addiu s0,s0,36` in the delay slot), where a pointer stepped in C (`quads++`) takes one more saved register and a read each pass loses the step → read the cursor into a base before the loop and take the element inside it, `quad = &quads[i];`: the loop pass reduces the element address to the stepped register, and the base needs no register of its own (area060 func_801F2C90)
- `vy` and `vz` of a scratchpad vector stored through their own symbols (`D_1F800016`) and scheduled above the `vx` store through the vector base, where retail keeps the source order → write the three through one symbol, `setVector(&g_ScratchPadVectors[0], x, y, z);`: the output dependence on the first store gives the later ones its sched2 priority. Member stores `v[0].vy = y` are not the same, they share one base register (area119 Area_HugeSlugDrawColumn)
- a constant formed again in the reload register right after a reloaded store (`sh t0,0(s7)`, then `li t0,-128`), where the draft folds it into the expression → hold it in a local set once at entry, `top = -0x80;`, and write `top - step - i * steps * 8`: the loop pass moves it out, it gets no register, and reload forms it at its use (area119 Area_HugeSlugDrawColumn)
- one value stored at several places from a saved register, where retail keeps its product in the saved register below it and leaves the load-delay `nop` the draft fills with the second store → write the expression whole at each store, `tile->r0 = ((scale << 8) - scale) / 128;`, with no local: cse folds the repeats onto the first product and quotient, so the product stays live across the calls and takes the lower register (area189 Area_DesertMapSkyDrawStars)
- stores to `sym+k` written absolute (`lui at`) where retail reaches them from the hoisted base of `sym` (`sh a2,24(s4)`), three instructions more → read `sym[0].field` a second time just before those stores (`ux = g_ScratchPadVectors[0].vx;`): cse gives the bare symbol a register only at its second offset-0 use in the block, writes the later `sym+k` on it, and the loop pass merges it with the hoisted base (area189 func_801F2DE0)
- an element address added index first and kept in the multiply's register (`addu a0,a0,s0`), where `&p[i]` gives `addu s0,s0,v0` and takes the base's saved register → `&p[i]` and `p + i` expand pointer first; the integer sum `i * sizeof(T) + (u32)p` puts the product first and ties the result to it. A sum of two offsets follows its source order the same way: `index * 8 + row * 0x30` (area189 func_801F2DE0)
- a frame 8 bytes larger with no stack access: a table read `T[k * 6]` whose address register combine removes leaves `(insn N (use (reg:SI R)))` in the `c` dump, and the `use` takes a slot → hold the index in its own local before the reads, `facing = k * 6; a = T[facing]; b = T[facing + 3];`. The loop-entry tests of `for` loops leave the same `use`; retail has those too (area189 func_801F2DE0)
- a field read through a pointer, stored at once, and only then the next field read (`lw v0,52(a0)`, `sw`, `lw a2,56(a0)`), where the draft reads both fields first and loads another global in between → write the first store as a member of its record, `g_SaveData.return_point.x = ...`, not the scalar alias `D_80145040`: a store to a scalar at a fixed address cannot alias a read through a pointer, a member store can, so the next read waits behind it (area189 Area_DesertMapExitButton)
- a byte global's count with the loads around it in the wrong order or registers, the instruction count equal → `x++;` and `x += 1;` differ: `++` adds in the byte register, `+= 1` in a word temporary, which moves the byte load in sched1 and changes the lives local-alloc ranks. With equal order and two registers swapped, move one store by one statement: one instruction of life decides a close rank (area189 Area_DesertMapExitButton)
- an indexed byte store uses a symbol-relative address (`sb a2,sym(at)`), where the draft materializes the array base in a register → narrow the doubled byte count at the store, `queue_type[(u16)(count * 2)] = type;`. The first store then uses its symbol-relative address and the second keeps its own index (commu00/00 `func_801EF784`).

A `do`-`while` with a counter and a `goto` are allowed where the bytes need them. `FAKE_REG` is
the last resort after these forms; a pin needs its `FAKE:` note and byte proof, and often goes with
its barrier.

## Permuter

For clean C with the right structure whose difference is mostly register allocation; poor at stack
differences. Import with `tools/permuter_import.py <source.c>`
([toolchain](toolchain.md#permuter)), let it search, and restate the best candidate as clean C89,
keeping only the changes the score needs. A zero score is not proof; the image link is.

The importer takes the first `NON_MATCHING` of the file, so a unit with several drafts feeds it the
wrong function and every search works on a target it was not asked for. Isolate the draft: keep the
file's includes, append one `#ifdef NON_MATCHING` block holding the function, import through a
throwaway source beside the unit, then delete it.

A size difference dominates the score (each shifted instruction counts against the whole tail), so
a run steers allocation only when the draft already has the target's instruction count. Restate the
candidate in the unit and measure with `tools/match.sh`; a lower score that compiles worse is not
progress.

## Polish

Polish is part of every match: an exact function lands only after it reads the way its original
programmer wrote it ([the rule](conventions.md#write-it-as-the-original-programmer-did)). It is the
most human-accurate C that still byte-matches:

- no cast the bytes do not need and no pointer math: real types and fields (`FIELD` at most);
- no `temp_v0` or `var_s1` names; evidence-backed names ([names](naming.md#names)), the lint score
  breaking the last tie;
- `g_Self` and its members, not a `WORK` or `SP_PTR` view; `g_Game.members[i]`, not `D_801461xx`;
- named constants ([values](conventions.md#how-a-value-is-written)); decimal for timers, sizes,
  positions and colours; `sizeof` for sizes;
- `for` with init, condition and step; a `do`-`while` or `goto` where the bytes need one;
- `bin/coddog` before matching a function that may have twins.

Style: [language and formatting](conventions.md#language-and-formatting).

Within one function work in this order: symbols in `config/symbols/<image>.toml`, constants, types
and fields in the headers, control flow, names, comments. Run `check-<image>` after every step and
revert a step that breaks the match instead of compensating with a helper. A missing type or member
is a `needs: type` line ([types](conventions.md#casts-become-member-access)). Stop when the image
check passes and each remaining finding is `kept: <reason>`.

A per-slot column (`u8 D_X[ENTITY_MAX][ACTOR_SIZE]`, `D_X[i * BATTLE_PARTY_STRIDE]`, `(&D_X)[off]`)
becomes `g_Actors[i].member` or `g_Game.members[i].member` unless the function already holds
another base for the same record: `tools/match.sh` then reports a shorter function, because the
member form lets CSE merge the column's `lui` pair with the record's. Keep the column and its
`FAKE:` note in that function and fold every other user.

Across functions, collect every consumer's offsets, widths and strides, then place the type: in the
image header when two or more consumers in one image use it, in `include/<subsystem>/` when proven
across images. A union is only for one offset that holds different proven types.

## Traps

- a split failure with `Duplicate symbol detected` (two names for one address in a target's table) → search `config/symbols/<image>.toml` for `0xADDR`; keep one name, or mark the other `alias = true` (the link still reads it); then `meson compile -C build/meson`
- a clean diff against stale names (`asm/` split before a symbol edit) → `meson compile -C build/meson`; the `.splat.stamp` records the config
- a target looks complete but a function is unlifted (code inside a `T_*`/`bin` subsegment) → split the subsegment at the function offset, re-splat, lift
- a function in a multi-function unit never matches (the byte gate compares the whole subsegment) → split at each `glabel`/`jr $ra` boundary
- a `.rodata` placement fails after declaration (jump-table entries are code addresses) → fix code size first, then declare the placement
- a duplicate looks shared across two overlays (equal addresses in independent images) → resolve against each caller's load base; consolidate only outside the image
- a green score with a wrong symbol (relocations masked) → read `.rel`; search the symbol maps; only the image link proves
- `kept` fails with `N name(s) lost or degraded` after a rename (the old name exists at the base ref; the gate reads commit messages) → add `Renamed: <old> -> <new>` (a rename), `Folded: <record> -> <generic>` (a record folded into a role typedef of the same size and layout) or `Kept-Removed: <name> <reason>` to the commit message
- `names` reports `arg0: an unnamed parameter` on lines the change did not write (the formatter realigns the whole declaration block, so old mechanical parameters count as added lines) → name the parameters in the header while it is open (`task` for a `MenuPanelTask*`)
- `too many arguments` or `number of arguments doesn't match prototype` after completing a `()` shadow (one address has twins with different shapes: Area_ChimeraInitDots takes none in area016 and is called with two in area197, and func_800AF3A0 takes `VECTOR, s16` while magic108 passes five words) → keep `()` for that name, or document the caller's shape beside the prototype

## Known blockers

What already failed or helped, by class of recorded miss. Read the lever before a long try.

- the scheduler orders loads, stores or `volatile` `g_Self` accesses unlike retail → every statement order, a local that shares the load, the `volatile` cell macro, `FIELD`; the `volatile` stores still let the scheduler hoist constant addresses above them ([a near miss](../.agents/skills/decomp/references/match.md))
- a saved register goes to another value (a swapped pair, a pointer, a counter) → `tools/alloc_priority.py` and `tools/rtl_dump.sh` counts, a moved last use, a `u8` or `s16` local, declaration order; the allocator keeps its ranking when uses times life already differ
- no usable draft: the body is long, an m2c lift, or the row was not reached → a draft from the assembly, structure first with `tools/opcode_diff.py`; keep the closest draft ([accept](../.agents/skills/decomp/references/match.md))
- the frame is 8 bytes off with the same instructions → a `Coord x = {value};` local per fixed-point argument of a call; `FAKE_STACK_PADS` when no callee takes a buffer; `tools/rtl_dump.sh` `l` for an `ST_REGS` pseudo; most rows stay "cause unknown"
- a flags read-modify-write that retail loads before the step store → read it into a local first, store `bits & ~1` last
- retail `sll` of a sample result with no `sra` → `TO_COORD(Area_HeightSample(...))`
- a case whose last store has no `j` to the exit and runs into the next case → drop that `break` (`/* fallthrough */`)
- `g_Game.flags` read-modify-write kept in an `addiu` base where retail uses `%lo` twice → the scalar alias `g_GameFlags`
- a `const` table load scheduled above stores that retail keeps it below → a writable cast `((u8*)table)[i]` with a `FAKE:` note
- a local reused by two cases takes a saved register in the one without a call → give that case its own local
- a spawned-row index global reloaded after each byte store but shared by the later word stores → the byte member that ends the run (`layer`) goes after the word members
- a loop over a table walks a pointer and ends on `slt` against the table end → an `s32` index loop to a signed count (`#define` the count); the loop pass turns it into the pointer, and `ARRAY_COUNT` gives `sltu`
- a callee-saved pointer to `g_Self` takes another register where a later shared macro also names it → a fresh local for each reload; one local shared with the macro lives across the call and is allocated apart
- two values in turn (a byte code, then a computed byte) take separate registers in the draft → one `s32` local for both; retail reuses the variable
- `u8` and `s16` parameters masked at each use and copied in parameter order in the prologue → declare the parameters at those widths in the definition and the prototype; an `s32` parameter copies later
- a timer decrement and an offset update loaded timer first, the registers swapped → the offset update first, then `if (--timer != 0)`
- a global byte incremented in one statement, whose load the scheduler hoists over a nearby global read-modify-write → write `x = x + 1`, not `x++`: the plain assignment keeps the load behind the store
- a member decremented in one statement and compared in the next, where the draft reloads the byte after its store → fold it into the test, `if (--member == 0)`: the decrement's result goes straight into the compare
- a dot pointer and a halfword counter in one block whose registers swap in the draft → move the counter's read-modify-write after the block's stores: `n = g_Counter + 1; g_Counter = n;`
- a `u8` local added to two sums puts the column second in both `addu` where retail puts it first → cast it at one use, `text_id += (s16)col`: that use keeps its own extension, combine folds each into its sum and puts the byte first
- retail computes a sum in an argument register and copies it to the saved one; the draft sums into the saved register → the variable is `s16`: write the sum as one `int` expression assigned to it; the narrowing copy is the `move`
- a masked parameter held in `v1` across an `if` inside a loop, where the draft masks again or the loop pass hoists it → one local set from the mask before each use in the loop body: set twice, it stays in the loop and cse carries it over the `if`
- an `s32` local set from a table byte and read only as a loop bound: the saved registers differ from the first block on → declare it at the width retail keeps it (`u16 count`); the narrower pseudo changes the allocation order; script it: retype one local at a time
- a counted tile loop hoists a scratchpad address that retail rebuilds per tile → walk the tile pointer with a label and a signed end comparison. Two measured blocks restore the primitive and tilt registers in `area106`
- a register, schedule or frame difference that looks like another GCC build, flag or ASPSX version → none: 25 GCC builds, 46 flags, 14 maspsx settings and 182 pairs brought no open draft within 3; a flag that frees one helper breaks its image ([chain](toolchain.md#compiler-chain))
- fixed-point arguments shifted in place after being moved to saved registers, with no local coordinate slots → take `Coord` by value and update its integer half in place. Separate union locals keep the moves but reserve extra frame bytes. See `Area_BlockShiftX`.

## Residuals

A parked function records its cause and the prerequisite that resumes it. Missing evidence is not a
cause. A function returns only on new evidence (a header fix, a new approach, a resume condition).

A compiler blocker is the last classification, on negative evidence: source and compiler hashes,
target and range, variants and profiles tried, results, and a resume condition.

A need outside the function is one line: `needs: type <Type>+0xOFF <width> (<n> sites)`,
`needs: symbol <ADDR>`, `needs: header <path>` or `needs: config <what>`.
