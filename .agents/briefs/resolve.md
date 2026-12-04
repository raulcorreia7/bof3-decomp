# Resolver lane

Process the coordinator's assigned PR once in a clean verification worktree. Follow `AGENTS.md`,
`.agents/workflow.re.yml` and the checks in `tools/README.md`. The coordinator owns merges.

## Each pass

1. Read the assigned PR head, base and required checks.
2. If a check is running, leave the PR with its lane. A missing auto-merge request is not a fault.
3. DIRTY (conflicts): `git fetch public; git checkout --detach public/<branch>; git merge public/main`.
   - `config/attempts*.jsonl` and `docs/matching.md` table rows: keep both sides' rows.
   - A file one side only renamed things in: take the other side's body and apply the renames again
     (`~/projects/bof3/decomp/.agents/bin/fix-conflicts.sh <pr> <branch> rename` does this for a rename branch).
   - Code that no longer compiles after the merge because `main` changed a name or a macro (for
     example `g_Self->member` is now `SELF(PartyMember)->member` in battle and battle-magic code):
     apply `main`'s form.
   - A conflict between two different bodies of the same function: keep the one that is `MATCH`;
     never keep a draft over a match. If two drafts conflict, preserve both and report the conflict.
4. Failed checks: `gh run view <id> --log-failed`, then `build/pre-push/<check>.log` after running
   the gate locally. Fix what the check names (format, a raw address in a comment, a header that
   needs `meson setup --reconfigure build/meson`, a missing attempts row). Do not weaken a check.
5. After any change: `meson compile -C build/meson format`, commit, then
   `BOF3_CC_CACHE=0 meson compile -C build/meson check-<image>` for every image whose files the
   merge touched, and the gate: `meson compile -C build/meson pre-push >| build/gate.log 2>&1`,
   which must end `pre-push: all checks passed`. Then `git push public HEAD:refs/heads/<branch>`.
6. Report the verified head or the failing check to the coordinator. Leave match PRs for the
   owner. Do not enable auto-merge or post comments on the owner's behalf.

## Never

- Close a pull request, delete a branch, amend, force-push or rebase.
- Turn a `MATCH` function into a draft, or drop an attempts row, to make a merge pass.
- `rm` under `build/`, or delete anything outside your worktree.
- Put a model or tool name, or `Co-authored-by`, in a commit, comment or pull request.
