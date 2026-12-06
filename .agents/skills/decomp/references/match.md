# Match one function

Input: `TARGET@0xADDRESS`, for example `emi/world02/area104/14@0x801F4AE4`. This page is the
procedure; [matching](../../../../docs/matching.md) holds the markers, tactics table and labels.

1. **Seed.** `tools/seed.py <TARGET>@<func>` writes `work/<image>/<ADDR>/` (ignored scratch) with
   the assembly (`asm.s`), header context (`ctx.c`), the best m2c draft, the nearest twins and the
   callees and callers. Read `hints.md` first: it names each detected assembly fact and the
   [tactics](../../../../docs/matching.md#tactics-for-gcc-272) row it maps to.

2. **Queue.** Build first (`meson compile -C build/meson`; the worklist reads the built images),
   fetch, and start from current `origin/main` without moving workspace pins.
   `tools/worklist.py --order strategy --measure` surfaces exact drafts before near misses;
   `-n 10` lists the open functions. `bin/coddog match <target> <func>` lists matched bodies close
   to it.

3. **Look.** `git grep -l 'func_<ADDR>' -- src` finds the unit's `.c`: read its `INCLUDE_ASM`
   line, its neighbours and the prototypes in the image header. For an unknown address or offset:
   `tools/symbol.py at <target> 0x<ADDR>`, `member <Type> 0x<OFF>`, `uses <Name>`; for a bare
   number `tools/symbol.py value 0x<NN> --image <target>` names the enum member or macro.
   **Check the draft is this function** before tuning it: size, callees and globals against
   `asm.s`, and every constant. A draft far off (size outside 0.7-1.4, or most rows differ) often
   holds a twin's or neighbour's body; write it again from the assembly.

4. **Draft.** Write the body in the unit's `.c` under `NON_MATCHING`
   ([shape](../../../../docs/matching.md#markers-and-unmatched-bodies)). Write the SDK's own macros,
   never their expansion ([SDK names](../../../../docs/conventions.md)), and
   `getTPage(tp, abr, x, y)` for a `GetGraphType()` pair of page constants (decode both into one
   argument set). Write a macro open only when it changes the bytes, and say so in the attempts row.

5. **Measure.** `tools/match.sh <target> <func>` compiles the unit and compares the function's
   `.text` with retail in about 0.1 s: exit 0 match, 1 a difference (the first differing
   instruction), 2 nothing compared (the message names the next step). `--diff <target>@<func>`
   prints the function side by side, `!` on differing rows; rows are positional, so an inserted
   instruction marks everything after it. After a new `hand/` file, header or marker, run
   `meson setup --reconfigure build/meson` once ([reconfigure](../../../../docs/toolchain.md#reconfigure)).
   A function that reads its unit's `.rodata` (jump table or string) is measured too, but
   `match.sh` does not compare a jump table's contents and passes a switch whose table has no
   `splat.yaml` row: only `BOF3_CC_CACHE=0 meson compile -C build/meson check-<image>` proves it, and
   each jump-table function needs its own unit and `.rodata` row. One that reads the unit's `.data`
   is measured through its `.data` row; its own `.bss`, or the gp, needs the `cc` wrapper
   ([compiler wrapper](../../../../docs/toolchain.md#compiler-wrapper)).

6. **Tactics.** Look the retail shape up in the
   [tactics table](../../../../docs/matching.md#tactics-for-gcc-272). On a miss, label the first hunk
   ([diagnose](../../../../docs/matching.md#diagnose)) and fix it by label. Helpers come after pure C
   fails, benign before harmful, each with its `FAKE:` note
   ([helpers](../../../../docs/matching.md#fake-match-helpers)). A near match goes to the
   [permuter](../../../../docs/matching.md#permuter), which rarely closes a register or order
   difference. `__builtin_memcpy` is not 1997 source: write a constant copy into a local as
   `memcpy(dst, src, size)`. A `FAKE_REG` is not source either: measure the plain, `register`,
   width, declaration-order and inlined forms before keeping one.

   A near miss (the same instructions, other registers or order) is a question about one compiler
   pass: name the pass, then change what that pass reads; do not permute spellings. Ask the
   compiler before guessing:
   - `tools/rtl_dump.sh <file.c> [letters] [function]` prints GCC's dumps (`l` local, `g` global
     allocation, `L` loop, `S` schedule, `c` combine, `s` cse, `j` jump). `.lreg` lists each
     pseudo with its uses and hard register; `.greg` the allocation order, conflicts and spills;
     `L` what the loop pass moved out and why.
   - `tools/alloc_priority.py <file.c> <func>` ranks the values that live across a call by
     allocator priority.
   - `tools/opcode_diff.py <target>@0x<ADDR>` first for a large function: fix the structural
     hunks top-down before reading any register.
   - `tools/match_context.sh <target>@0x<ADDR>` prints the assembly, recorded attempts and C file.
   - Choose one hypothesis and write its alternatives as complete bodies:
     `tools/try_variants.py --group-code <target>@<ADDR> <file.c> variants.py -j 4 --output work/winner.c`
     counts identical `.text` once; `--combine` compiles one complete body per hypothesis together
     when the diff points to interacting edits at separate sites, even if each alone scores worse.
     Keep a clean candidate first in input order. For an aid-dependent match,
     [test each aid independently](../../../../docs/matching.md#replacing-a-pin-or-other-matching-aid)
     before promoting.
   - A row count can rise when a body gets closer but shorter: compare the aligned (difflib)
     distance too.

   Which pass decides what:
   - Which saved register a value gets: the allocator, by uses over live length. Count both for the
     two values that swap, then change one value's uses or life.
   - Where an instruction sits in a block: the scheduler. An unfilled load-delay `nop` means
     something could not move: a scalar load (`LOW(member)`) stays behind a global store, a struct
     member load does not.
   - A reload or reuse of a global pointer: reuse stops at a join. A `for` loop has one after it
     (its entry test) while GCC decides; a `do`-`while` has none.
   - Two values derived from the loop counter are set up in reverse statement order; a value
     assigned on every path merges with `i++`, so assign them inside the `if`.
   - A register reused as a constant in a compare: reuse does not cross widths; make the flag `u8`.
   - One odd instruction after everything else matches: read what the form implies about the
     source (a raw `andi` beside an `andi 0xFF` copy is an `s32` parameter with a `u8` local).
   - Frame bytes no local explains: look for a call that takes a fixed-point pair
     (`Area_HeightSample`, `Area_CellAddPrim`) before a `FAKE_STACK_PADS`; `Coord x = {value};`
     on a union held in a register leaves a `(clobber (reg x))` that no pass deletes, so reload
     gives the pseudo an 8-byte slot, 0x10 bytes per call. Pass `x.fixed`.

7. **Accept.** Replace the draft with a plain `MATCH` definition, or `HAND_ASM` for authored
   assembly, and name it from evidence or keep `func_<ADDR>`
   ([natural names](name.md#natural-names)). After three structurally different tries keep the
   closest draft under `NON_MATCHING` and append a row with `tools/attempts.py add` (the form
   reached, the first differing instruction). Then `format` and `pre-push` decide
   ([gates](../../../../tools/README.md#pre-push)).

**Before you report**

- The gate ran on this exact head, after the last commit, on the current base.
- The attempts files keep every row they had.
- No `config/**/splat.yaml`, header, target-map or compiler-config edit unless the task's `writes`
  list names it; otherwise a `needs: config` line ([rule 4](../../../../AGENTS.md#standing-rules)).
- The report names a function only when it matched; a miss is an escalation.
- The diff against the base holds only the granted paths and no body that already landed on `main`
  ([rule 1](../../../../AGENTS.md#standing-rules)).
- A type or prototype lives in its owner header, once ([layout](../../../../docs/layout.md)).

## Forms that broke ties

Most used first; the symptom follows the colon.

- A value's own local, or one shared local split in two: two registers rotate, the loser has fewer uses (7).
- A cached local or alias deleted, the expression written in place: one extra `move`, or an address folded to `lui` where retail has `1(s0)` (6).
- `if`/`else` with each arm assigning, not a default then an override: a value in `v1` where retail reuses `v0` (4).
- A record reached through its real member, not a cast or alias pointer: `cse` merges stores retail keeps apart (4).
- `FAKE_BARRIER()`, last: same registers, one load or store early or late (3). It orders memory accesses only.
- A table lookup split into row byte offset, column, then row pointer: `sched1` loads the table base after both indices (`func_801DECDC`). Take the byte pointer from the whole table, not its first row.
- `lui t1; addiu t1,%lo(sym); addu a0,a1,t1` where the draft has the address in `a0`/`v0`: retail's symbol is a loop-hoisted pseudo that spilled and reload rematerialises. Index both arguments off one array (`&list[i]`, `&list[i - 1]`), not two aliases, so the loop pass sees two uses and hoists it (`Area_DrawGridActors`).
- A saved-register tie a plain pin cannot fix (a pinned set stays behind a call's argument moves): `FAKE_USE(x)` in the inner loop adds weighted uses and lifts x's priority (`Area_DrawGridActors`).
- A sound ID loaded before panel setup: a plain local still lets GCC sink the load; the `a0` argument pin and `FAKE_BARRIER()` keep its order relative to the panel number (`Menu_SkillInkChooseCommand`).
- A cached pad word with `FAKE_OPAQUE()` before masking keeps the mask in the call delay slot; hiding a pointer after loading it keeps the same base across a call (`Battle_ChooseAbility`).
- A pointer local per block, not one shared across the function: it lands in `a2` where retail has `v0`.
- `row = (entry = table.rows[index]);` with `entry` never read again: the extra pseudo moves the row base after the argument setup, a scheduling tie no statement order, fence, width or pin moved (`Menu_DrawButtonConfigRow`, found by the permuter).
- `dx = (dx < dy) ? dy : dx`, not `if (dx < dy) dx = dy`: the next `abs()` allocates differently.
- A flag computed through a local keeps `xori` where the inline ternary folds to `li`/`beq`.
- A `Coord` parameter by value, its half updated in place: the frame is 8-16 bytes over.
- A signed halfword copy of a byte loop counter used for message IDs keeps the retail frame; compute the shared baseline through a separate signed halfword offset to keep the operand order (`func_801D2304`).
- A bare `do { } while (0)` around a block: two block-local values swap `v0`/`v1` and no form of the block moves them; each loop level adds one to every reference's weight, which reorders local allocation's `floor_log2(refs) * refs / life` (`Game_LeaderSwitchPlaceMembers`).
- A statement moved ahead of a value's last use: a value takes the register of the value it is computed from where retail copies it out (`move t0,v1` before `abs`); a local born in that register while the value still lives drops the preference (`Game_LeaderSwitchPlaceMembers`).

## Compiler rules by pass

GCC 2.7.2 at `-O2`. Each rule: what the pass does, then the symptom it explains.

### expand and cse

- `TABLE[x * stride]` makes expand load the symbol into its own pseudo, which the loop pass can hoist into a saved register; `TABLE[offset]` with the product in an `s32` local is a legal `sym(reg)` address and leaves nothing to hoist: a table base in `s6` that retail rebuilds per pass (`Fishing_SpawnFish`).
- `cse` follows jumps and skips simple blocks, so a pointer set once to a constant address stays known across an `if`, a `switch`, a one-pass loop or an inline call: reads through it fold to absolute addresses in every such form (20 measured on `Shop_BuyChooseCount`). A join does not keep a base register; only a value `cse` cannot see as constant does.
- A value set before a `do`-`while` and again after the increment exists before the loop pass, so `cse2` reuses it: the base and offset setup swapped ahead of the loop.
- A store to a fixed struct member (`g_UIPanelTasks[9].mode`) may alias a read through a struct pointer and keeps its source place against it; a store to a scalar alias (`D_80148476`) does not and moves freely. Choose each store's spelling to pin it before or after such reads (`Shop_BuyChooseCount`).

### loop

- A loop built with a backward `goto` has no loop notes, so the loop pass leaves its byte offset as one register under `lui at; addu at,reg`, does not reduce it into address givs and drops the loop-depth weight on its references: the form a `FAKE_REG` on a loop offset stands in for.
- The loop pass emits what it moves in the order it scans, after any statement written before the loop. `part = 0; if (part < n) { copy = base; do { } while (++part < n); }` puts a written copy ahead of the hoisted ones: two preheader `move`s in the other order (`func_8015642C`). It sets up the values it reduces after the addresses it moves out; write grid loops by index, positions as `(s16)(col * 12 + 132)`.
- A movable moves when savings x threshold x lifetime >= the loop's insn count. The threshold is 1 + the non-fixed registers (doubled when the loop has no call); in a loop with a call it starts at 34 and drops 3 per moved value, and the count doubles for good each time a value already moved out of an inner loop is weighed. A row pointer local computed from `index * 12` lengthens the product's life past the bar, so the product leaves the part loop and spills while retail keeps it inside. Read the `-dL` lines (`savings`, `life`, `cond forces`, `moved to`) before another form (`func_8015642C`).
- A value that is the last use of a moved value's register moves for free, whatever its life; a dead store of that register after it (`j = base;` before `for (j = 0; ...)`) ends the chain: a product hoisted and spilled where retail keeps it in the loop (`func_8015642C`).
- A local set twice inside a loop is never a movable (the second set may be dead; flow deletes it after the loop pass), and a value set in an inner loop doubles the outer loop's bar when weighed again. Use both to keep a later address inside the loop (`func_8015642C`).
- A table base held in a local set once inside a loop and used a few statements later is moved out; with no saved register left it gets none, and reload rebuilds the address at each use in the first unused temporary: a `lui t2; addiu t2` where the plain form has `v0` (`func_8015642C`).
- loop.c combines equal once-set temporaries from separate arms into one movable (savings and lives add up), so a sum computed in each arm leaves the loop; one function-level local assigned in each arm is set more than once and stays: a frame 8 bytes over with a hoisted column sum (`func_801DF00C`, the label x).
- A value set once before a loop to a constant that gets no register is reloaded at each use (`move t1,zero` before `bnez t1`); reload reuses a register that holds the same constant earlier in the block (`find_equiv_reg`), and a `FAKE_OPAQUE` on that register stops it: a test on the wrong register (`func_801DF00C`).

### sched1

- `sched1` puts the instruction that sets a once-set value right before its first use and leaves a re-assigned one in place: an address or constant load that retail has late, or early (`record = &table[19] + i`). A once-set whole-word register gets the priority of the block end, so it sinks to the branch; a value set twice, a narrow value or a `FAKE_ORDER_FENCE()` after it keeps source order: an `addiu` in the entry branch delay slot where retail has the loop counter (`func_801DF00C`).
- It takes a ready load or store ahead of equal-priority moves only when the block holds more than one, and code that cross-jumping joins is scheduled per arm: a stacked argument stored before the register arguments means one call per arm.
- It never lifts a load over an earlier store to an address it cannot tell apart (a table indexed by a register), so write a load that retail has first before that store: a later scan's index and offset in the wrong registers (`Fairy_ProgressType5Rooms`, the update count before the room timer store).
- It ranks an instruction by 1 plus the loads in its dependency chain and breaks a tie by source order (the `S` dump's `priority =` lines). One local shared by two values makes the second load wait on the first value's last use, which adds a load to its chain; a register set twice also loses the launch boost, so pin the pair when the reads then swap: two adjacent stores in the wrong order (`Shop_BuyChooseCount`).
- A volatile `asm` (`FAKE_BARRIER`, `FAKE_USE`, `FAKE_CLOBBER`) depends on every earlier register set and use, so it fences register-only instructions too, without the loop notes of `FAKE_ORDER_FENCE`: address and offset setup in the wrong order with nothing in memory between them (`func_8015642C`).

### local and global allocation

- A value takes the register preference of the value it dies into unless the two conflict; one function-level local shared by both arms conflicts: a temporary takes the argument register and shifts a pointer by one.
- Local allocation takes only a value that dies once in its block. A byte local reused for several values goes to global allocation, after the block's single-life values took `v0`: two block values in swapped `v0`/`v1` (`func_8015642C`).
- A 32-bit local used again takes its saved register; a 16-bit view kept in its own 32-bit local keeps `andi 0xFFFF`: a value in `v1` where retail reuses `s0`, or a `move` where retail masks.
- Global allocation gives a pseudo with no preference the first free register in order (`v0`, `v1`, `a0`...), so a value allocated before the one whose register it should share takes `v1`. Read `.greg` (priority list, conflicts) before trying forms. On this compiler the tie did not move for a nested or chained assignment, a dead store, a duplicated expression, a typed-record read or a 25-minute permuter run (`Fairy_ProgressType5Rooms` divisor).

### jump, cross-jumping and reorg

- jump.c turns `if (c) v = a; else v = b;` into `v = b; if (c) v = a;` at the head of the block, so `v` lives longer, ranks below `b` and takes `b`'s register; with the arms swapped the moved copy is the other value: a clamp result that shares the roll's register where retail keeps both (`Fishing_SpawnFish`).
- A retry store whose value lands in the register of the store before the loop lets cross-jumping share the store, so the loop branches back to it with the subtract in its delay slot (`Fishing_SpawnFish`: a `next` local in `v0`).
- reorg fills a branch slot with the nearest earlier instruction that no instruction in between conflicts with, however far: a `li` from the top of the block in the slot where retail has a mask means the mask's register is reused in between (`UI_WindowDrawOutline`). An index local shared by both arms of an `if` holds its register across the branch; written in each arm, the two copies are block-local and reorg merges them into the slot.
- reorg fills a forward branch from its target first and stops at an asm statement; a `FAKE_BARRIER()` at the head of the arm keeps `li` out of the delay slot, and jump.c folds `x = 0; if (c) x = k;` into a set-on-compare through calls and jumps up to a label (`reg_set_last`): a `nop` slot or a branch retail keeps (`func_801DF00C`).

### Flags

A register tie in cc1's own `.s` (`-S` before maspsx) is allocation, not assembler expansion. A cc1 flag (`-fno-strength-reduce`, `-fno-expensive-optimizations`, `-fno-rerun-cse-after-loop`, `-fno-cse-follow-jumps`, `-fno-schedule-insns`) did not replace a loop-offset pin, and the build has one `-O2` for every unit (`Fairy_ProgressType5Rooms`).
