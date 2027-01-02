"""Consolidated unit tests for static and gate checks."""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import pytest

from bof3.adapters.config import put_symbols
from bof3.core.paths import ROOT
from bof3.link.symbols import Entry
from checks import (
    addrs,
    alias_offsets,
    branch_hygiene,
    include_layers,
    pr,
)
from checks import markers as check_markers
from checks import matches as check_matches
from checks import psx_plain as rows
from checks.ci_changes import docs_only, prose_edits
from checks.host_c32 import (
    classify,
    family,
    judge,
    judge_compile,
    kept_rows,
    parse,
    sign_only,
)
from checks.layout_ownership import check_image
from checks.linkage import RULES, analyze
from checks.linkage import classify as linkage_classify
from checks.markers import check_hand_units
from checks.markers import check_text as markers_check_text
from checks.port_guards import check_text as port_guards_check_text
from checks.portability import judge as portability_judge
from checks.portability import kept_rows as portability_kept_rows
from checks.portability import scan
from checks.sources import find_members, images, orphans
from harness import cparse as decls

# --- test_check_addrs.py ---

ADDRS_TABLE = '["exe/slus_004_22"]\nBattle_Run = { addr = 0x801D0000 }\n'


def git(root: Path, *args: str) -> str:
    return subprocess.run(
        ["git", *args], cwd=root, capture_output=True, text=True, check=True
    ).stdout.strip()


def _addrs_commit(root: Path, table: str, message: str = "x") -> str:
    put_symbols(root, table)
    git(root, "add", "config/symbols")
    git(
        root,
        "-c",
        "user.name=t",
        "-c",
        "user.email=t@t",
        "commit",
        "-q",
        "--allow-empty",
        "-m",
        message,
    )
    return git(root, "rev-parse", "HEAD")


def _addrs_repo(tmp_path: Path) -> str:
    git(tmp_path, "init", "-q")
    return _addrs_commit(tmp_path, ADDRS_TABLE)


