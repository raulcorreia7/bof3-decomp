"""Ask Git about a revision range; every tool's Git call goes through here."""

from __future__ import annotations

import os
import subprocess
from pathlib import Path


def _run(
    args: tuple[str, ...],
    root: Path | None,
    check: bool,
    text: bool = True,
    env: dict[str, str] | None = None,
):
    return subprocess.run(
        ["git", *args], cwd=root, capture_output=True, text=text, check=check, env=env
    )


def git(
    *args: str,
    root: Path | None = None,
    check: bool = True,
    env: dict[str, str] | None = None,
) -> str:
    return _run(args, root, check, env=env).stdout


def messages(
    base: str,
    head: str,
    *flags: str,
    root: Path | None = None,
    check: bool = True,
) -> str:
    """Return the commit messages of BASE..HEAD, where the gates read their waiver lines.

    A pull request lands as one squash commit whose message is its body, so CI passes the body in
    ``PR_BODY`` and it stands in for the branch's own messages.
    """
    body = os.environ.get("PR_BODY")
    if body is not None:
        return body
    return git("log", *flags, "--format=%B", f"{base}..{head}", root=root, check=check)


def ok(*args: str, root: Path | None = None) -> bool:
    return _run(args, root, False, text=False).returncode == 0


def merge_base(
    ref: str,
    head: str = "HEAD",
    *,
    root: Path | None = None,
    fallback: str | None = None,
) -> str:
    """Return the commit ``head`` branched from ``ref`` at; ``fallback`` replaces a failure."""
    if fallback is None:
        return git("merge-base", ref, head, root=root).strip()
    return git("merge-base", ref, head, root=root, check=False).strip() or fallback


def changed_files(*args: str, root: Path | None = None) -> list[str]:
    return git("diff", "--name-only", *args, root=root, check=False).split()


def ls_files(*paths: str, root: Path | None = None) -> list[str]:
    return [n for n in git("ls-files", "-z", "--", *paths, root=root).split("\0") if n]


def cat_files(
    rev: str, names: list[str], *, root: Path | None = None
) -> dict[str, str]:
    """Each file at ``rev``, read in one ``git cat-file`` pass; a missing file reads as ``""``."""
    blobs = subprocess.run(
        ["git", "cat-file", "--batch"],
        cwd=root, input="".join(f"{rev}:{n}\n" for n in names).encode(),
        capture_output=True, check=True,
    ).stdout  # fmt: skip
    files, pos = {}, 0
    for name in names:
        eol = blobs.index(b"\n", pos)
        head = blobs[pos:eol].split()
        if head[-1] == b"missing":
            files[name], pos = "", eol + 1
            continue
        size = int(head[-1])
        files[name] = blobs[eol + 1 : eol + 1 + size].decode(errors="ignore")
        pos = eol + 1 + size + 1
    return files


def tree_texts(rev: str, *paths: str, root: Path | None = None) -> dict[str, str]:
    """Each C source and header under ``paths`` at ``rev``."""
    listed = git("ls-tree", "-r", "--name-only", rev, *paths, root=root).split()
    return cat_files(rev, [n for n in listed if n.endswith((".c", ".h"))], root=root)
