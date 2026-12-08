# Contributing to bof3-decomp

bof3-decomp is a 100%-matched decompilation of *Breath of Fire III* (US, PlayStation, `SLUS-00422`):
all 428 code images compile to the retail bytes and build cleanly as portable 64-bit C
(`-DTARGET_PSX=0`). A good contribution preserves every matched byte, improves clarity with retail
evidence, and passes `make gate`. Open an issue before a large structural change such as a new
header layout or cross-image rename.

## Quickstart (`clone -> contribute`)

With a retail US disc dump placed in `inputs/external/` ([sizes and hashes](inputs/README.md)):

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git && cd bof3-decomp
make setup
make check
```

Without a disc (for docs, tools, naming, or portable-C work):

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git && cd bof3-decomp
tools/setup.sh --dev --no-payloads --no-sdk
make test
```

Keep the disc, extracted data, and toolchain objects local: Git ignores them.
[`tools/README.md`](tools/README.md) lists every routine task as one command.

## Your first contribution

Every function is addressed as `TARGET@0xADDRESS`, and `<image>` writes `/` as `+` (`exe/slus_004_22`
is `exe+slus_004_22`). Common contributions include naming remaining `func_`/`D_`/`unk_` symbols,
replacing raw offsets with typed structs or enums, deduplicating shared overlay code, and improving
portable C (`-DTARGET_PSX=0`) hygiene.

1. **Pick a target.** Run `tools/build/symbol.py refs` to find high-impact unnamed symbols, or browse open
   issues. Check [naming](docs/naming.md) and [conventions](docs/conventions.md) before inventing
   new names or types.

2. **Make the change.** For a symbol rename, use `tools/build/symbol.py rename` so the symbol table row,
   comment, and every reference update together:

   ```sh
   tools/build/symbol.py rename func_<ADDR> <NewName> --image <target> --local --source "<evidence>" --dry-run
   tools/build/symbol.py rename func_<ADDR> <NewName> --image <target> --local --source "<evidence>"
   ```

   If you add or move a `.c` unit or header, re-run `cmake -G Ninja -B build/cmake -S .`.

3. **Verify the match.** Rebuild the affected image and confirm `: OK` (or compare one function with
   retail):

   ```sh
   make check-exe+slus_004_22
   make match FUNC=exe/slus_004_22@0x8015C9CC
   ```

   If you changed symbol names or struct aliases, regenerate the port manifest:

   ```sh
   .venv/bin/python tools/build/port_manifest.py
   ```

4. **Format, gate, and commit.** Run `make format gate` before pushing (without a disc, `pre-push`
   runs all disc-free checks and tests). Commit as `type(scope): subject`, without trailers, and
   fill the [pull request template](.github/PULL_REQUEST_TEMPLATE.md).

## Pull requests

1. Branch from the current `main` and push the branch.
2. Keep commits focused and formatted as `type(scope): subject`. No trailers.
3. Keep one topic per pull request. Make sure the C is readable, formatted, typed, and keeps 428/428
   byte-exact matching.
4. Fill the [template](.github/PULL_REQUEST_TEMPLATE.md): the targets and addresses, the evidence
   for each new name or type, and the checks you ran.
5. Maintainers review against [conventions](docs/conventions.md) and merge; expect requests for
   evidence behind names and for the plain-C form of any helper.

Never commit game data, extracted assets, game executables, PsyQ objects, analysis databases, or
build output; change generated files through their generator.

## Questions and reports

Ask in [Discussions](https://github.com/raulcorreia7/bof3-decomp/discussions). Report a bug or
regression as an [issue](https://github.com/raulcorreia7/bof3-decomp/issues/new/choose). Report a
security or conduct problem privately: [SECURITY.md](SECURITY.md),
[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

## License

The source is released under [CC0 1.0](LICENSE). By contributing you dedicate your contribution
under CC0, to the extent you own the rights; do not submit code you did not write or cannot license.
Third-party components keep their own terms: [NOTICE](NOTICE).
