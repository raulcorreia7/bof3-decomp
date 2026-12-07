#!/usr/bin/env python3
"""`check-hazards`: a function's declared signature tells the truth about its callers (host gcc, no disc needed).

Every C source is compiled with the host gcc as `check_c32.py` does, at -O2 with -Wreturn-type, -Wcast-function-type
and -Wuninitialized, plus -Wincompatible-pointer-types and -Wint-conversion on an argument and
-Wimplicit-function-declaration (the SDK headers are skipped). A warning is a site: a function that returns no value its callers read as one, a call through a
cast to another function type, a value no path sets. The PS1 left the value in a register; a modern compiler does not.
A site must be a row of config/kept/signature.tsv (`file<TAB>function<TAB>class<TAB>reason`, function `-` at file
scope); a site with no row, a row with no reason and a row for a site that no longer warns each fail the check, so the
list only shrinks. A reason that starts with `pending` marks a family not processed yet; the check lists those by
family. A cast between function types that differ only in integer signedness is not a site (gcc 13 warns, gcc 16 does
not). A unit whose preprocessed text produced no warning before is skipped (a key file in ~/.cache/bof3-cc/hazards,
moved by BOF3_CC_CACHE_DIR, off with BOF3_CC_CACHE=0). With no 32-bit gcc the check is skipped.

Usage: tools/check_hazards.py [--list] [--count] [--jobs N]
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from bof3.core.paths import ROOT
from check_c32 import FLAGS, units
from pre_hash import c32_compiler_id, load_pre_hashes

KEPT = "config/kept/signature.tsv"
WARNINGS = [
    "-O2",
    "-Wreturn-type",
    "-Wcast-function-type",
    "-Wuninitialized",
    "-Wmaybe-uninitialized",
    "-Wincompatible-pointer-types",
    "-Wint-conversion",
    "-Wimplicit-function-declaration",
]
CLASS = {
    "return-type": "return-type",
    "cast-function-type": "cast-function-type",
    "uninitialized": "uninitialized",
    "maybe-uninitialized": "uninitialized",
    "incompatible-pointer-types": "argument-type",
    "int-conversion": "argument-type",
    "implicit-function-declaration": "implicit-declaration",
}
WARNING = re.compile(r"^(\S+?):(\d+):\d+: warning: (.*) \[-W([a-z-]+)\]$")
IN_FUNCTION = re.compile(r"^\S+: In function '([^']+)':$")
TOP = re.compile(r"^\S+: At top level:$")
FAMILY = re.compile(r"^src/(?:overlays/)?([a-z0-9]+)(?:/|$)")

CAST_TYPES = re.compile(
    r"from '([^']*)'(?: \{aka '([^']*)'\})? to '([^']*)'(?: \{aka '([^']*)'\})?"
)
SIGN = re.compile(r"\b(?:unsigned|signed)\b\s*|\b[su](?=(?:8|16|32|64)\b)")

Site = tuple[str, str, str]


def sign_only(message: str) -> bool:
    """Return whether a cast-function-type message names two types that differ only in parameter signedness.

    gcc 13 warns on `void (*)(s8)` to `void (*)(u8)`, gcc 16 does not; the scan drops them so it reads the same on
    every gcc. A callee reads its own low bits of a parameter, so signedness at the same width moves nothing. A return
    type must be identical: a caller reading the whole register sees a different value for s16 and u16.
    """
    m = CAST_TYPES.search(message)
    if not m:
        return False
    src, dst = m[2] or m[1], m[4] or m[3]
    ret_src, sep, args_src = src.partition(" (*)(")
    ret_dst, _, args_dst = dst.partition(" (*)(")
    if not sep or ret_src != ret_dst:
        return False
    return SIGN.sub("", args_src) == SIGN.sub("", args_dst)


def parse(stderr: str) -> dict[Site, list[str]]:
    """Return (file, function, class) -> the messages, from one compile's diagnostics."""
    found: dict[Site, list[str]] = {}
    function = "-"
    for line in stderr.splitlines():
        if m := IN_FUNCTION.match(line):
            function = m[1]
        elif TOP.match(line):
            function = "-"
        elif (m := WARNING.match(line)) and m[4] in CLASS:
            if m[1].startswith("include/psyq/"):
                continue
            if CLASS[m[4]] == "argument-type" and not m[3].startswith(
                "passing argument"
            ):
                continue
            if m[4] == "cast-function-type" and sign_only(m[3]):
                continue
            site = (m[1], function, CLASS[m[4]])
            found.setdefault(site, []).append(f"{m[2]}: {m[3]}")
    return found


