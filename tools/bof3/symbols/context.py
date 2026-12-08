"""The checkout and shared helpers for symbol renames."""

from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path

from bof3.adapters.git import git
from bof3.core.paths import ROOT
from bof3.errors import SymbolError
from bof3.resolve.ids import source_folder


@dataclass
class Context:
    """The checkout root used by symbol operations."""

    root: Path = ROOT

    def git(
        self, *args: str, check: bool = True, env: dict[str, str] | None = None
    ) -> str:
        return git(*args, root=self.root, check=check, env=env)


RESIDENT = ("exe/slus_004_22", "emi/etc/game/00")
DEFAULT_SCOPE = ("src", "include", "config", "docs", "asm")


def grep_files(ctx: Context, word: str, scope: list[str]) -> list[str]:
    """Return the tracked files under ``scope`` that hold ``word`` as a whole word."""
    names = ctx.git(
        "grep",
        "-l",
        "-z",
        "-w",
        "-e",
        word,
        "--",
        *scope,
        check=False,
    )
    return [name for name in names.split("\0") if name]


def tables_with(text: str, name: str) -> list[str]:
    """Return the images whose table has a row ``name``."""
    images, image = [], ""
    for line in text.split("\n"):
        if line.startswith('["'):
            image = line[2:-2]
        elif line.startswith(name + " = "):
            images.append(image)
    return images


def local_scope(ctx: Context, images: list[str]) -> list[str]:
    """Return the folders that belong to the images."""
    folders = [
        f
        for image in images
        for f in (f"src/{source_folder(image)}", f"config/{image}")
    ]
    missing = [f for f in folders if not (ctx.root / f).is_dir()]
    if missing:
        raise SymbolError(f"symbol: no such folder {', '.join(missing)}")
    return folders
