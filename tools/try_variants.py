#!/usr/bin/env python3
"""Build isolated full-body candidates and keep the first exact one in input order.

    tools/try_variants.py TARGET@0xADDRESS SOURCE.c VARIANTS.py

VARIANTS.py is trusted Python that defines NAME and V, a dict of tag to complete
function text. A trial replaces the marked definition or its INCLUDE_ASM line in
scratch. By default the first match replaces SOURCE.c; --output PATH writes the
winning unit elsewhere. Run check-<image> after integrating a match.
"""

import argparse
import re
from concurrent.futures import ThreadPoolExecutor
from itertools import batched
from pathlib import Path
from tempfile import TemporaryDirectory

from bof3.adapters.match import run_match
from bof3.core.paths import ROOT
from bof3.match import MatchResult
from bof3.status.claims import MARKED_DEF_RE

BODY = re.compile(r"[^{]*\{\n.*?^\}\n", re.S | re.M)


def function_span(source: str, name: str) -> tuple[int, int]:
    """Return the span of the definition, else the INCLUDE_ASM line."""
    for found in MARKED_DEF_RE.finditer(source):
        if found[2] == name and (body := BODY.match(source, found.end())):
            return found.start(), body.end()
    found = re.search(rf"INCLUDE_ASM\({re.escape(name)}\);\n", source)
    if found is None:
        raise ValueError(f"no marked definition or INCLUDE_ASM for {name}")
    return found.start(), found.end()


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("function", help="TARGET@0xADDRESS")
    parser.add_argument("source", type=Path, help="C file of the function")
    parser.add_argument(
        "variants", type=Path, help="trusted Python file defining NAME and V"
    )
    parser.add_argument(
        "-j", "--jobs", type=int, default=1, help="parallel trials (default: 1)"
    )
    parser.add_argument(
        "--output", type=Path, help="write the winning unit here instead of SOURCE.c"
    )
    args = parser.parse_args(argv)
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    scope = {}
    exec(args.variants.read_text(encoding="utf-8"), scope)
    name, variants = scope["NAME"], scope["V"]
    path = args.source
    base = path.read_text(encoding="utf-8")
    try:
        start, end = function_span(base, name)
    except ValueError as exc:
        parser.error(str(exc))
    best: tuple[int, str] | None = None
    with TemporaryDirectory(prefix="bof3-variants-") as directory:

        def measure(
            entry: tuple[int, tuple[str, str]],
        ) -> tuple[str, Path, MatchResult]:
            number, (tag, text) = entry
            trial = Path(directory) / f"{number}.c"
            trial.write_text(
                base[:start] + text.rstrip("\n") + "\n" + base[end:], encoding="utf-8"
            )
            return (
                tag,
                trial,
                run_match(ROOT, "--diff", args.function, merged=True, source=trial),
            )

        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for batch in batched(enumerate(variants.items()), args.jobs):
                for tag, trial, result in pool.map(measure, batch):
                    if result.exact and result.matched:
                        if path.read_text(encoding="utf-8") != base:
                            parser.exit(
                                2,
                                f"{path} changed during the trials; not writing the candidate\n",
                            )
                        destination = args.output or path
                        destination.write_bytes(trial.read_bytes())
                        print(tag, "=> MATCH", destination)
                        return 0
                    differing = result.differing
                    if not differing:
                        print(tag, "=> ERR", " / ".join(result.errors())[-260:])
                        continue
                    retail, _, candidate = differing[0][1:].partition("|")
                    print(
                        f"{tag} => {len(differing)} diff | {retail.strip()} <> {candidate.strip()}"
                    )
                    if best is None or len(differing) < best[0]:
                        best = (len(differing), tag)
    print("best", best)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
