from __future__ import annotations

import subprocess
from unittest.mock import patch

import pytest

from checks.ci_changes import docs_only, prose_edits

BASE = "a" * 40
META = b":100644 100644 " + b"a" * 40 + b" " + b"b" * 40 + b" M\0"
README = META + b"README.md\0"


def test_only_regular_prose_edits() -> None:
    assert prose_edits(README + META + b"docs/units.md\0")
    for raw in (
        b"",
        README[:-1],
        README + b"broken\0",
        README.replace(b"100644", b"120000"),
        README.replace(b"100644", b"100755", 1),
        README.replace(b" M", b" A"),
        README.replace(b" M", b" D"),
        README.replace(b" M", b" R100") + b"docs/layout.md\0",
    ):
        assert not prose_edits(raw)


@pytest.mark.parametrize(
    "path",
    [
        b"src/main.c",
        b"include/types.h",
        b"tools/README.md",
        b"tools/setup.sh",
        b"docs/subsystems.md",
        b"docs/new.md",
        b"docs/generate.py",
        b".github/workflows/ci.yml",
        b"CMakeLists.txt",
        b"README.md\ndocs/units.md",
        b"unknown",
    ],
)
def test_mixed_changes_need_all_checks(path: bytes) -> None:
    assert not prose_edits(README + META + path + b"\0")


def test_missing_base_or_diff_failure_never_skips_checks() -> None:
    with patch("checks.ci_changes.subprocess.run") as run:
        for base in ("", "0" * 40, "HEAD", "--help"):
            assert not docs_only(base)
        run.assert_not_called()
        ok = subprocess.CompletedProcess([], 0, stdout=README)
        failed = subprocess.CompletedProcess([], 128, stdout=README)
        run.side_effect = [failed, ok, failed, ok, ok]
        assert not docs_only(BASE)
        assert not docs_only(BASE)
        assert docs_only(BASE)
        diff = run.call_args.args[0]
        assert "--no-renames" in diff and "-z" in diff
        assert diff[-3:] == [BASE, "HEAD", "--"]
