"""Run ``tools/match.sh``."""

from __future__ import annotations

import os
import subprocess
from pathlib import Path

from bof3.match import MatchResult


def run_match(
    root: Path,
    *args: str,
    cand_out: Path | None = None,
    merged: bool = False,
    source: Path | None = None,
) -> MatchResult:
    """Run ``match.sh`` on its tracked source or an isolated replacement."""
    env = None
    if cand_out is not None or source is not None:
        env = os.environ.copy()
        if cand_out is not None:
            env["MATCH_CAND_OUT"] = str(cand_out)
        if source is not None:
            env["MATCH_SRC"] = str(source.resolve())
    result = subprocess.run(
        ["sh", "tools/match.sh", *args],
        cwd=root,
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT if merged else subprocess.PIPE,
        text=True,
        check=False,
    )
    return MatchResult(result.returncode, result.stdout + (result.stderr or ""))
