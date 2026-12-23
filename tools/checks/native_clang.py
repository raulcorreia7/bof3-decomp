#!/usr/bin/env python3
"""Compile every emitted native unit under Clang (-fsyntax-only) with strict -Werror flags.

GCC-only native builds miss Clang/macOS hard errors such as
``-Werror=incompatible-pointer-types-discards-qualifiers`` and ``-Werror=return-mismatch``.
Reuses the wrappers already emitted into ``<build-dir>/native`` so there is no configure cost.

Usage: python3 tools/checks/native_clang.py <build-dir> [target-triple]

With a target triple, compile freestanding objects without linking a platform runtime.
"""

from __future__ import annotations

import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from harness.direct import DirectCache, compiler_deps, make_watch

_PCH_BLOCK = re.compile(r"\b(?:FAKE_DECL_\w+|ENGINE_LOCAL_DECLS)\b")
_INCLUDE_LINE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)


def _available_cpus() -> int:
    """Return the CPUs this process may run on."""
    count = os.cpu_count() or 1
    try:
        return max(1, min(count, len(os.sched_getaffinity(0))))
    except (AttributeError, OSError):
        return count


def _defines_pch_conflict(path: Path, search_dirs: list[Path], seen: set[Path]) -> bool:
    """Return True if path or a transitively included local header defines FAKE_DECL_* or ENGINE_LOCAL_DECLS."""
    try:
        resolved = path.resolve()
    except OSError:
        return True
    if resolved in seen:
        return False
    seen.add(resolved)
    try:
        text = resolved.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return True
    if _PCH_BLOCK.search(text):
        return True
    for match in _INCLUDE_LINE.finditer(text):
        inc = match.group(1)
        for base in (resolved.parent, *search_dirs):
            cand = base / inc
            if cand.is_file():
                if _defines_pch_conflict(cand, search_dirs, seen):
                    return True
                break
    return False


