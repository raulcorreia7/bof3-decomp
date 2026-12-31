"""The failures the core reports; a tool's ``main`` turns one into a message and an exit code."""

from __future__ import annotations

import os
import shutil
import sys
from collections.abc import Callable


class Bof3Error(Exception):
    """A defect the user fixes; the message states the fix."""


class MissingInputError(Bof3Error):
    """A file or build output the work needs is not there."""


class SymbolError(Bof3Error):
    """A symbol verb's input names no row, file, record or target, or a check fails."""


class RenameError(SymbolError):
    """A rename is refused before it changes a file, or fails and is rolled back."""


def run_main(main: Callable[[], int | None]) -> int:
    """Return the exit code of ``main``; a core error prints its message to stderr and is 1."""
    try:
        return main() or 0
    except Bof3Error as error:
        print(error, file=sys.stderr)
        return 1


def bof3_cli_override() -> str | None:
    """Resolve an explicitly selected external BOF3 command."""
    override = os.environ.get("BOF3_CLI")
    if not override:
        return None
    found = shutil.which(override)
    if found is None:
        raise Bof3Error(f"BOF3_CLI is not executable: {override}")
    return found
