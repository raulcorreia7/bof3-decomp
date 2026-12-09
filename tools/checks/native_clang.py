#!/usr/bin/env python3
"""Compile every emitted native unit under Clang (-fsyntax-only) with strict -Werror flags.

GCC-only native builds miss Clang/macOS hard errors such as
``-Werror=incompatible-pointer-types-discards-qualifiers`` and ``-Werror=return-mismatch``.
Reuses the wrappers already emitted into ``<build-dir>/native`` so there is no configure cost.

Usage: python3 tools/checks/native_clang.py <build-dir>
"""

from __future__ import annotations

import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

FLAGS = (
    "-fsyntax-only",
    "-std=gnu90",
    "-funsigned-char",
    "-DTARGET_PSX=0",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Werror=int-conversion",
    "-Werror=incompatible-pointer-types",
    "-Werror=incompatible-pointer-types-discards-qualifiers",
    "-Werror=return-mismatch",
    "-Werror=return-type",
    "-Werror=implicit-function-declaration",
)


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print("usage: native_clang.py <build-dir>", file=sys.stderr)
        return 2

    clang = shutil.which("clang")
    if not clang:
        print("native-clang: clang not found on PATH; skipping", file=sys.stderr)
        return 0

    root = Path.cwd()
    bld = Path(argv[1]).resolve()
    native_dir = bld / "native"
    sources_tsv = native_dir / "sources.tsv"
    if not sources_tsv.is_file():
        print(f"native-clang: missing {sources_tsv}", file=sys.stderr)
        return 1

    base_cmd = [
        clang,
        *FLAGS,
        f"-I{root / 'src'}",
        f"-I{root / 'include'}",
        f"-I{native_dir}",
        "-isystem",
        str(native_dir / "psyq"),
        "-isystem",
        str(root / "include" / "psyq"),
    ]

    units: list[tuple[str, str]] = []
    for line in sources_tsv.read_text(encoding="utf-8").splitlines():
        if not line.strip():
            continue
        wrapper, unit_dir = line.split("\t", 1)
        wrapper_path = Path(wrapper)
        if not wrapper_path.is_absolute():
            wrapper_path = native_dir / wrapper_path
        units.append((str(wrapper_path), unit_dir))

    def check_one(item: tuple[str, str]) -> tuple[str, str] | None:
        wrapper, unit_dir = item
        cmd = [*base_cmd, f"-I{unit_dir}", wrapper]
        proc = subprocess.run(cmd, capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return wrapper, proc.stderr.strip()
        return None

    workers = os.cpu_count() or 4
    failures: list[tuple[str, str]] = []
    with ThreadPoolExecutor(max_workers=workers) as pool:
        for res in pool.map(check_one, units):
            if res is not None:
                failures.append(res)

    if failures:
        for wrapper, err in failures[:20]:
            print(f"native-clang: FAILED {wrapper}\n{err}", file=sys.stderr)
        print(
            f"native-clang: {len(failures)}/{len(units)} unit(s) failed under Clang",
            file=sys.stderr,
        )
        return 1

    print(f"native-clang: {len(units)} units clean under Clang")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
