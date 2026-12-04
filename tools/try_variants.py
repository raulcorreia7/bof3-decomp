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
from collections.abc import Iterator
from concurrent.futures import ThreadPoolExecutor
from difflib import SequenceMatcher
from itertools import batched, chain, combinations, pairwise
from pathlib import Path
from tempfile import TemporaryDirectory

from bof3.adapters.match import run_match
from bof3.core.paths import ROOT
from bof3.match import MatchResult
from bof3.status.claims import MARKED_DEF_RE

BODY = re.compile(r"[^{]*\{\n.*?^\}\n", re.S | re.M)
Edit = tuple[int, int, tuple[str, ...]]


def function_span(source: str, name: str) -> tuple[int, int]:
    """Return the span of the definition, else the INCLUDE_ASM line."""
    for found in MARKED_DEF_RE.finditer(source):
        if found[2] == name and (body := BODY.match(source, found.end())):
            return found.start(), body.end()
    found = re.search(rf"INCLUDE_ASM\({re.escape(name)}\);\n", source)
    if found is None:
        raise ValueError(f"no marked definition or INCLUDE_ASM for {name}")
    return found.start(), found.end()


def combined_trials(base: str, variants: dict[str, str]) -> Iterator[tuple[str, str]]:
    """Try whole hypotheses first, then compatible unions of their line edits."""
    lines = base.splitlines()
    patches: dict[str, tuple[Edit, ...]] = {}
    seen: set[tuple[Edit, ...]] = set()
    for tag, text in variants.items():
        other = text.splitlines()
        edits = tuple(
            (i, j, tuple(other[start:stop]))
            for kind, i, j, start, stop in SequenceMatcher(
                None, lines, other, autojunk=False
            ).get_opcodes()
            if kind != "equal"
        )
        if edits and edits not in seen:
            patches[tag] = edits
        seen.add(edits)
    if len(patches) > 6:
        raise ValueError("--combine takes at most six distinct edits of the base body")
    return chain(variants.items(), _unions(lines, patches, seen))


def _unions(
    lines: list[str], patches: dict[str, tuple[Edit, ...]], seen: set[tuple[Edit, ...]]
) -> Iterator[tuple[str, str]]:
    for count in range(2, len(patches) + 1):
        for tags in combinations(patches, count):
            edits = tuple(sorted({edit for tag in tags for edit in patches[tag]}))
            if edits in seen or any(
                a == c or b > c for (a, b, _), (c, _, _) in pairwise(edits)
            ):
                continue
            seen.add(edits)
            body = lines.copy()
            for i, j, replacement in reversed(edits):
                body[i:j] = replacement
            yield "+".join(tags), "\n".join(body)


def report_miss(
    tag: str, trial: Path, result: MatchResult, seen: dict[bytes, str] | None
) -> int | None:
    """Report one failed comparison; only the first copy of measured code has a score."""
    differing = result.differing
    if result.returncode != 1 or not differing:
        print(tag, "=> ERR", " / ".join(result.errors())[-260:])
        return None
    if seen is not None:
        code = trial.with_suffix(".bin").read_bytes()
        if code in seen:
            print(tag, "=> same .text as", seen[code])
            return None
        seen[code] = tag
    retail, _, candidate = differing[0][1:].partition("|")
    print(f"{tag} => {len(differing)} diff | {retail.strip()} <> {candidate.strip()}")
    return len(differing)


def measurements(
    args: argparse.Namespace,
    directory: str,
    entries: Iterator[tuple[str, str]],
    before: str,
    after: str,
) -> Iterator[tuple[str, Path, MatchResult]]:
    """Compile private units in parallel, yielding results in input order."""

    def measure(entry: tuple[int, tuple[str, str]]) -> tuple[str, Path, MatchResult]:
        number, (tag, text) = entry
        trial = Path(directory) / f"{number}.c"
        trial.write_text(before + text.rstrip("\n") + "\n" + after, encoding="utf-8")
        result = run_match(
            ROOT,
            "--diff",
            args.function,
            merged=True,
            source=trial,
            cand_out=trial.with_suffix(".bin")
            if args.group_code or args.combine
            else None,
        )
        return tag, trial, result

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for batch in batched(enumerate(entries), args.jobs):
            yield from pool.map(measure, batch)


def save_match(
    path: Path,
    base: str,
    name: str,
    result: MatchResult,
    trial: Path,
    destination: Path,
) -> None:
    if not any(
        line.startswith("match: ") and line.partition(",")[0].endswith(" " + name)
        for line in result.lines
    ):
        raise ValueError(f"match.sh compared a function other than {name}")
    if path.read_text(encoding="utf-8") != base:
        raise ValueError(f"{path} changed during the trials; not writing the candidate")
    destination.write_bytes(trial.read_bytes())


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
    parser.add_argument(
        "--group-code", action="store_true", help="identify misses with identical .text"
    )
    parser.add_argument(
        "--combine",
        action="store_true",
        help="try compatible combinations of up to six hypotheses against the source body; implies --group-code",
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
        if args.combine and base.startswith("INCLUDE_ASM(", start):
            parser.error("--combine needs a C body as the common base")
        entries = (
            combined_trials(base[start:end], variants)
            if args.combine
            else iter(variants.items())
        )
    except ValueError as exc:
        parser.error(str(exc))
    best: tuple[int, str] | None = None
    seen = {} if args.group_code or args.combine else None
    with TemporaryDirectory(prefix="bof3-variants-") as directory:
        for tag, trial, result in measurements(
            args, directory, entries, base[:start], base[end:]
        ):
            if not (result.exact and result.matched):
                score = report_miss(tag, trial, result, seen)
                if score is not None and (best is None or score < best[0]):
                    best = (score, tag)
                continue
            destination = args.output or path
            try:
                save_match(path, base, name, result, trial, destination)
            except ValueError as exc:
                parser.exit(2, f"{exc}\n")
            print(tag, "=> MATCH", destination)
            return 0
    print("best", best)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