def test_kept_address_passes_when_its_symbol_is_renamed(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    base = _addrs_repo(tmp_path)
    head = _addrs_commit(
        tmp_path,
        '["exe/slus_004_22"]\nBattle_RunRenamed = { addr = 0x801D0000 }\n',
    )
    monkeypatch.chdir(tmp_path)

    assert addrs.main(["addrs.py", base, head]) == 0
    assert (
        capsys.readouterr().out == f"check-addrs: all 1 addresses kept against {base}\n"
    )


def test_lost_address_reports_the_old_symbol_and_alias_fix(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    base = _addrs_repo(tmp_path)
    head = _addrs_commit(
        tmp_path,
        '["exe/slus_004_22"]\nBattle_Run = { addr = 0x801D0004 }\n',
    )
    monkeypatch.chdir(tmp_path)

    assert addrs.main(["addrs.py", base, head]) == 1
    out = capsys.readouterr().out
    assert (
        "exe/slus_004_22: 0x801D0000 (Battle_Run) has no row; "
        "keep it as an alias row naming its new member" in out
    )
    assert f"check-addrs: 1 address(es) lost against {base}" in out


def test_rows_added_after_the_branch_point_are_not_counted_as_lost(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    base = _addrs_repo(tmp_path)
    git(tmp_path, "checkout", "-q", "-b", "ref")
    ref = _addrs_commit(
        tmp_path,
        '["exe/slus_004_22"]\nBattle_Run = { addr = 0x801D0000 }\n'
        "Battle_Extra = { addr = 0x801D0010 }\n",
    )
    git(tmp_path, "checkout", "-q", "-b", "head", base)
    monkeypatch.chdir(tmp_path)

    assert addrs.main(["addrs.py", ref, "head"]) == 0


# --- test_alias_offsets.py ---


@pytest.mark.skipif(shutil.which("clang") is None, reason="clang not installed")
def test_scaled_pointer_alias_is_caught() -> None:
    addr_of = alias_offsets._symbol_addresses(ROOT)
    bad = [
        alias_offsets.AliasSpec(
            "TEST_BAD_BANK",
            0x8014871C,
            "g_SndBankSE",
            addr_of["g_SndBankSE"],
            "(g_SndBankSE + 0x7C)",
        )
    ]
    errors = alias_offsets.check_aliases(
        ROOT, bad, extra_defines=["#define TEST_BAD_BANK (g_SndBankSE + 0x7C)"]
    )
    assert len(errors) == 1
    assert "0x3C10" in errors[0]
    assert "0x7C" in errors[0]


def test_pad_field_alias_macro_is_caught(tmp_path) -> None:
    inc = tmp_path / "include" / "match"
    inc.mkdir(parents=True)
    hdr = inc / "match.h"
    hdr.write_text(
        "#define D_801490CF (&g_UIMessageState.pad_2F)\n"
        "#define D_801490D0 (g_UIMessageState.choice_row_y)\n",
        encoding="utf-8",
    )
    errors = alias_offsets.check_no_pad_alias_macros(tmp_path)
    assert len(errors) == 1
    assert "D_801490CF" in errors[0]
    assert ".pad_2F" in errors[0]


def test_resident_mem_addr_is_caught(tmp_path) -> None:
    inc = tmp_path / "include" / "scenario"
    inc.mkdir(parents=True)
    src = tmp_path / "src"
    src.mkdir(parents=True)
    (inc / "bad.h").write_text(
        "#define RES_BASE 0x80140000u\n"
        "#define BAD_PTR MEM_PTR(u8, RES_BASE)\n"
        "#if defined(TARGET_PSX) && TARGET_PSX\n"
        "#define PSX_ONLY_PTR MEM_PTR(u8, 0x80145E98u)\n"
        "#else\n"
        "#define OK_ARENA MEM_PTR(u8, 0x80010000u)\n"
        "#endif\n",
        encoding="utf-8",
    )
    errors = alias_offsets.check_no_resident_mem_addr(tmp_path)
    assert len(errors) == 1
    assert "0x80140000" in errors[0]


def test_arena_extern_is_caught(tmp_path) -> None:
    inc = tmp_path / "include"
    inc.mkdir(parents=True)
    (tmp_path / "src").mkdir()
    (inc / "bad.h").write_text(
        "extern u16 D_800C1A70;\n"  # a save-image field no image defines
        "/* D_80104001 */\n"
        "extern u8 g_MapByte;\n"  # a map-bundle byte named through its breadcrumb
        "extern u8 D_800C1A40[];\n"  # defined below by an overlay loaded over the save image
        "#if defined(TARGET_PSX) && TARGET_PSX\n"
        "extern u8 D_80104002;\n"
        "#endif\n",
        encoding="utf-8",
    )
    (tmp_path / "src" / "boss.c").write_text(
        "u8 D_800C1A40[12] = {0};\n", encoding="utf-8"
    )
    errors = alias_offsets.check_no_arena_externs(tmp_path)
    assert [e.split(":")[1] for e in errors] == ["1", "3"]


def test_parse_aliases_supports_bss_aliases_header() -> None:
    text = (
        "#if TARGET_PSX\n"
        "#define PARTY_MENU_FLAGS() (PARTY_STATE_PTR->menu_flags)\n"
        "#else\n"
        "#define g_GameAreaId (g_GameArea.area_id)\n"
        "#define D_80148650 (g_MenuStep.step)\n"
        "#endif\n"
    )
    addr_of = {
        "g_GameArea": 0x80143F00,
        "g_GameAreaId": 0x80143F00,
        "g_MenuStep": 0x80148650,
    }
    parsed = alias_offsets.parse_aliases(text, addr_of)
    assert [(a.name, a.owner, a.addr) for a in parsed] == [
        ("g_GameAreaId", "g_GameArea", 0x80143F00),
        ("D_80148650", "g_MenuStep", 0x80148650),
    ]


# --- test_branch_hygiene.py ---

TOOLS = Path(__file__).resolve().parents[1]
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))


def test_hook_guard_with_else_passes(tmp_path: Path) -> None:
    header = tmp_path / "include/hooks/sample.h"
    header.parent.mkdir(parents=True)
    header.write_text(
        "#if !HOOK_PROVIDER_ENABLED\n"
        "#define FOO(x) (x)\n"
        "#else\n"
        "#define FOO(x) HOOK_VALUE(HOOK_FOO, (x))\n"
        "#endif\n",
        encoding="utf-8",
    )
    assert branch_hygiene.check_tree(tmp_path) == []


def test_hook_guard_missing_else_fails(tmp_path: Path) -> None:
    header = tmp_path / "include/hooks/sample.h"
    header.parent.mkdir(parents=True)
    header.write_text(
        "#if HOOK_PROVIDER_ENABLED\n#define FOO(x) HOOK_VALUE(HOOK_FOO, (x))\n#endif\n",
        encoding="utf-8",
    )
    errors = branch_hygiene.check_tree(tmp_path)
    assert len(errors) == 1
    assert "missing #else fallback" in errors[0]


def test_hook_macro_without_include_fails(tmp_path: Path) -> None:
    src = tmp_path / "src/sample.c"
    src.parent.mkdir(parents=True)
    src.write_text("int f(int x) { return HOOK_VALUE(HOOK_X, x); }\n", encoding="utf-8")
    errors = branch_hygiene.check_tree(tmp_path)
    assert len(errors) == 1
    assert "without including a hooks/*.h header" in errors[0]


def test_hook_macro_with_include_or_comment_passes(tmp_path: Path) -> None:
    src_ok = tmp_path / "src/ok.c"
    src_ok.parent.mkdir(parents=True)
    src_ok.write_text(
        '#include "hooks/mods.h"\nint f(int x) { return HOOK_VALUE(HOOK_X, x); }\n',
        encoding="utf-8",
    )
    src_comment = tmp_path / "src/comment.c"
    src_comment.write_text(
        "/* mentions HOOK_VALUE(x) in a comment only */\nint g(void) { return 0; }\n",
        encoding="utf-8",
    )
    assert branch_hygiene.check_tree(tmp_path) == []


def test_diff_scope_flags_unexpected_drift(tmp_path: Path) -> None:
    subprocess.run(["git", "init", "-b", "main"], cwd=tmp_path, check=True)
    subprocess.run(
        ["git", "config", "user.email", "test@example.com"], cwd=tmp_path, check=True
    )
    subprocess.run(["git", "config", "user.name", "Test"], cwd=tmp_path, check=True)
    (tmp_path / "include/hooks").mkdir(parents=True)
    (tmp_path / "include/hooks/mods.h").write_text("int a;\n", encoding="utf-8")
    (tmp_path / "CONTRIBUTING.md").write_text("base\n", encoding="utf-8")
    subprocess.run(["git", "add", "."], cwd=tmp_path, check=True)
    subprocess.run(["git", "commit", "-m", "base"], cwd=tmp_path, check=True)

    (tmp_path / "include/hooks/mods.h").write_text("int b;\n", encoding="utf-8")
    (tmp_path / "CONTRIBUTING.md").write_text("drift\n", encoding="utf-8")
    subprocess.run(["git", "add", "."], cwd=tmp_path, check=True)
    subprocess.run(["git", "commit", "-m", "head"], cwd=tmp_path, check=True)

    errors = branch_hygiene.check_diff_scope(tmp_path, "HEAD~1", "HEAD")
    assert errors == [
        "CONTRIBUTING.md: drifted outside enhanced seam allowlist relative to HEAD~1"
    ]


def test_src_positive_guard_allowed_and_negative_without_else_fails(
    tmp_path: Path,
) -> None:
    src_pos = tmp_path / "src/pos.c"
    src_pos.parent.mkdir(parents=True)
    src_pos.write_text(
        "#if HOOK_PROVIDER_ENABLED\nvoid wrap(void) {}\n#endif\n", encoding="utf-8"
    )
    assert branch_hygiene.check_tree(tmp_path) == []

    src_neg = tmp_path / "src/neg.c"
    src_neg.write_text(
        "#if !HOOK_PROVIDER_ENABLED\nvoid only_retail(void) {}\n#endif\n",
        encoding="utf-8",
    )
    errors = branch_hygiene.check_tree(tmp_path)
    assert len(errors) == 1
    assert "neg.c:1" in errors[0]


def test_src_local_header_including_hooks_passes(tmp_path: Path) -> None:
    src = tmp_path / "src/area/a.c"
    src.parent.mkdir(parents=True)
    (src.parent / "local.h").write_text('#include "hooks/mods.h"\n', encoding="utf-8")
    src.write_text(
        '#include "local.h"\nint f(int x) { return HOOK_CAP(stat, x); }\n',
        encoding="utf-8",
    )
    assert branch_hygiene.check_tree(tmp_path) == []


# --- test_check_hazards.py ---

STDERR = """\
src/a.c: In function 'f':
src/a.c:5:3: warning: control reaches end of non-void function [-Wreturn-type]
src/a.c:9:3: warning: cast between incompatible function types from 'void (*)(u8)' to 'void (*)(s32)' [-Wcast-function-type]
src/a.c: At top level:
src/a.c:20:1: warning: cast between incompatible function types from 'u8 (*)(void)' to 's32 (*)(void)' [-Wcast-function-type]
src/a.c: In function 'g':
src/a.c:30:3: warning: 'x' may be used uninitialized [-Wmaybe-uninitialized]
src/a.c:31:3: warning: unused variable [-Wunused-variable]
"""
SITE = ("src/a.c", "f", "return-type")


def test_a_warning_becomes_a_site_of_its_function_and_class() -> None:
    found = parse(STDERR)
    assert set(found) == {
        SITE,
        ("src/a.c", "f", "cast-function-type"),
        ("src/a.c", "-", "cast-function-type"),
        ("src/a.c", "g", "uninitialized"),
    }


def test_inlined_warnings_belong_to_the_function_that_reads_the_values() -> None:
    stderr = "src/a.c: In function 'previous':\n" + "".join(
        "In function 'draw',\n"
        "    inlined from 'update' at src/a.c:5:4:\n"
        f"src/a.c:12:8: warning: '{name}' may be used uninitialized [-Wmaybe-uninitialized]\n"
        "src/a.c: In function 'update':\n"
        for name in ("x", "y")
    )
    assert parse(stderr) == {
        ("src/a.c", "draw", "uninitialized"): [
            "12: 'x' may be used uninitialized",
            "12: 'y' may be used uninitialized",
        ]
    }


def test_a_site_needs_a_row_with_a_reason() -> None:
    found = {SITE: ["5: control reaches end"]}
    hits, _ = judge(found, "")
    assert len(hits) == 1 and "return-type" in hits[0]
    hits, notes = judge(
        found,
        '[[kept]]\nfile = "src/a.c"\nname = "f"\nkind = "return-type"\nreason = "callers read v0"\n',
    )
    assert not hits and notes == ["kept other: 1 sites"]
    hits, _ = judge(
        found,
        '[[kept]]\nfile = "src/a.c"\nname = "f"\nkind = "return-type"\nreason = ""\n',
    )
    assert any("no reason" in h for h in hits)


def test_a_row_for_a_site_that_no_longer_warns_is_stale() -> None:
    hits, _ = judge(
        {},
        '[[kept]]\nfile = "src/a.c"\nname = "f"\nkind = "return-type"\nreason = "why"\n',
    )
    assert "stale row" in hits[0]


def test_pending_rows_are_listed_by_family() -> None:
    found = {("src/overlays/area/area001/a.c", "f", "return-type"): ["1: x"]}
    row = '[[kept]]\nfile = "src/overlays/area/area001/a.c"\nname = "f"\nkind = "return-type"\nreason = "pending area: x"\n'
    hits, notes = judge(found, row)
    assert not hits and notes == ["pending area: 1 sites"]


def test_family_names_the_overlay_or_the_engine() -> None:
    assert family("src/overlays/plchar/plp034/00/a.c") == "plchar"
    assert family("src/engine/ui/a.c") == "engine"
    assert kept_rows(
        '# c\n\n[[kept]]\nfile = "f"\nname = "g"\nkind = "c"\nreason = "r"\n'
    )[0] == {("f", "g", "c"): "r"}


def test_a_cast_that_differs_only_in_signedness_is_no_site() -> None:
    gcc13 = (
        "src/a.c: In function 'f':\n"
        "src/a.c:8:3: warning: cast between incompatible function types from 'void (*)(s8)' "
        "{aka 'void (*)(signed char)'} to 'void (*)(u8)' {aka 'void (*)(unsigned char)'} "
        "[-Wcast-function-type]\n"
        "src/a.c:9:3: warning: cast between incompatible function types from 'void (*)(u16,  u16,  s32)' "
        "{aka 'void (*)(short unsigned int,  short unsigned int,  int)'} to 'void (*)(s16,  u16,  s32)' "
        "{aka 'void (*)(short int,  short unsigned int,  int)'} [-Wcast-function-type]\n"
    )
    assert parse(gcc13) == {}
    assert not sign_only("from 'void (*)(u8)' to 'void (*)(s32)'")
    assert not sign_only("from 'u8 (*)(void)' to 'void (*)(void)'")
    assert sign_only("from 'void (*)(u8)' to 'void (*)(s8)'")
    assert not sign_only("from 's16 (*)(void)' to 'u16 (*)(void)'")
    assert not sign_only("from 'short int (*)(void)' to 'short unsigned int (*)(void)'")
    assert sign_only("from 's16 (*)(u8)' to 's16 (*)(s8)'")


def test_an_argument_pointer_mismatch_and_an_implicit_call_are_sites_an_assignment_is_not() -> (
    None
):
    err = (
        "src/a.c: In function 'f':\n"
        "src/a.c:3:3: warning: passing argument 1 of 'g' from incompatible pointer type [-Wincompatible-pointer-types]\n"
        "src/a.c:4:3: warning: assignment to 'int *' from incompatible pointer type 'char *' [-Wincompatible-pointer-types]\n"
        "src/a.c:5:3: warning: implicit declaration of function 'h' [-Wimplicit-function-declaration]\n"
        "include/platform/psx/psyq/x.h:1:1: warning: implicit declaration of function 'k' [-Wimplicit-function-declaration]\n"
    )
    assert set(parse(err)) == {
        ("src/a.c", "f", "argument-type"),
        ("src/a.c", "f", "implicit-declaration"),
    }


def test_c32_compile_errors_are_classified_and_never_exempted() -> None:
    assert judge_compile({}) == []
    hits = judge_compile(
        {
            "src/a.c": (
                "static-after-extern",
                "static declaration of 'f' follows non-static",
            )
        }
    )
    assert len(hits) == 1 and "src/a.c" in hits[0] and "static-after-extern" in hits[0]
    assert (
        classify("static declaration of ‘f’ follows non-static declaration")
        == "static-after-extern"
    )
    assert classify("lvalue required as left operand of assignment") == "cast-as-lvalue"
    assert classify("conflicting types for ‘f’") == "conflicting-declaration"
    assert classify("something else") == "other"


# --- test_check_linkage.py ---


def hits(
    files: dict[str, str],
    rows: dict[str, set[str]] | None = None,
    images: dict[str, str] | None = None,
):
    found = analyze(files, rows or {}, {}, images or {})
    return {rule: len(found[rule]) for rule in RULES if found[rule]}


def actions(files: dict[str, str], rows=None, images=None) -> dict[str, str]:
    images = images or {name: "img" for name in files if name.endswith(".c")}
    result = linkage_classify(files, rows or {}, {}, images)
    return {r["function"]: r["action"] for r in result}


def test_a_static_definition_with_an_extern_prototype_is_a_hit() -> None:
    files = {
        "src/a.h": "void f(void);\n",
        "src/a.c": '#include "a.h"\nstatic void f(void) {\n}\n',
    }
    assert hits(files) == {"static-vs-header": 1}


def test_a_static_function_used_by_another_unit_is_a_hit() -> None:
    files = {
        "src/a.c": "static void f(void) {\n}\n",
        "src/b.c": "void g(void) {\n    f();\n}\n",
    }
    assert (
        hits(files, images={"src/a.c": "x", "src/b.c": "y"})["static-used-elsewhere"]
        == 1
    )


def test_a_static_function_a_unit_uses_alone_is_clean() -> None:
    files = {"src/a.c": "static void f(void) {\n}\nvoid g(void) {\n    f();\n}\n"}
    assert hits(files) == {}


def test_a_prototype_without_a_body_is_a_hit_unless_the_name_is_an_address() -> None:
    assert hits({"src/a.h": "void Name(void);\nvoid func_80123456(void);\n"}) == {
        "proto-without-body": 1
    }
    assert hits({"src/a.h": "void Name(void);\n"}, rows={"emi/x": {"Name"}}) == {}


def test_a_seam_helper_defined_in_a_hook_macro_satisfies_its_prototype() -> None:
    files = {
        "include/hooks/v.h": (
            "extern void Helper(void);\n"
            "#define DEFINE_HELPERS() \\\n"
            "    PORT_HELPER void Helper(void) { \\\n"
            "    }\n"
        ),
    }
    assert hits(files) == {}


def test_a_call_with_no_visible_prototype_is_a_hit() -> None:
    files = {
        "src/a.c": "void f(void) {\n}\n",
        "src/b.c": "void g(void) {\n    f();\n}\n",
    }
    assert hits(files) == {"no-prototype": 1}
    files["src/b.c"] = '#include "a.h"\n' + files["src/b.c"]
    files["src/a.h"] = "void f(void);\n"
    assert hits(files) == {}


def test_two_headers_with_different_signatures_are_a_hit() -> None:
    files = {
        "src/a.h": "void f(int a);\n",
        "src/b.h": "void f(char a);\n",
        "src/u.c": '#include "a.h"\n#include "b.h"\nvoid f(int a) {\n}\n',
    }
    assert hits(files)["two-signatures"] == 1


def test_a_function_body_in_a_header_is_a_hit_unless_it_is_inline() -> None:
    assert hits({"src/a.h": "void f(void) {\n}\n"})["header-body"] == 1
    assert "header-body" not in hits({"src/a.h": "static inline void f(void) {\n}\n"})


def test_classify_identifies_linkage_actions() -> None:
    assert (
        actions({"src/a.c": "void f(void) {\n}\nvoid g(void) {\n    f();\n}\n"})["f"]
        == "should-be-static"
    )
    assert (
        actions(
            {
                "src/a.c": "void f(void) {\n}\n",
                "src/b.c": "void f(void);\nvoid g(void) {\n    f();\n}\n",
            }
        )["f"]
        == "local-extern"
    )
    assert (
        actions(
            {
                "src/a.h": "void f(void);\n",
                "src/a.c": '#include "a.h"\nvoid f(void) {\n}\n',
            }
        )["f"]
        == "unused-export"
    )
    assert actions({"src/a.c": "void f(void) {\n}\n"})["f"] == "unreferenced"
    assert (
        actions(
            {
                "src/a.h": "void f();\n",
                "src/a.c": '#include "a.h"\nvoid f(void) {\n}\n',
                "src/b.c": '#include "a.h"\nvoid g(void) {\n    f();\n}\n',
            }
        )["f"]
        == "implicit-proto"
    )


# --- test_check_markers.py ---


def problems(text: str) -> list[str]:
    return [v.problem for v in markers_check_text(text)]


def test_an_unmarked_definition_fails() -> None:
    assert problems("void f(void) {\n}\n") == [
        "no marker; a definition needs exactly one"
    ]


def test_the_marker_must_come_first_and_only_once() -> None:
    assert problems("static MATCH void f(void) {\n}\n") == [
        "the marker must be the first token of the definition"
    ]
    assert problems("MATCH MATCH void f(void) {\n}\n") == [
        "2 markers; a definition needs exactly one"
    ]


def test_braces_in_comments_strings_and_macros_do_not_count() -> None:
    text = (
        "#define BODY { if (x) { y(); } }\n"
        "/* void ghost(void) { */\n"
        "MATCH void f(void) {\n    g(\"}\", '{');\n}\n"
    )
    assert problems(text) == []


def test_a_draft_needs_its_ifdef_and_a_match_may_not_sit_in_it() -> None:
    draft = "#ifdef NON_MATCHING\nNON_MATCHING void f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
    assert problems(draft) == []
    assert problems("NON_MATCHING void f(void) {\n}\n") == [
        "NON_MATCHING outside `#ifdef NON_MATCHING`"
    ]
    assert problems(draft.replace("NON_MATCHING void", "MATCH void")) == [
        "MATCH inside a draft switch"
    ]


HAND = "#if USE_ASM\nINCLUDE_ASM(f);\n#else\nvoid f(void) {\n}\n#endif\n"


def test_every_hand_file_needs_a_use_asm_model_and_nothing_else_may_have_one() -> None:
    hand = ["asm/exe/x/hand/f.s"]
    assert problems(HAND) == []
    assert check_hand_units(hand, {"a.c": HAND}) == []
    assert [
        v.problem for v in check_hand_units(hand, {"a.c": "INCLUDE_ASM(f);\n"})
    ] == ["hand-written assembly without `#if USE_ASM` C model"]
    assert problems(
        "#if USE_ASM\nMATCH void f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
    ) == ["MATCH inside `#if USE_ASM`"]
    assert problems(HAND.replace("void f", "MATCH void f")) == [
        "MATCH inside `#if USE_ASM`"
    ]
    assert problems(
        "#if USE_ASM\nvoid f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
    ) == ["no marker; a definition needs exactly one"]
    other = HAND.replace("f(", "g(")
    assert [v.problem for v in check_hand_units(hand, {"a.c": HAND + other})] == [
        "C model in `#else` of `#if USE_ASM` with no asm/*/hand/ file"
    ]


def test_a_hand_file_answers_to_the_symbol_it_exports(tmp_path) -> None:
    hand = tmp_path / "asm/exe/x/hand/func_80001000.s"
    hand.parent.mkdir(parents=True)
    hand.write_text(".globl f\nf:\n")
    assert check_hand_units([str(hand)], {"a.c": HAND}) == []
    assert [
        v.problem for v in check_hand_units([str(hand)], {"a.c": "INCLUDE_ASM(f);\n"})
    ] == ["hand-written assembly without `#if USE_ASM` C model"]


def test_attempt_notes_are_rejected() -> None:
    assert problems("/* blocker */\nINCLUDE_ASM(f);\n") == [
        "comment above INCLUDE_ASM; drop it"
    ]
    assert problems("/* First difference: register. */\nMATCH void f(void) {}\n") == [
        "attempt note in a comment; a function is matched"
    ]
    assert problems("/* nonmatching unmeasured: draft. */\n") == [
        "attempt note in a comment; a function is matched"
    ]
    assert problems('MATCH void f(void) { char *s = "First difference:"; }\n') == []


def _land(monkeypatch, tmp_path, capsys, other: str = "") -> int:
    src = tmp_path / "src/a.c"
    src.parent.mkdir(parents=True)
    src.write_text(
        "#ifdef NON_MATCHING\nNON_MATCHING void f(void) {\n}\n#else\nINCLUDE_ASM(f);\n#endif\n"
    )
    sources = ["src/a.c"]
    if other:
        (tmp_path / "src/b.c").write_text(other)
        sources.append("src/b.c")
    added = (
        [("src/a.c", 1, "#ifdef NON_MATCHING")] if not other.startswith("MATCH") else []
    )
    monkeypatch.chdir(tmp_path)
    monkeypatch.setattr(check_markers, "added_lines", lambda ref: added)
    monkeypatch.setattr(check_markers, "tracked_sources", lambda: sources)
    monkeypatch.setattr(check_markers, "tracked_hand_files", lambda: [])
    return check_markers.main(["--diff", "REF"])


def test_the_diff_gate_fails_a_new_draft(monkeypatch, tmp_path, capsys) -> None:
    assert _land(monkeypatch, tmp_path, capsys) == 1
    assert "a draft cannot land" in capsys.readouterr().err


def test_the_diff_gate_fails_an_unmarked_definition_in_any_file(
    monkeypatch, tmp_path, capsys
) -> None:
    assert _land(monkeypatch, tmp_path, capsys, "void g(void) {\n}\n") == 1
    assert "src/b.c:1: g: no marker" in capsys.readouterr().err


def test_the_diff_gate_passes_a_marked_definition_without_a_draft(
    monkeypatch, tmp_path, capsys
) -> None:
    assert _land(monkeypatch, tmp_path, capsys, "MATCH void g(void) {\n}\n") == 0


# --- test_check_matches.py ---

MATCHES_TABLE = '["exe/slus_004_22"]\nOld_Name = { addr = 0x80010000 }\nNew_Name = { addr = 0x80010000 }\n'


def _matches_commit(root: Path, source: str, message: str = "x") -> str:
    (root / "src/engine/slus").mkdir(parents=True, exist_ok=True)
    (root / "src/engine/slus/f.c").write_text(source)
    git = ["git", "-c", "user.name=t", "-c", "user.email=t@t"]
    subprocess.run([*git, "add", "-A"], cwd=root, check=True)
    subprocess.run(
        [*git, "commit", "-q", "--allow-empty", "-m", message], cwd=root, check=True
    )
    return subprocess.run(
        ["git", "rev-parse", "HEAD"],
        cwd=root,
        capture_output=True,
        text=True,
        check=True,
    ).stdout.strip()


def _matches_repo(tmp_path: Path) -> tuple[Path, str]:
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True)
    put_symbols(tmp_path, MATCHES_TABLE)
    return tmp_path, _matches_commit(tmp_path, "MATCH void Old_Name(void) {\n}\n")


