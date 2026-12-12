"""Only ordinary edits to reviewed prose files qualify for the docs-only CI path."""

from __future__ import annotations

import re
import subprocess
import sys

# Keep generated tables (docs/subsystems.md), tool contracts and new paths on full CI.
PROSE = {
    b"README.md",
    b"CONTRIBUTING.md",
    b"docs/README.md",
    b"docs/area-program.md",
    b"docs/conventions.md",
    b"docs/layout.md",
    b"docs/matching.md",
    b"docs/naming.md",
    b"docs/portability.md",
    b"docs/reproduce.md",
    b"docs/toolchain.md",
    b"docs/units.md",
}


def prose_edits(raw: bytes) -> bool:
    """Parse git diff --raw -z --no-renames, including the mode on each side."""
    records = raw.split(b"\0")
    if len(records) < 3 or len(records) % 2 == 0 or records[-1]:
        return False
    for meta, path in zip(records[:-1:2], records[1::2], strict=True):
        if path not in PROSE or not re.fullmatch(
            rb":100644 100644 [0-9a-f]{40} [0-9a-f]{40} M", meta
        ):
            return False
    return True


def docs_only(base: str) -> bool:
    if not re.fullmatch("[0-9a-f]{40}", base) or base == "0" * 40:
        return False
    ancestor = subprocess.run(
        ["git", "merge-base", "--is-ancestor", base, "HEAD"], check=False
    )
    if ancestor.returncode:
        return False
    diff = subprocess.run(
        [
            "git",
            "diff",
            "--raw",
            "-z",
            "--no-abbrev",
            "--no-renames",
            "--ignore-submodules=none",
            base,
            "HEAD",
            "--",
        ],
        stdout=subprocess.PIPE,
        check=False,
    )
    return diff.returncode == 0 and prose_edits(diff.stdout)


if __name__ == "__main__":
    print("docs" if len(sys.argv) == 2 and docs_only(sys.argv[1]) else "full")
