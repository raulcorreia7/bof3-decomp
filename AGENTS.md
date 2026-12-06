# Agent rules

bof3-decomp is a matching decompilation of *Breath of Fire III* (US, PS1): C that compiles to the retail
bytes. Preserve every matched function's bytes. Run `meson compile -C build/meson pre-push` before you report.

- Never amend, force-push, rebase or stash; integrate `main` with `git merge`.
- Never read another decompilation of this game. The one exception is the decompilation of the 2001 PC
  port (github.com/kerokline/BreathOfFire3PCPort), as a guide to structure only.
- Only the owner adds a `Match-Removed` line.
- Matching: [docs/matching.md](docs/matching.md) and
  [references/match.md](.agents/skills/decomp/references/match.md).