def test_a_match_replaced_by_include_asm_is_lost(tmp_path: Path) -> None:
    root, base = _matches_repo(tmp_path)
    head = _matches_commit(root, 'INCLUDE_ASM("x", Old_Name);\n')
    assert check_matches.lost(root, base, head) == [
        "exe/slus_004_22@0x80010000 Old_Name"
    ]
    head = _matches_commit(
        root,
        'INCLUDE_ASM("x", Old_Name);\n',
        "Match-Removed: exe/slus_004_22@0x80010000 gone",
    )
    assert check_matches.lost(root, base, head) == []


def test_the_pull_request_body_stands_in_for_the_commit_messages(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    root, base = _matches_repo(tmp_path)
    waiver = "Match-Removed: exe/slus_004_22@0x80010000 gone"
    head = _matches_commit(root, 'INCLUDE_ASM("x", Old_Name);\n', waiver)
    monkeypatch.setenv("PR_BODY", "## What\n")
    assert check_matches.lost(root, base, head) == [
        "exe/slus_004_22@0x80010000 Old_Name"
    ]
    monkeypatch.setenv("PR_BODY", f"## What\n\n{waiver}\n")
    assert check_matches.lost(root, base, head) == []


def test_a_function_that_starts_earlier_than_was_thought_is_kept(
    tmp_path: Path,
) -> None:
    root, base = _matches_repo(tmp_path)
    put_symbols(
        root,
        '["exe/slus_004_22"]\nWhole = { addr = 0x8000FFF8 }\n'
        "Old_Name = { addr = 0x80010000, alias = true }\n",
    )
    head = _matches_commit(root, "MATCH void Whole(void) {\n}\n")
    assert check_matches.lost(root, base, head) == []


def test_a_function_dropped_behind_a_neighbour_is_lost(tmp_path: Path) -> None:
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True)
    rows = '["exe/slus_004_22"]\nNeighbour = { addr = 0x8000FFF8 }\n'
    put_symbols(tmp_path, rows + "Old_Name = { addr = 0x80010000 }\n")
    base = _matches_commit(
        tmp_path, "MATCH void Neighbour(void) {\n}\nMATCH void Old_Name(void) {\n}\n"
    )
    put_symbols(tmp_path, rows + "Old_Name = { addr = 0x80010000, alias = true }\n")
    head = _matches_commit(tmp_path, "MATCH void Neighbour(void) {\n}\n")
    assert check_matches.lost(tmp_path, base, head) == [
        "exe/slus_004_22@0x80010000 Old_Name"
    ]