def main(argv: list[str]) -> int:
    if len(argv) not in (2, 3):
        print("usage: native_clang.py <build-dir> [target-triple]", file=sys.stderr)
        return 2

    target = argv[2] if len(argv) == 3 else None
    clang = shutil.which("clang")
    if not clang:
        if target:
            print("native-clang: cross compilation requires clang", file=sys.stderr)
            return 1
        print("native-clang: clang not found on PATH; skipping", file=sys.stderr)
        return 0

    root = Path(__file__).resolve().parents[2]
    native_dir = Path(argv[1]).resolve() / "native"
    sources = native_dir / "sources.tsv"
    flags = native_dir / "clang.rsp"
    for path in (sources, flags):
        if not path.is_file():
            print(
                f"native-clang: missing {path}, configure CMake first", file=sys.stderr
            )
            return 1

    flags_text = flags.read_text(encoding="utf-8")
    ver = subprocess.run(
        [clang, "--version"], capture_output=True, text=True, check=False
    )
    clang_id = ver.stdout.splitlines()[0] if ver.stdout else "clang"

    base_cmd = [
        clang,
        f"@{flags}",
        "-Isrc",
        "-Iinclude",
        f"-I{native_dir}",
        "-isystem",
        str(native_dir / "psyq"),
    ]
    if target:
        base_cmd += [f"--target={target}", "-ffreestanding", "-nostdlibinc"]
        base_cmd += ["-c", "-o", os.devnull]
    else:
        base_cmd.append("-fsyntax-only")

    units = [
        line.split("\t", 2)
        for line in sources.read_text(encoding="utf-8").splitlines()
        if line.strip()
    ]

    if not units:
        print(f"native-clang: empty source list in {sources}", file=sys.stderr)
        return 1

    use_cache = os.environ.get("BOF3_CC_CACHE") != "0"
    direct = DirectCache(root, "native-clang") if use_cache else None
    misses: list[tuple[list[str], str | None]] = []
    if direct is not None:
        for item in units:
            wrapper, unit_dir, _image = item
            dkey = direct.key(
                [clang, clang_id, flags_text, target or "host", unit_dir, wrapper]
            )
            payload = direct.load(dkey)
            if isinstance(payload, dict) and payload.get("ok") is True:
                continue
            misses.append((item, dkey))
    else:
        misses = [(item, None) for item in units]

    if not misses:
        print(
            f"native-clang: {len(units)} units clean under Clang ({target or 'host'})"
        )
        return 0

    # Leave worker count bounded only by available CPUs or explicit env overrides.
    workers = max(1, _available_cpus())
    for name in ("HEAVY_JOBS", "JOBS"):
        value = os.environ.get(name)
        if not value:
            continue
        try:
            limit = int(value)
        except ValueError:
            limit = 1
        workers = min(workers, max(1, limit))

    def remember(
        wrapper_path: Path, unit_dir: str, dkey: str | None, deps: list[str] | None
    ) -> None:
        if direct is None or dkey is None or deps is None:
            return
        watch_args = [
            "-Isrc",
            "-Iinclude",
            f"-I{native_dir}",
            f"-I{unit_dir}",
            "-isystem",
            str(native_dir / "psyq"),
        ]
        direct.store(
            dkey,
            {"ok": True},
            make_watch(root, str(wrapper_path), deps, watch_args),
        )

    def run_misses(pch_path: Path | None) -> list[tuple[str, str]]:
        search_base = [native_dir, root / "src", root / "include"]

        def check_one(entry: tuple[list[str], str | None]) -> tuple[str, str] | None:
            item, dkey = entry
            wrapper, unit_dir, _image = item
            wrapper_path = native_dir / wrapper
            cmd = [*base_cmd, f"-I{unit_dir}"]
            used_pch = False
            if pch_path is not None and not _defines_pch_conflict(
                wrapper_path, [Path(unit_dir), *search_base], set()
            ):
                cmd += ["-include-pch", str(pch_path)]
                used_pch = True
            cmd.append(str(wrapper_path))
            proc = subprocess.run(cmd, capture_output=True, text=True, check=False)
            if proc.returncode != 0:
                if used_pch:
                    fallback = [*base_cmd, f"-I{unit_dir}", str(wrapper_path)]
                    proc = subprocess.run(
                        fallback, capture_output=True, text=True, check=False
                    )
                    if proc.returncode == 0:
                        if direct is not None and dkey is not None:
                            deps = compiler_deps(
                                [
                                    clang,
                                    f"@{flags}",
                                    "-Isrc",
                                    "-Iinclude",
                                    f"-I{native_dir}",
                                    f"-I{unit_dir}",
                                    "-isystem",
                                    str(native_dir / "psyq"),
                                ],
                                str(wrapper_path),
                            )
                            remember(wrapper_path, unit_dir, dkey, deps)
                        return None
                return wrapper, proc.stderr.strip()
            if direct is not None and dkey is not None:
                deps = compiler_deps(
                    [
                        clang,
                        f"@{flags}",
                        "-Isrc",
                        "-Iinclude",
                        f"-I{native_dir}",
                        f"-I{unit_dir}",
                        "-isystem",
                        str(native_dir / "psyq"),
                    ],
                    str(wrapper_path),
                )
                remember(wrapper_path, unit_dir, dkey, deps)
            return None

        with ThreadPoolExecutor(max_workers=workers) as pool:
            return [res for res in pool.map(check_one, misses) if res]

    common_h = root / "include" / "common.h"
    if not target and len(misses) > 16 and common_h.is_file():
        with tempfile.TemporaryDirectory(prefix="bof3-clang-pch-") as tmp:
            pch_path = Path(tmp) / "common.h.pch"
            pch_cmd = [
                clang,
                f"@{flags}",
                "-Isrc",
                "-Iinclude",
                f"-I{native_dir}",
                "-isystem",
                str(native_dir / "psyq"),
                "-x",
                "c-header",
                str(common_h),
                "-o",
                str(pch_path),
            ]
            pch_proc = subprocess.run(
                pch_cmd, capture_output=True, text=True, check=False
            )
            failures = run_misses(pch_path if pch_proc.returncode == 0 else None)
    else:
        failures = run_misses(None)

    if failures:
        for wrapper, err in failures[:20]:
            print(f"native-clang: FAILED {wrapper}\n{err}", file=sys.stderr)
        print(
            f"native-clang: {len(failures)}/{len(units)} unit(s) failed under Clang",
            file=sys.stderr,
        )
        return 1

    print(f"native-clang: {len(units)} units clean under Clang ({target or 'host'})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
