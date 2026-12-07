from __future__ import annotations

from check_linkage import audited, kept_rows
from linkage_audit import classify


def actions(files: dict[str, str], rows=None, images=None) -> dict[str, str]:
    images = images or {name: "img" for name in files if name.endswith(".c")}
    result = classify(files, rows or {}, {}, images)
    return {r["function"]: r["action"] for r in result}


def test_a_function_used_only_in_its_file_should_be_static() -> None:
    files = {"src/a.c": "void f(void) {\n}\nvoid g(void) {\n    f();\n}\n"}
    assert actions(files)["f"] == "should-be-static"


def test_a_function_another_unit_uses_needs_a_header_prototype() -> None:
    files = {
        "src/a.c": "void f(void) {\n}\n",
        "src/b.c": "void g(void) {\n    f();\n}\n",
    }
    assert actions(files)["f"] == "no-header-proto"


def test_a_header_prototype_both_files_include_is_clean() -> None:
    files = {
        "src/a.h": "void f(void);\n",
        "src/a.c": '#include "a.h"\nvoid f(void) {\n}\n',
        "src/b.c": '#include "a.h"\nvoid g(void) {\n    f();\n}\n',
    }
    assert actions(files)["f"] == "ok"


def test_a_static_function_another_unit_uses_needs_extern() -> None:
    files = {
        "src/a.c": "static void f(void) {\n}\n",
        "src/b.c": "void g(void) {\n    f();\n}\n",
    }
    assert actions(files)["f"] == "needs-extern"


def test_a_prototype_inside_another_c_file_is_a_local_extern() -> None:
    files = {
        "src/a.c": "void f(void) {\n}\n",
        "src/b.c": "void f(void);\nvoid g(void) {\n    f();\n}\n",
    }
    assert actions(files)["f"] == "local-extern"


def test_an_exported_function_nobody_calls_is_not_a_hit() -> None:
    files = {
        "src/a.h": "void f(void);\n",
        "src/a.c": '#include "a.h"\nvoid f(void) {\n}\n',
    }
    assert actions(files)["f"] == "unused-export"


def test_a_function_no_one_uses_and_no_header_declares_is_kept_extern() -> None:
    assert actions({"src/a.c": "void f(void) {\n}\n"})["f"] == "unreferenced"


def test_empty_parentheses_in_a_header_are_an_implicit_prototype() -> None:
    files = {
        "src/a.h": "void f();\n",
        "src/a.c": '#include "a.h"\nvoid f(void) {\n}\n',
        "src/b.c": '#include "a.h"\nvoid g(void) {\n    f();\n}\n',
    }
    assert actions(files)["f"] == "implicit-proto"


def test_a_kept_row_explains_a_hit_and_one_without_a_reason_fails() -> None:
    rows = [
        {
            "action": "implicit-proto",
            "function": "f",
            "image": "img",
            "file": "src/a.c",
            "prototype_location": "src/a.h",
        }
    ]
    found, notes = audited(
        '[[kept]]\nname = "f"\nimage = "img"\nreason = "callers pass arguments"\n', rows
    )
    assert not any(found.values()) and "callers pass arguments" in notes[0]
    found, _ = audited('[[kept]]\nname = "f"\nimage = "img"\nreason = ""\n', rows)
    assert len(found["linkage-kept"]) == 1 and len(found["implicit-proto"]) == 1


def test_a_kept_row_that_no_longer_applies_is_stale() -> None:
    found, _ = audited('[[kept]]\nname = "f"\nimage = "img"\nreason = "because"\n', [])
    assert "stale row" in found["linkage-kept"][0]
    assert kept_rows(
        "# comment\n\n" + '[[kept]]\nname = "f"\nimage = "img"\nreason = "why"\n'
    )[0] == {("f", "img"): "why"}
