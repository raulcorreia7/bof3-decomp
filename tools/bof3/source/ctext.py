"""C source text helpers shared by the analysis and rename tools."""

from __future__ import annotations

import re
from pathlib import Path

from bof3.adapters.git import ls_files

#: Files the tools read: tracked C and headers under ``src/`` and ``include/``.
SOURCE_DIRS = ("src", "include")


def tracked(root: Path, *paths: str) -> list[str]:
    """Return the tracked files under ``paths`` (default: the C sources), repo-relative."""
    return ls_files(*(paths or SOURCE_DIRS), root=root)


def tracked_c(root: Path) -> list[str]:
    return [name for name in tracked(root) if name.endswith((".c", ".h"))]


def read(root: Path, name: str) -> str:
    return (root / name).read_text(encoding="utf-8", errors="replace")


_MASKED = re.compile(
    r"/\*.*?(?:\*/|\Z)|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"?|'(?:\\.|[^'\\\n])*'?", re.S
)
_NOT_NEWLINE = re.compile(r"[^\n]")


def mask(text: str) -> str:
    """Blank comments, strings and character literals; newlines and length stay."""
    return _MASKED.sub(lambda m: _NOT_NEWLINE.sub(" ", m[0]), text)


def split_args(params: str) -> list[str]:
    """Split a parameter list at its top-level commas; ``void`` and empty give ``[]``."""
    params = params.strip()
    if params in ("", "void"):
        return []
    parts, depth, current = [], 0, ""
    for ch in params:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(current.strip())
            current = ""
        else:
            current += ch
    parts.append(current.strip())
    return parts
