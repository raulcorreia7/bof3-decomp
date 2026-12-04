import os
import subprocess
from pathlib import Path

import pytest

VERIFY = Path(__file__).resolve().parents[2] / ".agents/bin/verify-pr.sh"


def executable(path: Path, body: str) -> None:
    path.write_text("#!/bin/sh\nset -eu\n" + body)
    path.chmod(0o755)


@pytest.mark.parametrize(
    ("fault", "merge", "status", "landed"),
    [
        ("", False, 0, False),
        ("", True, 0, True),
        ("conflict", True, 1, False),
        ("gate", True, 1, False),
        ("headers", True, 1, False),
        ("disc", True, 1, False),
        ("zero_images", True, 1, False),
        ("marker", True, 1, False),
        ("stale_head", True, 1, False),
        ("stale_base", True, 1, False),
        ("ci", True, 1, False),
        ("merge_failed", True, 1, False),
    ],
)
def test_verify_before_landing(
    tmp_path: Path, fault: str, merge: bool, status: int, landed: bool
) -> None:
    (tmp_path / "build/meson").mkdir(parents=True)
    (tmp_path / "build/pre-push").mkdir()
    tools = tmp_path / "tools"
    tools.mkdir()
    executable(
        tools / "git",
        """case "$1 $2" in
        'rev-parse public/main') echo base ;;
        'rev-parse FETCH_HEAD') echo head ;;
        'merge -q') test "$fault" != conflict ;;
        esac\n""",
    )
    executable(
        tools / "pre_push.sh",
        """test "$BOF3_CC_CACHE" = 0 && test "$1" = public/main || exit 1
        [ "$fault" = headers ] || echo 'ok    check-headers'
        [ "$fault" = disc ] || echo 'ok    check'
        count=428; [ "$fault" != zero_images ] || count=0
        echo "check: $count images match" >build/pre-push/check.log
        echo 'pre-push: all checks passed against public/main'
        test "$fault" != gate\n""",
    )
    (tools / "check_markers.py").write_text(
        "import os, sys\nsys.exit(os.environ['fault'] == 'marker')\n"
    )
    executable(
        tools / "gh",
        """case "$2" in
        view) case "$fault" in
              stale_base) echo 'head main newer' ;;
              stale_head) echo 'newer main base' ;;
              *) echo 'head main base' ;; esac ;;
        checks) test "$fault" != ci ;;
        merge) test "$fault" != merge_failed || exit 1
               test "$*" = 'pr merge 7 -R raulcorreia7/bof3-decomp --squash --match-head-commit head'
               touch landed ;;
        *) exit 2 ;; esac\n""",
    )
    args = ["--merge"] if merge else []
    result = subprocess.run(
        [VERIFY, *args, "7", tmp_path],
        env=dict(os.environ, PATH=f"{tools}:{os.environ['PATH']}", fault=fault),
        capture_output=True,
        check=False,
        text=True,
    )
    assert result.returncode == status, result.stdout + result.stderr
    assert (tmp_path / "landed").exists() is landed
