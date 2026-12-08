#!/usr/bin/env python3
"""`check-plain`: every C source compiles as plain C, without MATCHING.

The matching helpers in include/match/match.h compile away there, so this proves the sources do not
depend on them. A source whose plain preprocessed text has compiled before is skipped, so a header
change recompiles only its users and every worktree shares the result.

Usage: tools/check_plain.py FLAGS [JOBS]
"""

from __future__ import annotations

import hashlib
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from bof3.core.paths import ROOT
from pre_hash import PSX_COMPILER, load_pre_hashes, tracked_sources


def check_unit(
    tool: str,
    flags: list[str],
    pre_flags: list[str],
    cache: Path | None,
    pre_hash: str | None,
    source: str,
) -> tuple[str, bool, str]:
    """Return (source, compiled, error_output)."""
    cc_dir = ROOT / PSX_COMPILER
    cc = [str(cc_dir / "gcc"), f"-B{cc_dir}/"]
    inc = f"-I{Path(source).parent}"
    key_path: Path | None = None
    if cache is not None:
        if pre_hash is None:
            pre = subprocess.run(
                [*cc, "-E", *pre_flags, inc, source],
                capture_output=True,
                check=False,
                cwd=ROOT,
            )
            pre_hash = hashlib.sha1(pre.stdout).hexdigest()
        key = hashlib.sha1(
            f"plain2\0{tool}\0{' '.join(flags)}\0{pre_hash}".encode()
        ).hexdigest()
        key_path = cache / key
        if key_path.is_file():
            key_path.touch()
            return source, False, ""
    proc = subprocess.run(
        [*cc, "-S", "-o", "/dev/null", *flags, inc, source],
        capture_output=True,
        text=True,
        check=False,
        cwd=ROOT,
    )
    if proc.returncode == 0:
        if key_path is not None:
            key_path.touch()
        return source, True, ""
    out = proc.stdout + proc.stderr
    lines = [ln for ln in out.splitlines() if "warning" not in ln]
    return source, False, f"check-plain: {source} does not compile\n" + "\n".join(lines)


def main(argv: list[str]) -> int:
    if argv[:1] in (["-h"], ["--help"]):
        print(__doc__.strip())
        return 0
    cc_dir = ROOT / PSX_COMPILER
    if not (cc_dir / "gcc").is_file():
        print(
            f"check-plain: {PSX_COMPILER} is missing (run tools/setup.sh)",
            file=sys.stderr,
        )
        return 1
    if not argv or not Path(argv[0]).is_file():
        flag_arg = argv[0] if argv else ""
        print(
            f"check-plain: {flag_arg} is missing; run cmake -G Ninja -B build/cmake -S .",
            file=sys.stderr,
        )
        return 1
    flags = Path(argv[0]).read_text(encoding="utf-8").split()
    pre_flags = [f for f in flags if f != "-gcoff"]
    if len(argv) > 1:
        jobs = max(1, int(argv[1]))
    else:
        jobs = int(os.environ.get("HEAVY_JOBS", 0)) or max(
            1, (os.cpu_count() or 4) // 4
        )
    cache: Path | None = None
    if os.environ.get("BOF3_CC_CACHE") != "0":
        cache = (
            Path(os.environ.get("BOF3_CC_CACHE_DIR", Path.home() / ".cache/bof3-cc"))
            / "plain"
        )
        cache.mkdir(parents=True, exist_ok=True)
    tool = hashlib.sha1(
        (cc_dir / "gcc").read_bytes() + (cc_dir / "cc1").read_bytes()
    ).hexdigest()
    pre_hashes = load_pre_hashes("psx") if cache is not None else {}
    sources = tracked_sources()
    with ThreadPoolExecutor(jobs) as pool:
        results = list(
            pool.map(
                lambda s: check_unit(
                    tool, flags, pre_flags, cache, pre_hashes.get(s), s
                ),
                sources,
            )
        )
    errors = [err for _, _, err in results if err]
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    compiled = sum(1 for _, did, _ in results if did)
    print(
        f"check-plain: {len(sources)} sources compile without MATCHING ({compiled} compiled)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