def test_a_rename_at_the_same_address_is_kept(tmp_path: Path) -> None:
    root, base = _matches_repo(tmp_path)
    head = _matches_commit(root, "MATCH void New_Name(void) {\n}\n")
    assert check_matches.lost(root, base, head) == []


EXE = "exe/slus_004_22"
GAME = "emi/etc/game/00"
ENGINE_TABLES = (
    f'["{EXE}"]\nSYS_Renamed = {{ addr = 0x8014B9AC }}\n'
    f'["{GAME}"]\nGame_Named = {{ addr = 0x80196000 }}\n'
)
BOTH = (
    "MATCH void func_8014B9AC(void) {\n}\n"
    "MATCH void Game_Named(void) {\n}\n"
    "MATCH void func_80197000(void) {\n}\n"
)


def engine_repo(tmp_path: Path) -> tuple[Path, str]:
    """A module folder shared by both engine images, each with its own address range."""
    subprocess.run(["git", "init", "-q"], cwd=tmp_path, check=True)
    put_symbols(tmp_path, ENGINE_TABLES)
    for image, low, high in (
        (EXE, 0x80096800, 0x8018B1DC),
        (GAME, 0x80195800, 0x801C71C4),
    ):
        splat = tmp_path / "config" / image / "splat.yaml"
        splat.parent.mkdir(parents=True)
        splat.write_text(f"segments:\n    vram: {low:#x}\n    vram: {high:#x}\n")
    return tmp_path, engine_commit(tmp_path, BOTH)


