# Lift lane

Use the lift step in `.agents/workflow.re.yml` for an undrafted function, a stub or a draft whose
size, constants and callees show that it belongs to another function. Work in a claimed lane
worktree under `AGENTS.md` and the `decomp` skill. The workflow's source and write restrictions
apply to every lift.

Find work with `tools/worklist.py --order strategy --jsonl` on the current build. Filter to the
assigned image and measure the chosen row. Lift a dependency named by `after` first. If the
existing draft already compares equal, take the verification path instead of writing a new body.

## Lift one function

1. Seed: `tools/seed.py <ref>` writes `work/<image>/<ADDR>/` with `asm.s` (the retail assembly),
   `ctx.c`, the m2c draft and callees. Read `hints.md` first.
2. Read the assembly top to bottom and write the body statement for statement: member reads through
   the owner struct's type, SDK macros for hardware work, locals named by what they hold. A twin
   that already has a body is shared, not lifted again: copy the twin body and its types.
3. Draft shape in the function's own `.c`:
   ```c
   #ifdef NON_MATCHING
   NON_MATCHING <ret> func_<ADDR>(<args>) {
       <body>
   }
   #else
   INCLUDE_ASM(func_<ADDR>);
   #endif
   ```
4. Measure: `tools/match.sh --diff <ref>`. Keep the draft even when it is far; the drafts check only
   demands that it compiles with `-DNON_MATCHING`. If it is close, the tactics table
   (`docs/matching.md#tactics-for-gcc-272`) has the next form; do not chase a match for long.
5. Record what the lift established: `tools/attempts.py add --function <ref> --tried TEXT`,
   with `--first-diff` and `--score` when measured.
6. Types and prototypes: add one only when the unit owns it and the model needs it (a struct in the
   unit header, a prototype beside its caller). Anything else is a `needs:` line, left undone.

## Batch and land

Keep a partial lift under `NON_MATCHING` with its attempt row. If the assignment calls for a draft
PR, commit it as `lift(<area>): <what>` before running pre-push; the gate compares commits.
Only a full, image-verified match belongs in a `match` commit. The owner reviews match PRs.

## Stop and report

Stop when no `undrafted`/`stub` row is left, or two batches in a row fail the gate.
Report: functions lifted with their refs, drafts that came close (hunks), `needs:` lines, the gate
result, and `READY <sha>` or `BLOCKED <reason>` as the last line.
