from __future__ import annotations

from checks.linkage import RULES, analyze, classify


def hits(
    files: dict[str, str],
    rows: dict[str, set[str]] | None = None,
    images: dict[str, str] | None = None,
):
    found = analyze(files, rows or {}, {}, images or {})
    return {rule: len(found[rule]) for rule in RULES if found[rule]}


def actions(files: dict[str, str], rows=None, images=None) -> dict[str, str]:
    images = images or {name: "img" for name in files if name.endswith(".c")}
    result = classify(files, rows or {}, {}, images)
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
            "    SEAM_HELPER void Helper(void) { \\\n"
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