def engine_commit(root: Path, source: str, message: str = "x") -> str:
    (root / "src/engine/sys").mkdir(parents=True, exist_ok=True)
    (root / "src/engine/sys/f.c").write_text(source)
    git = ["git", "-c", "user.name=t", "-c", "user.email=t@t"]
    subprocess.run([*git, "add", "-A"], cwd=root, check=True)
    subprocess.run([*git, "commit", "-q", "-m", message], cwd=root, check=True)
    return subprocess.run(
        ["git", "rev-parse", "HEAD"],
        cwd=root,
        capture_output=True,
        text=True,
        check=True,
    ).stdout.strip()


def test_an_executable_function_renamed_away_from_its_address_name_loses_nothing(
    tmp_path: Path,
) -> None:
    root, base = engine_repo(tmp_path)
    head = engine_commit(root, BOTH.replace("func_8014B9AC", "SYS_Renamed"))
    assert check_matches.lost(root, base, head) == []


def test_a_downgrade_in_the_executable_is_lost(tmp_path: Path) -> None:
    root, base = engine_repo(tmp_path)
    head = engine_commit(
        root,
        BOTH.replace(
            "MATCH void func_8014B9AC(void) {\n}\n",
            'INCLUDE_ASM("x", func_8014B9AC);\n',
        ),
    )
    assert check_matches.lost(root, base, head) == [f"{EXE}@0x8014B9AC func_8014B9AC"]


def test_a_downgrade_in_the_game_image_is_lost(tmp_path: Path) -> None:
    root, base = engine_repo(tmp_path)
    for name, addr in (("func_80197000", 0x80197000), ("Game_Named", 0x80196000)):
        head = engine_commit(
            root,
            BOTH.replace(
                f"MATCH void {name}(void) {{\n}}\n", f'INCLUDE_ASM("x", {name});\n'
            ),
        )
        assert check_matches.lost(root, base, head) == [f"{GAME}@0x{addr:08X} {name}"]


# --- test_check_port_guards.py ---


def test_accepts_clean_single_statement_port_and_initializers() -> None:
    src = """
MATCH void f(void) {
    int arr[4] PORT(= {0});
    PORT(if (x == 0) return;)
    PORT(if (divisor != 0))
    val /= divisor;
    Port_GuardEmiLoadSE(dest, &step, &left, ring, CdGetSector);
}
"""
    assert port_guards_check_text("src/engine/emi/loader/emi.c", src) == []


def test_rejects_multi_statement_and_braced_port_blocks() -> None:
    src = """
MATCH void f(void) {
    PORT(if (1) {
        foo();
        return;
    })
    PORT(x += a; continue;)
    PORT(if (p <= 0) { x = 99; } else)
    x = z / p;
    FIX(if (bad) {
        a = 0;
        return 0;
    })
}
"""
    hits = port_guards_check_text("src/engine/emi/loader/emi.c", src)
    assert len(hits) == 4


def test_exempts_platform_seam_headers_from_macro_check() -> None:
    src = "#define SeamMacro() PORT(if (1) { a(); b(); })\n"
    assert port_guards_check_text("include/platform/port.h", src) == []


def test_requires_provenance_tag_in_platform_and_hooks_headers() -> None:
    bad = """
#ifdef __cplusplus
extern "C" {
#endif
static inline int UntaggedHelper(int x) {
    return x + 1;
}
#ifdef __cplusplus
}
#endif
"""
    hits = port_guards_check_text("include/platform/port.h", bad)
    assert len(hits) == 1
    assert "UntaggedHelper" in hits[0]

    good = """
#ifdef __cplusplus
extern "C" {
#endif
PORT_HELPER static inline int TaggedPort(int x) {
    return x + 1;
}
MOD_HELPER static inline int TaggedMod(int x) {
    return x + 2;
}
#ifdef __cplusplus
}
#endif
"""
    assert port_guards_check_text("include/hooks/bof3_hook_abi.h", good) == []


def test_requires_provenance_tag_under_non_retail_guards_in_src() -> None:
    bad = """
#if !MATCHING
static inline void LocalPortHelper(void) {
}
#endif
#if MATCHING
MATCH void RetailFn(void) {
}
#else
static inline void ElsePortHelper(void) {
}
#endif
"""
    hits = port_guards_check_text("src/engine/emi/loader/emi.c", bad)
    assert len(hits) == 2
    assert "LocalPortHelper" in hits[0]
    assert "ElsePortHelper" in hits[1]

    good = """
#if !MATCHING
FIX_HELPER static inline void LocalFixHelper(void) {
}
#endif
static inline void RetailSharedInline(void) {
}
"""
    assert port_guards_check_text("src/engine/emi/loader/emi.c", good) == []


def test_rejects_misplaced_tag_or_match_conflict() -> None:
    bad = """
static inline PORT_HELPER void LateTag(void) {
}
MATCH PORT_HELPER void BothTags(void) {
}
"""
    hits = port_guards_check_text("include/platform/port.h", bad)
    assert len(hits) == 2


# --- test_check_portability.py ---

SRC = "src/a.c"


