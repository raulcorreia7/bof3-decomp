# Match lane

Work one claimed `target@address` in your own worktree. Follow `AGENTS.md`,
`.agents/skills/decomp/references/match.md` and `.agents/workflow.re.yml` for sources, write permissions, quality and stop rules.

1. If assigned a function, measure it directly. Otherwise use `tools/worklist.py --order strategy`
   for your image. A `promote` row is the first one to verify, not a row to skip. If `after` names
   a prerequisite, measure that function first.
2. Read the recorded attempts and any retained draft before writing C. Compare the best available
   draft with the retail bytes on the current headers. A cached score is not a measurement.
3. Use `tools/match.sh --diff <ref>` to name the first difference. For each hypothesis, compile
   the clean C form. Use `try_variants.py --combine` when edits at separate sites depend on each
   other. Follow the workflow's park rule when new forms stop changing the relevant instructions.
4. On a miss, retain the closest compiling draft and append its path, first differing PC and
   the forms ruled out to the attempt record. On a match, follow match.md's accept and polish
   steps; the uncached image and pre-push must pass on the C build.
5. A `match` commit contains only verified matches. Send it for owner review without auto-merge.
