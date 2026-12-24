"""Consolidated unit tests for layout ownership, signatures, sources, and CI change checks."""

from __future__ import annotations

import subprocess
from pathlib import Path
from unittest.mock import patch

import pytest

from bof3.link.symbols import Entry
from checks.ci_changes import docs_only, prose_edits
from checks.layout_ownership import check_image
from checks.sources import find_members, images, orphans
from harness import cparse as decls


def test_layout_ownership_catches_unowned_gap_and_overlap() -> None:
    rows = [
        Entry(name="a", addr=0x8012C000, type="u32", size=0x10),
        Entry(name="b", addr=0x8012C030, type="u32", size=0x10),
        Entry(name="c", addr=0x8012C03C, type="u32", size=0x4),
        Entry(name="d", addr=0x8017F900, type="u32", size=None),
    ]
    findings, _ = check_image("exe/slus_004_22", rows)
    kinds = sorted(f.kind for f in findings)
    assert kinds == ["gap", "nosize", "overlap"]
    gap = next(f for f in findings if f.kind == "gap")
    assert gap.size == 0x20
    assert gap.after == "a"
    assert gap.before == "b"
    overlap = next(f for f in findings if f.kind == "overlap")
    assert overlap.size == 4
    assert overlap.after == "b"
    assert overlap.before == "c"


_SIG_ENGINE = "src/engine/slus/f.c"
_SIG_HEADER = "src/overlays/area/area001/13/area001_13.h"
_SIG_UNIT = "src/overlays/area/area001/13/g.c"


def _sig_rows(files: dict[str, str]) -> list[decls.Problem]:
    return decls.signature_rows(decls.Tree(files))


def _sig_tree(
    proto: str, definition: str = "MATCH void f(s32 x, u8 y) {\n}\n"
) -> dict[str, str]:
    return {
        _SIG_ENGINE: definition,
        _SIG_HEADER: proto + "\n",
        _SIG_UNIT: '#include "overlays/area/area001/13/area001_13.h"\nvoid g(void) {\n}\n',
    }


def test_a_prototype_with_other_types_is_a_fault() -> None:
    found = _sig_rows(_sig_tree("void f(s32 x, s32 y);"))
    assert [(r.name, r.file, r.line) for r in found] == [("f", _SIG_HEADER, 1)]
    assert "void(s32, s32) vs void(s32, u8)" in found[0].detail


def test_a_sig_kept_comment_keeps_one_prototype() -> None:
    kept = "/* sig-kept: the retail callers pass words. */\nvoid f(s32 x, s32 y);"
    assert _sig_rows(_sig_tree(kept)) == []
    far = "/* sig-kept: stale. */\n\n\nvoid f(s32 x, s32 y);"
    assert len(_sig_rows(_sig_tree(far))) == 1


def test_the_definition_of_the_same_image_owns_the_prototype() -> None:
    files = _sig_tree("void f(s32 x, s32 y);", "")
    files["src/overlays/area/area001/13/f.c"] = "MATCH void f(s32 x, u8 y) {\n}\n"
    assert [r.name for r in _sig_rows(files)] == ["f"]


_IMAGES = {
    "overlays/plchar/plp278/00": (
        "config/emi/plchar/plp278/00/splat.yaml",
        {"PlChar_FieldTask", "D_801CE400"},
    )
}


def test_a_source_no_row_names_is_reported_with_its_layout() -> None:
    found = orphans(["src/overlays/plchar/plp278/00/func_801CFAA8.c"], _IMAGES)
    assert found == [
        (
            "src/overlays/plchar/plp278/00/func_801CFAA8.c",
            "config/emi/plchar/plp278/00/splat.yaml",
        )
    ]


def test_a_source_a_unit_includes_counts_as_named(tmp_path: Path) -> None:
    layout = tmp_path / "config/emi/test/arc/00/splat.yaml"
    layout.parent.mkdir(parents=True)
    layout.write_text(
        "options:\n  src_path: src/overlays/test/arc/00\n"
        "segments:\n"
        "  - type: code\n"
        "    start: 0\n"
        "    subsegments:\n"
        "      - [0x0, c, arc_00]\n"
    )
    unit = tmp_path / "src/overlays/test/arc/00/arc_00.c"
    unit.parent.mkdir(parents=True)
    unit.write_text('#include "arc_00.h"\n#include "first.c"\n#include "second.c"\n')
    assert images(tmp_path) == {
        "overlays/test/arc/00": (
            "config/emi/test/arc/00/splat.yaml",
            {"arc_00", "first", "second"},
        )
    }


def test_a_typedef_enum_member_fails() -> None:
    text = (
        "typedef enum Kind { K_A, K_B } Kind;\n"
        "typedef struct S {\n    s32 a;\n    Kind kind;\n} S;\n"
    )
    assert find_members({"a.h": text}) == [("a.h", 4)]


_BASE = "a" * 40
_META = b":100644 100644 " + b"a" * 40 + b" " + b"b" * 40 + b" M\0"
_README = _META + b"README.md\0"


def test_only_regular_prose_edits() -> None:
    assert prose_edits(_README + _META + b"docs/units.md\0")
    for raw in (
        b"",
        _README[:-1],
        _README + b"broken\0",
        _README.replace(b"100644", b"120000"),
        _README.replace(b"100644", b"100755", 1),
        _README.replace(b" M", b" A"),
        _README.replace(b" M", b" D"),
        _README.replace(b" M", b" R100") + b"docs/layout.md\0",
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
    assert not prose_edits(_README + _META + path + b"\0")


def test_missing_base_or_diff_failure_never_skips_checks() -> None:
    with patch("checks.ci_changes.subprocess.run") as run:
        for base in ("", "0" * 40, "HEAD", "--help"):
            assert not docs_only(base)
        run.assert_not_called()
        ok = subprocess.CompletedProcess([], 0, stdout=_README)
        failed = subprocess.CompletedProcess([], 128, stdout=_README)
        run.side_effect = [failed, ok, failed, ok, ok]
        assert not docs_only(_BASE)
        assert not docs_only(_BASE)
        assert docs_only(_BASE)
        diff = run.call_args.args[0]
        assert "--no-renames" in diff and "-z" in diff
        assert diff[-3:] == [_BASE, "HEAD", "--"]