@pytest.mark.parametrize(
    ("path", "text", "rule", "count"),
    [
        (SRC, "#include<libcd.h>", "direct-sdk", 1),
        ("src/game/local.h", '#include "platform/psx/psyq/libgte.h"', "direct-sdk", 1),
        ("include/sys/cd.h", '#include "platform/sdk.h"', "direct-sdk", 1),
        (SRC, '#include "platform/platform.h"', "direct-sdk", 0),
        ("include/platform/sdk.h", "#include <libcd.h>", "direct-sdk", 0),
        (SRC, "GFX_AddPrim(layer, 0x10);", "packet-size", 1),
        (SRC, "Area_CellAddPrim(X(a, b), y, 0, sizeof(POLY_FT4));", "packet-size", 0),
        (SRC, "Battle_CellAddPrims(x, y, d, p, 8, 28, 2);", "packet-size", 1),
        (SRC, "#if TARGET_PSX\nint x;\n#endif\n", "conditional", 1),
        (SRC, "#if !TARGET_PSX\nint x;\n#endif\n", "conditional", 1),
        (SRC, "#ifdef MATCHING\nint x;\n#endif\n", "conditional", 1),
        (SRC, "#if defined(BOF3_PORT) || FOO\n#endif\n", "conditional", 1),
        (SRC, "#if PSX_ABI\n", "conditional", 1),
        (SRC, "#if X || \\\n defined(DECOMP_FEATURE_WIDESCREEN)\n", "conditional", 1),
        (SRC, "#if USE_ASM\n#endif\n", "conditional", 0),
        (SRC, "#ifndef FAKE_DECL_X\n#endif\n", "conditional", 0),
        (SRC, "/* #ifdef MATCHING */\n", "conditional", 0),
        (SRC, "#ifndef AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if !defined AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if defined(AVOID_UB) && AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if X\n#elif \\\n AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if X /* AVOID_UB */\n#endif\n", "avoid-ub", 0),
        ("include/match/match.h", "#if TARGET_PSX\n#endif\n", "conditional", 0),
        ("include/match/match.h", "#ifdef MATCHING\n#endif\n", "conditional", 0),
        ("include/match/match.h", "#ifndef PORT_X_HOOK\n#endif\n", "conditional", 1),
        ("include/platform/config.h", "#if TARGET_PSX\n#endif\n", "conditional", 0),
        (
            "include/platform/config.h",
            "#ifndef PORT_X_HOOK\n#endif\n",
            "conditional",
            1,
        ),
        ("include/hooks/hooks.h", "#if TARGET_PSX\n#endif\n", "conditional", 0),
        ("include/hooks/hooks.h", "#ifndef PORT_X_HOOK\n#endif\n", "conditional", 1),
        ("include/match/bss_aliases.h", "#if !TARGET_PSX\n#endif\n", "conditional", 0),
        (
            "include/platform/psx/gpu_types.h",
            "#if TARGET_PSX\n#endif\n",
            "conditional",
            0,
        ),
        (SRC, "u8 x __attribute__((aligned(4)));\n", "dialect", 1),
        (SRC, "u8 x ALIGNED(4);\n", "dialect", 0),
        (SRC, 'asm(".globl x");\n', "dialect", 1),
        (SRC, "int y = ({ 1; });\n", "dialect", 1),
        (SRC, "typeof(x) y;\n", "dialect", 1),
        (SRC, "/* asm( in a comment */\n", "dialect", 0),
        (
            "include/platform/attributes.h",
            "#define ALIGNED(n) __attribute__((aligned(n)))\n",
            "dialect",
            0,
        ),
        (SRC, 'puts("http://x"); p = (u8*)0x1f800044;', "address", 1),
        (SRC, 'puts("0x800E4000 asm( )");', "address", 0),
        (SRC, "#define BAD ((u8*)PSX_ARENA_TEXT)", "address", 1),
        (SRC, "#define BAD ((u8*)0xa0010000)", "address", 1),
        (SRC, "#define CALL(args...) f(args)", "dialect", 1),
        (SRC, "#define CALL(...) f(__VA_ARGS__)", "dialect", 0),
        (SRC, "x = __builtin_ctz(v);", "dialect", 1),
        (SRC, "f = p[-0x71] & 7;\n", "neg-hex-offset", 1),
        (SRC, "f = p[-DIST] & 7;\n", "neg-hex-offset", 0),
        (SRC, "p = (u8*)0x800E4000u;\n", "address", 1),
        (SRC, "f = (Callback)0x80151C00u;\n", "address", 1),
        (SRC, "n = 0x800E4000u + k;\n", "address", 1),
        (SRC, "p = (u16*)(AREA_WORK_AS(u8) + 2);", "address", 0),
        (SRC, "p = MEM_PTR(u8, (u8*)0x800E4000u);", "address", 1),
        (SRC, "p = MEM_PTR(u8, 0x800E4000u);\n", "address", 0),
        (SRC, "v = HW_REF(u32, 0x1F801070u);\n", "address", 0),
        (SRC, "#define AREA_WORK 0x800E4800u\n", "address", 0),
        (SRC, "/* 0x800E4000 */\n", "address", 0),
        (SRC, "x = 0x7FFFFFFF;\n", "address", 0),
        (
            "include/platform/mem.h",
            "#define K 0x1F800000u\n#define Z (u8*)0x80000000u\n",
            "address",
            0,
        ),
    ],
)
def test_scan_counts_each_rule(path: str, text: str, rule: str, count: int) -> None:
    assert scan(path, text)[rule] == count


def test_a_listed_count_must_match_exactly() -> None:
    kept = portability_kept_rows(
        '[[kept]]\nkind = "address"\nfile = "src/a.c"\ncount = 2\nreason = "why"\n'
    )
    assert portability_judge({("address", "src/a.c"): 2}, kept) == []
    assert "new" in portability_judge({("address", "src/a.c"): 3}, kept)[0]
    assert "stale row" in portability_judge({("address", "src/a.c"): 1}, kept)[0]
    assert "stale row" in portability_judge({}, kept)[0]


def test_an_unlisted_violation_and_a_row_without_a_reason_fail() -> None:
    assert "new" in portability_judge({("dialect", "src/b.c"): 1}, {})[0]
    assert (
        "no reason"
        in portability_judge(
            {("dialect", "src/b.c"): 1},
            portability_kept_rows(
                '[[kept]]\nkind = "dialect"\nfile = "src/b.c"\ncount = 1\nreason = ""\n'
            ),
        )[0]
    )


# --- test_check_symbol_rows.py ---

LISTING = """\
gcc2_compiled.:
\t.def\tfake;\t.scl\t13;\t.endef
Local:
\tjal\tBattle_Known
\tjal\tBattle_Renamed
\tlui\t$4,%hi(g_Table+8)
\tlw\t$2,%lo(g_Table+8)($4)
\tjal\tfunc_800AA8FC
\tli\t$2,0x7fff
\t#nop
 #APP
\tlwc2\t$0, 0( $2 );nop
 #NO_APP
\t.word\tL_Jump
\t.comm\tg_Own,4
"""


def test_the_names_an_instruction_references_are_needed() -> None:
    needed, defined = rows.parse_assembly(LISTING)
    assert needed == {
        "Battle_Known",
        "Battle_Renamed",
        "g_Table",
        "func_800AA8FC",
        "L_Jump",
    }
    assert defined == {"Local", "g_Own"}


def test_a_comment_an_inline_assembly_mnemonic_and_a_number_are_not_names() -> None:
    needed, _ = rows.parse_assembly(LISTING)
    assert not needed & {"nop", "lwc2", "x7fff", "li"}


def test_a_name_without_a_row_is_reported_and_an_address_name_is_not(
    monkeypatch,
) -> None:
    monkeypatch.setattr(
        rows.symbols, "link_owners", lambda root, target: [target, "exe/main"]
    )
    tables = {
        "emi/img/00": [SimpleNamespace(name="Battle_Known")],
        "exe/main": [SimpleNamespace(name="Sdk_Call")],
    }
    monkeypatch.setattr(
        rows.symbols, "target_rows", lambda root, target: tables[target]
    )
    monkeypatch.setattr(
        rows, "read_splat", lambda path: ({}, {"segments": [[0, "asm", "AsmOnly"]]})
    )
    root = Path("/nonexistent")
    units = {
        ("emi/img/00", "src/a.c"): (
            {
                "Battle_Known",
                "Sdk_Call",
                "AsmOnly",
                "Battle_Renamed",
                "func_800AA8FC",
                "Local",
            },
            {"Local"},
        )
    }
    monkeypatch.setattr(Path, "is_file", lambda self: True)
    assert rows.missing_rows(root, units) == [
        ("emi/img/00", "Battle_Renamed", "src/a.c")
    ]


def test_build_units_falls_back_to_units_tsv_without_compile_commands(
    tmp_path: Path,
) -> None:
    (tmp_path / "units.tsv").write_text(
        "emi/img/00\tsrc/overlays/img/00/a.c\tbuild/asm/emi/img/00\n"
        "exe/main\tsrc/b.c\tbuild/asm/exe/main\n",
        encoding="utf-8",
    )
    assert rows.build_units(tmp_path / "compile_commands.json", tmp_path) == [
        ("emi/img/00", "src/overlays/img/00/a.c", ("-Isrc/overlays/img/00",)),
        ("exe/main", "src/b.c", ()),
    ]


# --- test_include_layers.py ---

SAMPLE_CONFIG = """\
[layers]
"types.h" = 1
"common" = 2
"platform" = 2
"sys" = 3
"game" = 5

[format]
headers = ["include/sys/emi.h", "include/sys/str.h"]
allowed_includes = ["types.h"]
"""


def _setup(tmp_path: Path, files: dict[str, str]) -> tuple[Path, Path]:
    cfg = tmp_path / "config/include_layers.toml"
    cfg.parent.mkdir(parents=True, exist_ok=True)
    cfg.write_text(SAMPLE_CONFIG, encoding="utf-8")
    inc = tmp_path / "include"
    inc.mkdir(parents=True, exist_ok=True)
    (inc / "types.h").write_text("typedef unsigned int u32;\n", encoding="utf-8")
    for rel, content in files.items():
        path = inc / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")
    return inc, cfg


