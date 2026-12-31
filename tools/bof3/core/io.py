"""Repository paths and atomic I/O helpers."""

from __future__ import annotations

import hashlib
import json
import os
import tempfile
import unicodedata
from collections.abc import Callable, Hashable, Iterable
from dataclasses import dataclass
from pathlib import Path, PurePosixPath
from typing import Any, TypeGuard

from bof3.core.paths import ROOT

_FILE_MEMO: dict[tuple, Any] = {}


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def file_digest(path: Path, algorithm: str) -> str:
    """The hex digest of the file at ``path``."""
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, algorithm).hexdigest()


def file_stamp(path: Path) -> tuple[int, int] | None:
    """``(mtime_ns, size)`` of ``path``, or None when it is missing."""
    try:
        stat = path.stat()
    except OSError:
        return None
    return (stat.st_mtime_ns, stat.st_size)


def file_memo[T](
    kind: str, paths: Iterable[Path], extra: Hashable, compute: Callable[[], T]
) -> T:
    """Process-local memo of ``compute()`` keyed on ``kind``, ``extra`` and the stamp of ``paths``."""
    paths = tuple(paths)
    key = (kind, extra, tuple((str(p), file_stamp(p)) for p in paths))
    try:
        return _FILE_MEMO[key]
    except KeyError:
        value = _FILE_MEMO[key] = compute()
        return value


@dataclass(frozen=True)
class RepoLayout:
    """The resolved repository root."""

    root: Path


def repo_layout(root: Path | None = None) -> RepoLayout:
    return RepoLayout((root or ROOT).resolve())


def read_json(path: Path) -> dict[str, Any]:
    """Return the JSON object stored at ``path``."""
    payload = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(payload, dict):
        raise ValueError(f"expected a JSON object in {path}")
    return payload


def is_safe_relative_path(value: object) -> TypeGuard[str]:
    """Return whether ``value`` is a plain, lexically safe relative path."""
    if not isinstance(value, str) or not value or "\\" in value:
        return False
    path = PurePosixPath(value)
    if (
        path.is_absolute()
        or not path.parts
        or path.as_posix() != value
        or ".." in path.parts
    ):
        return False
    return not any(
        character == "\x00"
        or unicodedata.category(character) in {"Cc", "Zl", "Zp"}
        or 0xD800 <= ord(character) <= 0xDFFF
        for character in value
    )


def write_atomic(path: Path, data: str | bytes) -> None:
    """Write ``data`` to ``path`` atomically via a same-directory temp file."""
    if isinstance(data, str):
        data = data.encode("utf-8")
    path.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary_name = tempfile.mkstemp(
        dir=path.parent, prefix=f".{path.name}.", suffix=".tmp"
    )
    temporary = Path(temporary_name)
    try:
        with os.fdopen(descriptor, "wb") as stream:
            stream.write(data)
        temporary.replace(path)
    except BaseException:
        temporary.unlink(missing_ok=True)
        raise
