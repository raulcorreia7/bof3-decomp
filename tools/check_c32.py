#!/usr/bin/env python3
"""`check-c32`: every C source compiles as plain 32-bit C with the host gcc, no disc needed.

The check parses each unit with `gcc -m32 -std=gnu89 -fsyntax-only` against the retail SDK headers
in include/psyq (the form a port builds the game in). A unit that fails must be a row of
config/kept/c32.tsv (`unit<TAB>class<TAB>reason`); a row with no reason, a row for a unit that
compiles or no longer exists, and a failing unit with no row each fail the check. A source whose
preprocessed text compiled before is skipped (a key file in ~/.cache/bof3-cc/c32, moved by
BOF3_CC_CACHE_DIR, switched off by BOF3_CC_CACHE=0). With no 32-bit gcc the check is skipped.

Usage: tools/check_c32.py [--list] [--jobs N]
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from bof3.adapters.git import ls_files
from bof3.core.paths import ROOT
from pre_hash import c32_compiler_id, load_pre_hashes

KEPT = "config/kept/c32.tsv"
FLAGS = [
    "gcc",
    "-m32",
    "-std=gnu89",
    "-w",
    "-funsigned-char",
    "-DBOF3_PORT",
    "-DAVOID_UB",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    "include/psyq",
]
CLASSES = (
    ("static-after-extern", r"static declaration of .* follows non-static"),
    ("cast-as-lvalue", r"lvalue required|using rvalue as lvalue"),
    ("conflicting-declaration", r"conflicting types|conflicting declaration"),
    ("conflicting-qualifiers", r"conflicting type qualifiers"),
    ("other", r"."),
)
ERROR = re.compile(r"^[^:]+:\d+:\d+: (?:fatal )?error: (.*)$")


def units() -> list[str]:
    return sorted(
        f
        for f in ls_files("src")
        if f.endswith(".c") and not f.endswith(".inc.c") and (ROOT / f).is_file()
    )


def classify(message: str) -> str:
    return next(name for name, pattern in CLASSES if re.search(pattern, message))


def compile_unit(
    unit: str,
    cache: Path | None,
    pre_hash: str | None = None,
    compiler_id: str = "",
) -> tuple[str, str] | None:
    """Return (class, first error) when the unit does not compile, else None."""
    cmd = [*FLAGS, f"-I{Path(unit).parent}", unit]
    key = None
    if cache is not None:
        if pre_hash is None:
            text = subprocess.run(
                [*cmd[:-1], "-E", unit], capture_output=True, check=False, cwd=ROOT
            ).stdout
            pre_hash = hashlib.sha1(text).hexdigest()
        key = (
            cache
            / hashlib.sha1(f"c32v2\0{compiler_id}\0{pre_hash}".encode()).hexdigest()
        )
        if key.is_file() and key.stat().st_size:
            stored = json.loads(key.read_text(encoding="utf-8"))
            if stored["ok"]:
                return None
            return stored["cls"], stored["first"]
    proc = subprocess.run(
        [*cmd[:-1], "-fsyntax-only", unit],
        capture_output=True,
        text=True,
        check=False,
        cwd=ROOT,
    )
    if proc.returncode == 0:
        if key is not None:
            key.write_text('{"ok":true}', encoding="utf-8")
        return None
    errors = [m[1] for m in map(ERROR.match, proc.stderr.splitlines()) if m]
    first = errors[0] if errors else "no diagnostic"
    result = (classify(first), first)
    if key is not None:
        key.write_text(
            json.dumps({"ok": False, "cls": result[0], "first": result[1]}),
            encoding="utf-8",
        )
    return result


def kept_rows(text: str) -> tuple[dict[str, tuple[str, str]], list[str]]:
    """Return unit -> (class, reason) and the lines that name no reason."""
    kept: dict[str, tuple[str, str]] = {}
    bad: list[str] = []
    for line in text.split("\n"):
        if not line.strip() or line.startswith("#"):
            continue
        parts = line.split("\t")
        if len(parts) < 3 or not parts[2].strip():
            bad.append(f"{KEPT}: no reason: {line}")
        else:
            kept[parts[0]] = (parts[1], parts[2].strip())
    return kept, bad


def judge(
    failing: dict[str, tuple[str, str]], kept_text: str, all_units: set[str]
) -> tuple[list[str], list[str]]:
    """Return the hits and the notes: each failing unit needs a kept row that says why."""
    kept, hits = kept_rows(kept_text)
    notes = []
    for unit, (cls, first) in sorted(failing.items()):
        if unit in kept:
            notes.append(f"{unit}: {kept[unit][0]} kept: {kept[unit][1]}")
        else:
            hits.append(f"{unit}: does not compile as 32-bit C ({cls}: {first})")
    for unit in sorted(set(kept) - set(failing)):
        why = "compiles now" if unit in all_units else "is not a source"
        hits.append(f"{KEPT}: stale row: {unit} {why}")
    return hits, notes


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument(
        "--list", action="store_true", help="print the failing units as rows"
    )
    parser.add_argument(
        "--jobs",
        type=int,
        default=int(os.environ.get("HEAVY_JOBS", 0)) or os.cpu_count() or 4,
    )
    args = parser.parse_args()
    probe = subprocess.run(
        ["gcc", "-m32", "-x", "c", "-fsyntax-only", "-"],
        input="#include <stddef.h>\n",
        capture_output=True,
        text=True,
        check=False,
    )
    if probe.returncode:
        print("check-c32: no 32-bit gcc; skipped")
        return 0
    cache = None
    if os.environ.get("BOF3_CC_CACHE") != "0":
        cache = (
            Path(os.environ.get("BOF3_CC_CACHE_DIR", Path.home() / ".cache/bof3-cc"))
            / "c32"
        )
        cache.mkdir(parents=True, exist_ok=True)
    every = units()
    pre_hashes = load_pre_hashes("c32") if cache is not None else {}
    compiler_id = c32_compiler_id() if cache is not None else ""
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(
            pool.map(
                lambda u: compile_unit(u, cache, pre_hashes.get(u), compiler_id), every
            )
        )
    failing = {u: r for u, r in zip(every, results, strict=True) if r}
    if args.list:
        for unit, (cls, first) in failing.items():
            print(f"{unit}\t{cls}\t{first}")
        return 0
    path = ROOT / KEPT
    hits, notes = judge(
        failing, path.read_text(encoding="utf-8") if path.is_file() else "", set(every)
    )
    for note in notes:
        print(f"check-c32: {note}")
    for hit in hits:
        print(f"check-c32: {hit}", file=sys.stderr)
    print(
        f"check-c32: {len(every) - len(failing)} of {len(every)} units compile; {len(failing)} kept"
    )
    return 1 if hits else 0


if __name__ == "__main__":
    sys.exit(main())