def test_valid_dag_and_pure_format_header_pass(tmp_path: Path) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "common/util.h": '#include "types.h"\n',
            "sys/emi.h": (
                '#include "types.h"\n'
                "typedef struct EMIEntry { u32 size; } EMIEntry;\n"
                "ASSERT_SIZE(EMIEntry, 4);\n"
            ),
            "sys/str.h": '#include "sys/emi.h"\n',
            "game/state.h": '#include "sys/emi.h"\n#include "common/util.h"\n',
        },
    )
    assert include_layers.check_tree(inc, cfg) == []


def test_upward_and_same_layer_cross_folder_includes_fail(tmp_path: Path) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "common/util.h": '#include "platform/mem.h"\n',
            "platform/mem.h": '#include "types.h"\n',
            "sys/cd.h": '#include "game/state.h"\n',
            "game/state.h": '#include "types.h"\n',
        },
    )
    problems = include_layers.check_tree(inc, cfg)
    assert len(problems) == 2
    assert any("common/util.h" in p and "platform/mem.h" in p for p in problems)
    assert any("sys/cd.h" in p and "game/state.h" in p for p in problems)


def test_unknown_layer_unit_fails(tmp_path: Path) -> None:
    inc, cfg = _setup(tmp_path, {"mystery/foo.h": '#include "types.h"\n'})
    problems = include_layers.check_tree(inc, cfg)
    assert len(problems) == 1
    assert "unknown include layer unit 'mystery'" in problems[0]


def test_format_header_rejects_extra_includes_externs_and_prototypes(
    tmp_path: Path,
) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "common/util.h": '#include "types.h"\n',
            "sys/emi.h": (
                '#include "types.h"\n'
                '#include "common/util.h"\n'
                "extern u32 g_EmiState;\n"
                "void EMI_Init(void);\n"
            ),
        },
    )
    problems = include_layers.check_tree(inc, cfg)
    assert len(problems) == 3
    assert any("format header includes 'common/util.h'" in p for p in problems)
    assert any("declares extern state" in p for p in problems)
    assert any("declares function EMI_Init()" in p for p in problems)


def test_format_header_ignores_comments_and_typedefs(tmp_path: Path) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "sys/emi.h": (
                '#include "types.h"\n'
                '/* extern u32 not_real; void NotAProto(void); #include "bad.h" */\n'
                "typedef void (*Callback)(void);\n"
                "ASSERT_SIZE(Callback, 4);\n"
            ),
        },
    )
    assert include_layers.check_tree(inc, cfg) == []


# --- test_pr.py ---

VALID_BODY = """\
## What

Change the tool.

## Why

Keep the rule visible.

## Checks

- `make test`
"""


def test_valid_title_and_body_pass() -> None:
    assert pr.problems("docs: refresh tool docs", VALID_BODY) == []
    commented = "<!-- Claude -->\n" + VALID_BODY
    assert pr.problems("docs: refresh tool docs", commented) == []
    assert (
        pr.problems(
            "docs: update Claude.md",
            VALID_BODY.replace("Change the tool.", "See Claude.md."),
        )
        == []
    )


@pytest.mark.parametrize(
    "title, body, fragment",
    [
        (
            "docs: refresh tool docs.",
            VALID_BODY,
            "title",
        ),
        (
            "Docs: refresh tool docs",
            VALID_BODY,
            "title",
        ),
        (
            "docs: refresh tool docs",
            "## What\n\nChange.\n\n## Checks\n\n- test\n",
            "body sections",
        ),
        (
            "docs: refresh tool docs",
            "## What\n\n## Why\n\nReason.\n\n## Checks\n\n- test\n",
            "body section What is empty",
        ),
        (
            "docs: refresh tool docs",
            "## What\n\nChange.\n\n## Checks\n\n- test\n\n## Why\n\nReason.\n",
            "body sections",
        ),
    ],
)
def test_invalid_title_or_section_shape_fails(
    title: str, body: str, fragment: str
) -> None:
    assert any(fragment in problem for problem in pr.problems(title, body))


def test_attribution_is_rejected_in_title_and_body() -> None:
    title_problems = pr.problems("fix: add Codex parser", VALID_BODY)
    assert any(
        "title" in problem and "no attribution" in problem for problem in title_problems
    )
    body_problems = pr.problems(
        "docs: refresh tool docs",
        VALID_BODY.replace("Keep the rule visible.", "Generated with Claude Code."),
    )
    assert any(
        "body" in problem and "no attribution" in problem for problem in body_problems
    )


def test_forbidden_dashes_rejected_in_prose_and_allowed_in_code() -> None:
    for bad in ("a \u2014 b", "a \u2013 b", "a -- b"):
        assert pr.problems(
            "docs: refresh tool docs",
            VALID_BODY.replace("Keep the rule visible.", bad),
        )
    assert pr.problems("docs: a \u2014 b", VALID_BODY)
    cli_body = VALID_BODY.replace(
        "Keep the rule visible.",
        "Runs `pytest -- -k foo`.\n\n```sh\nnpm test -- --run\n```\n",
    )
    assert pr.problems("docs: refresh tool docs", cli_body) == []


