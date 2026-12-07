#!/usr/bin/env python3
"""Preprocess every tracked C source once per compiler and write its SHA-1 hashes.

Shared by `check-plain`, `symbol-rows`, `c32`, and `hazards` during `tools/pre_push.sh` so the
gate preprocesses the ~1,664 sources once per compiler instead of twice.

Usage: tools/pre_hash.py --plain-flags FILE --output FILE [--jobs N]
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from bof3.adapters.git import ls_files
from bof3.core.paths import ROOT

PSX_COMPILER = Path("toolchains/gcc-2.7.2-psx")
C32_FLAGS = [
    "gcc",
    "-m32",
    "-std=gnu89",
    "-w",
    "-funsigned-char",
    "-DTARGET_PSX=0",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    "include/psyq",
]


def _c32_flags() -> tuple[str, ...]:
    return tuple(f for f in C32_FLAGS if f != "-w")


def tracked_sources() -> list[str]:
    return sorted(
        f
        for f in ls_files("src")
        if f.endswith(".c") and not f.endswith(".inc.c") and (ROOT / f).is_file()
    )


def has_c32_gcc() -> bool:
    probe = subprocess.run(
        ["gcc", "-m32", "-x", "c", "-fsyntax-only", "-"],
        input="#include <stddef.h>\n",
        capture_output=True,
        text=True,
        check=False,
    )
    return probe.returncode == 0


def c32_compiler_id() -> str:
    proc = subprocess.run(
        ["gcc", "--version"],
        capture_output=True,
        text=True,
        check=False,
    )
    return proc.stdout.splitlines()[0] if proc.stdout else "gcc"


def load_pre_hashes(kind: str) -> dict[str, str]:
    """Return {source: sha1_hex} from BOF3_PRE_HASHES when set and caching is enabled."""
    if os.environ.get("BOF3_CC_CACHE") == "0":
        return {}
    path = os.environ.get("BOF3_PRE_HASHES")
    if not path:
        return {}
    file = Path(path)
    if not file.is_file():
        return {}
    try:
        data = json.loads(file.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return {}
    table = data.get(kind)
    return table if isinstance(table, dict) else {}


def _hash_psx(flags: list[str], source: str) -> tuple[str, str]:
    cc_dir = ROOT / PSX_COMPILER
    proc = subprocess.run(
        [
            str(cc_dir / "gcc"),
            f"-B{cc_dir}/",
            "-E",
            *flags,
            f"-I{Path(source).parent}",
            source,
        ],
        capture_output=True,
        check=False,
        cwd=ROOT,
    )
    return source, hashlib.sha1(proc.stdout).hexdigest()


def _hash_c32(flags: tuple[str, ...], source: str) -> tuple[str, str]:
    proc = subprocess.run(
        [*flags, f"-I{Path(source).parent}", "-E", source],
        capture_output=True,
        check=False,
        cwd=ROOT,
    )
    return source, hashlib.sha1(proc.stdout).hexdigest()


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--plain-flags", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument(
        "--jobs",
        type=int,
        default=int(os.environ.get("HEAVY_JOBS", 0)) or os.cpu_count() or 4,
    )
    args = parser.parse_args(argv)
    sources = tracked_sources()
    result: dict[str, dict[str, str]] = {"psx": {}, "c32": {}}
    jobs = max(1, args.jobs)
    if (ROOT / PSX_COMPILER / "gcc").is_file() and args.plain_flags.is_file():
        flags = [f for f in args.plain_flags.read_text().split() if f != "-gcoff"]
        with ThreadPoolExecutor(jobs) as pool:
            result["psx"] = dict(pool.map(lambda s: _hash_psx(flags, s), sources))
    if has_c32_gcc():
        c32_flags = _c32_flags()
        with ThreadPoolExecutor(jobs) as pool:
            result["c32"] = dict(pool.map(lambda s: _hash_c32(c32_flags, s), sources))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