def scan_unit(
    unit: str,
    cache: Path | None,
    pre_hash: str | None = None,
    compiler_id: str = "",
) -> dict[Site, list[str]]:
    """Return the sites of one unit, from the cache when its preprocessed text is known."""
    base = [a for a in FLAGS if a != "-w"] + WARNINGS + [f"-I{Path(unit).parent}"]
    key = None
    if cache is not None:
        if pre_hash is None:
            text = subprocess.run(
                [*base, "-E", unit], capture_output=True, check=False, cwd=ROOT
            ).stdout
            pre_hash = hashlib.sha1(text).hexdigest()
        key = (
            cache
            / hashlib.sha1(f"hazards3\0{compiler_id}\0{pre_hash}".encode()).hexdigest()
        )
        if key.is_file() and key.stat().st_size:
            stored = json.loads(key.read_text(encoding="utf-8"))
            return {tuple(k): v for k, v in stored}
    proc = subprocess.run(
        [*base, "-S", "-o", "/dev/null", unit],
        capture_output=True,
        text=True,
        check=False,
        cwd=ROOT,
        env={**os.environ, "LC_ALL": "C"},
    )
    found = parse(proc.stderr)
    if key is not None and proc.returncode == 0:
        key.write_text(
            json.dumps([[list(k), v] for k, v in sorted(found.items())]),
            encoding="utf-8",
        )
    return found


def family(path: str) -> str:
    """Return the family a source belongs to: its overlay or engine directory."""
    m = FAMILY.match(path)
    return m[1] if m else "other"


def kept_rows(text: str) -> tuple[dict[Site, str], list[str]]:
    """Return site -> reason and the lines that name no reason."""
    kept: dict[Site, str] = {}
    bad: list[str] = []
    for line in text.split("\n"):
        if not line.strip() or line.startswith("#"):
            continue
        parts = line.split("\t")
        if len(parts) < 4 or not parts[3].strip():
            bad.append(f"{KEPT}: no reason: {line}")
        else:
            kept[(parts[0], parts[1], parts[2])] = parts[3].strip()
    return kept, bad


def judge(found: dict[Site, list[str]], kept_text: str) -> tuple[list[str], list[str]]:
    """Return the hits and the notes: each site needs a kept row that says why."""
    kept, hits = kept_rows(kept_text)
    notes = []
    pending: Counter[str] = Counter()
    held: Counter[str] = Counter()
    for site, messages in sorted(found.items()):
        file, function, cls = site
        if site not in kept:
            hits.append(f"{file}: {function}: {cls}: {messages[0]}")
        elif kept[site].startswith("pending"):
            pending[family(file)] += 1
        else:
            held[family(file)] += 1
    for file, function, cls in sorted(set(kept) - set(found)):
        hits.append(f"{KEPT}: stale row: {file} {function} {cls} no longer warns")
    for name, count in sorted(held.items()):
        notes.append(f"kept {name}: {count} sites")
    for name, count in sorted(pending.items()):
        notes.append(f"pending {name}: {count} sites")
    return hits, notes


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--list", action="store_true", help="print every site as a row")
    parser.add_argument(
        "--count", action="store_true", help="print the sites by family and class"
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
        print("check-hazards: no 32-bit gcc; skipped")
        return 0
    cache = None
    if os.environ.get("BOF3_CC_CACHE") != "0":
        cache = (
            Path(os.environ.get("BOF3_CC_CACHE_DIR", Path.home() / ".cache/bof3-cc"))
            / "hazards"
        )
        cache.mkdir(parents=True, exist_ok=True)
    pre_hashes = load_pre_hashes("c32") if cache is not None else {}
    compiler_id = c32_compiler_id() if cache is not None else ""
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(
            pool.map(
                lambda u: scan_unit(u, cache, pre_hashes.get(u), compiler_id), units()
            )
        )
    found: dict[Site, list[str]] = {}
    for result in results:
        found.update(result)
    if args.list:
        for (file, function, cls), messages in sorted(found.items()):
            print(f"{file}\t{function}\t{cls}\t{messages[0]}")
        return 0
    if args.count:
        by = Counter((family(f), c) for f, _, c in found)
        for (fam, cls), n in sorted(by.items()):
            print(f"{fam}\t{cls}\t{n}")
        return 0
    path = ROOT / KEPT
    hits, notes = judge(
        found, path.read_text(encoding="utf-8") if path.is_file() else ""
    )
    for note in notes:
        print(f"check-hazards: {note}")
    for hit in hits:
        print(f"check-hazards: {hit}", file=sys.stderr)
    print(f"check-hazards: {len(found)} sites; {len(hits)} faults")
    return 1 if hits else 0


if __name__ == "__main__":
    sys.exit(main())