def test_main_reads_the_pull_request_environment(
    monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    monkeypatch.setenv("PR_TITLE", "docs: refresh tool docs")
    monkeypatch.setenv("PR_BODY", VALID_BODY)
    assert pr.main() == 0
    assert capsys.readouterr().err == ""

    monkeypatch.setenv("PR_TITLE", "bad title.")
    assert pr.main() == 1
    assert "check_pr:" in capsys.readouterr().err


# --- test_tree_checks.py ---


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


# --- test_check_tree.py ---

SCRIPT = ROOT / "tools/check_tree.sh"
SOURCES = ROOT / "tools/checks/sources.py"
PACKAGE = ROOT / "tools/bof3"
HARNESS = ROOT / "tools/harness"


def run_tree(
    repo: Path,
    base_files: dict[str, str],
    change_files: dict[str, str],
    removed: tuple[str, ...] = (),
    message: str = "change",
) -> subprocess.CompletedProcess[str]:
    (repo / "tools/checks").mkdir(parents=True)
    (repo / "tools/check_tree.sh").write_text(SCRIPT.read_text())
    (repo / "tools/checks/__init__.py").write_text("")
    (repo / "tools/checks/sources.py").write_text(SOURCES.read_text())
    shutil.copytree(
        PACKAGE, repo / "tools/bof3", ignore=shutil.ignore_patterns("__pycache__")
    )
    shutil.copytree(
        HARNESS, repo / "tools/harness", ignore=shutil.ignore_patterns("__pycache__")
    )
    # One image whose layout compiles the sources the cases add.
    layout = repo / "config/emi/test/arc/00/splat.yaml"
    layout.parent.mkdir(parents=True)
    layout.write_text(
        "segments:\n"
        "  - type: code\n"
        "    start: 0\n"
        "    subsegments:\n"
        "      - [0x0, c, a]\n"
        "      - [0x4, c, b]\n"
    )

    def git(*args: str) -> None:
        subprocess.run(["git", *args], cwd=repo, check=True, capture_output=True)

    git("init", "-q")
    git("config", "user.email", "t@t")
    git("config", "user.name", "t")
    for name, text in base_files.items():
        path = repo / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
    git("add", ".")
    git("commit", "-qm", "base")
    for name in removed:
        (repo / name).unlink()
    for name, text in change_files.items():
        path = repo / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
    git("add", "-A")
    git("commit", "-qm", message)
    return subprocess.run(
        ["sh", "tools/check_tree.sh", "HEAD~1"],
        cwd=repo,
        check=False,
        capture_output=True,
        text=True,
    )


CASES = [
    (
        "duplicate prototype",
        {"include/a.h": "void f(void);\n"},
        {"src/overlays/test/arc/00/b.h": "void f(void);\n"},
        "duplicate declaration",
    ),
    (
        "header guard",
        {},
        {"include/new.h": "#ifndef WRONG\n#define WRONG\n#endif\n"},
        "header guard",
    ),
    (
        "raw address",
        {},
        {"src/overlays/test/arc/00/a.c": "u32 x = 0x1F800010;\n"},
        "raw address",
    ),
    (
        "register pin",
        {},
        {"src/overlays/test/arc/00/a.c": 'asm("$0");\n'},
        "register pin",
    ),
    (
        "decompiler local",
        {},
        {"src/overlays/test/arc/00/a.c": "s32 temp_a;\n"},
        "decompiler local",
    ),
    (
        "removed lock spelling",
        {},
        {"src/overlays/test/arc/00/a.c": "FAKE_ORDER_LOCK(x = 1);\n"},
        "removed spelling",
    ),
    (
        "old-style definition",
        {},
        {"src/overlays/test/arc/00/a.c": "MATCH void f(x, y)\ns16 x;\ns16 y;\n{\n}\n"},
        "old-style definitions",
    ),
    (
        "old-style definition returning a function pointer",
        {},
        {"src/overlays/test/arc/00/a.c": "MATCH void (*f(x))(void)\ns16 x;\n{\n}\n"},
        "old-style definitions",
    ),
    (
        "task offset",
        {},
        {"src/overlays/test/arc/00/a.c": "u8 *p = ((u8 *)g_Self);\n"},
        "task read by offset",
    ),
    (
        "extern in c file",
        {},
        {"src/overlays/test/arc/00/a.c": "extern int g;\n"},
        "more extern lines in .c files",
    ),
    (
        "relative splat row",
        {},
        {
            "config/emi/test/arc/01/splat.yaml": "segments:\n  - type: code\n    start: 0\n    subsegments:\n      - [0x0, c, ../sound/SND_Init]\n"
        },
        "relative splat rows",
    ),
    (
        "redefine SELF_BYTES",
        {"include/platform/mem.h": "#define A 1\n"},
        {"include/platform/mem.h": "#define A 1\n#define SELF_BYTES ((u8*)g_Self)\n"},
        "task read by offset",
    ),
    (
        "redefine FIELD",
        {"include/platform/mem.h": "#define A 1\n"},
        {
            "include/platform/mem.h": "#define A 1\n#define FIELD(type, base, off) (*(type*)((u8*)(base) + (u32)(off)))\n"
        },
        "removed offset macro",
    ),
    (
        "redefine FIELD_PTR",
        {"include/platform/mem.h": "#define A 1\n"},
        {
            "include/platform/mem.h": "#define A 1\n#define FIELD_PTR(type, base, off) ((type*)((u8*)(base) + (u32)(off)))\n"
        },
        "removed offset macro",
    ),
    (
        "asm label in the matching header",
        {"include/match/match.h": "#define MATCH\n"},
        {"include/match/match.h": 'extern u8 x_byte __asm__("x");\n'},
        "asm labels on declarations",
    ),
]


@pytest.mark.parametrize("name,base,change,message", CASES)
def test_source_rules_on_added_lines(
    tmp_path: Path,
    name: str,
    base: dict[str, str],
    change: dict[str, str],
    message: str,
) -> None:
    result = run_tree(tmp_path, base, change)
    output = result.stdout + result.stderr
    assert result.returncode == 1, output
    assert message in output, output


def test_allowed_source_patterns_pass(tmp_path: Path) -> None:
    files = {
        "config/emi/test/arc/01/splat.yaml": (
            "segments:\n  - type: code\n    start: 0\n"
            "    subsegments:\n      - [0x0, c, engine/sound/SND_Init]\n"
        ),
        "src/a/a.h": 'asm(".globl a\n");\n',
        "src/overlays/test/arc/00/a.c": (
            "MATCH void f(void)\n{\n    u32 x = 0x10101010;\n"
            "    do { do { do { x = 1; } while (0); } while (0); } while (0);\n}\n"
            "MATCH void g( void )\n{\n}\n"
            "MATCH void (*h(void))(void)\n{\n}\n"
            "ASSERT_SIZE(Task, size)\n"
        ),
    }
    result = run_tree(tmp_path, {}, files)
    assert result.returncode == 0, result.stdout + result.stderr


RENAMED_BODY = (
    '#include "battle_03.h"\n'
    "MATCH void func_801D9C80(void) {\n"
    "    s16 var_s0 = 1;\n"
    "    FIELD(g_Self, 0x10) = var_s0;\n"
    "    Battle_DrawWindowTile(var_s0, 2, 8U, 1U);\n"
    "}\n"
)


def run_rename(tmp_path: Path, changed_body: str) -> subprocess.CompletedProcess[str]:
    return run_tree(
        tmp_path,
        {"src/overlays/test/arc/00/func_801D9C80.c": RENAMED_BODY},
        {"src/overlays/test/arc/00/b.c": changed_body},
        removed=("src/overlays/test/arc/00/func_801D9C80.c",),
    )


def test_renamed_file_gaining_a_local_fails(tmp_path: Path) -> None:
    body = RENAMED_BODY.replace(
        "    Battle_DrawWindowTile(var_s0, 2, 8U, 1U);\n",
        "    s16 var_s1 = 2;\n    Battle_DrawWindowTile(var_s0, var_s1, 8U, 1U);\n",
    )
    result = run_rename(tmp_path, body)
    output = result.stdout + result.stderr
    assert result.returncode == 1, output
    assert "decompiler local" in output and "var_s1" in output, output


MOVED_LITERAL = '#include "battle_03.h"\nMATCH void func_801D9C80(void) {\n    g_Self->work = 0x80100000;\n}\n'


def test_literal_moved_to_another_file_passes(tmp_path: Path) -> None:
    result = run_tree(
        tmp_path,
        {"src/overlays/test/arc/00/a.c": MOVED_LITERAL},
        {"src/overlays/test/arc/00/b.c": MOVED_LITERAL},
        removed=("src/overlays/test/arc/00/a.c",),
    )
    assert result.returncode == 0, result.stdout + result.stderr


def test_new_literal_in_another_file_fails(tmp_path: Path) -> None:
    result = run_tree(
        tmp_path,
        {"src/overlays/test/arc/00/a.c": MOVED_LITERAL},
        {
            "src/overlays/test/arc/00/b.c": MOVED_LITERAL.replace(
                "0x80100000", "0x80100004"
            )
        },
        removed=("src/overlays/test/arc/00/a.c",),
    )
    assert result.returncode == 1 and "raw address" in result.stdout + result.stderr


RENAMED_CALL = (
    "MATCH void func_801D9C80(void) {\n    g_Actor->slot = %s(SELF_BYTES, 0U);\n}\n"
)


def test_renamed_call_with_a_known_task_use_passes(tmp_path: Path) -> None:
    result = run_tree(
        tmp_path,
        {"src/overlays/test/arc/00/a.c": RENAMED_CALL % "GFX_AllocPaletteFade"},
        {"src/overlays/test/arc/00/a.c": RENAMED_CALL % "GFX_PaletteAllocFade"},
    )
    assert result.returncode == 0, result.stdout + result.stderr


def test_new_task_use_fails(tmp_path: Path) -> None:
    result = run_tree(
        tmp_path,
        {"src/overlays/test/arc/00/a.c": RENAMED_CALL % "GFX_AllocPaletteFade"},
        {
            "src/overlays/test/arc/00/a.c": RENAMED_CALL % "GFX_AllocPaletteFade"
            + "void f(void) {\n    g_Actor->slot = GFX_PaletteAllocFade(SELF_BYTES, 1U);\n}\n"
        },
    )
    assert (
        result.returncode == 1
        and "task read by offset" in result.stdout + result.stderr
    )


def test_cross_overlay_abi_signature_mismatch_fails() -> None:
    """Cross-overlay return-kind and arity mismatches fail sources.signature_problems."""
    from checks import sources as check_sources

    texts = {
        "src/overlays/battle/battle/03/battle_03.h": "s32 Battle_InitEncounter(void);\n",
        "src/overlays/battle/battle/15/battle_actions.c": "MATCH void Battle_InitEncounter(void) {}\n",
        "src/overlays/boss/boss001/16/boss001_16.h": "void Battle_ArityMismatch(s32 a);\n",
        "src/overlays/battle/battle/15/battle_other.c": "MATCH void Battle_ArityMismatch(s32 a, s32 b) {}\n",
        "src/overlays/bmagic/magic008/00/magic008_00.h": "void Battle_PtrCompat(PartyMember* p);\n",
        "src/overlays/battle/battle/15/battle_compat.c": "MATCH void Battle_PtrCompat(void* p) {}\n",
    }
    problems = check_sources.signature_problems(texts)
    joined = "\n".join(problems)
    assert "Battle_InitEncounter" in joined
    assert "Battle_ArityMismatch" in joined
    assert "Battle_PtrCompat" not in joined
