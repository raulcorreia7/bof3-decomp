from __future__ import annotations

from static_transactions import make, named_elsewhere

ROW = {
    "function": "Helper",
    "file": "src/a.c",
    "image": "emi/x/00",
    "prototype_location": "src/a.h",
}
HEADER = "/* func_80123456 */\nvoid Helper(void);\nvoid Other(void);\n"


def test_a_transaction_marks_the_definition_static_and_drops_the_prototype() -> None:
    texts = {
        "src/a.h": HEADER,
        "src/a.c": '#include "a.h"\n\nMATCH void Helper(void) {\n}\n',
    }
    out = make(texts, ROW)
    assert out is not None
    assert "MATCH static void Helper(void) {" in out["src/a.c"]
    assert out["src/a.h"] == "void Other(void);\n"


def test_a_caller_before_the_definition_gets_a_forward_declaration() -> None:
    texts = {
        "src/a.h": HEADER,
        "src/a.c": (
            '#include "a.h"\n\nvoid Run(void) {\n    Helper();\n}\n\n'
            "MATCH void Helper(void) {\n}\n"
        ),
    }
    out = make(texts, ROW)
    assert out is not None
    assert out["src/a.c"].index("static void Helper(void);") < out["src/a.c"].index(
        "Run(void) {"
    )


def test_a_prototype_outside_src_or_a_missing_definition_makes_no_transaction() -> None:
    texts = {"src/a.h": HEADER, "src/a.c": "void Other(void) {\n}\n"}
    assert make(texts, ROW) is None
    texts["src/a.c"] = "void Helper(void) {\n}\n"
    assert make(texts, {**ROW, "prototype_location": "other/a.h"}) is None


def test_a_name_used_by_another_file_or_image_blocks_the_function() -> None:
    words = {"src/a.c": {"Helper"}, "src/b.c": {"Helper"}}
    assert named_elsewhere(ROW, words, {}) == "src/b.c"
    assert named_elsewhere(ROW, {"src/a.c": {"Helper"}}, {}) is None
    toml = {"emi+y+00.toml": "Helper = { addr = 0x80000000 }"}
    assert named_elsewhere(ROW, {"src/a.c": {"Helper"}}, toml) == "emi+y+00.toml"


def test_named_elsewhere_ignores_files_every_includer_defines():
    words = {"src/b.c": {"Helper"}}
    assert named_elsewhere(ROW, words, {}, {"src/b.c": {"Helper"}}) is None
    assert named_elsewhere(ROW, words, {}, {"src/b.c": set()}) == "src/b.c"


def test_the_prototype_breadcrumb_moves_to_the_definition() -> None:
    texts = {
        "src/a.h": HEADER,
        "src/a.c": '#include "a.h"\n\n/* Does the work. */\nMATCH void Helper(void) {\n}\n',
    }
    out = make(texts, ROW)
    assert out is not None
    assert "/* func_80123456 */\nMATCH static void Helper(void) {" in out["src/a.c"]
    assert "func_80123456" not in out["src/a.h"]


def test_a_definition_that_has_the_breadcrumb_does_not_get_a_second() -> None:
    texts = {
        "src/a.h": HEADER,
        "src/a.c": '#include "a.h"\n\n/* func_80123456 */\nMATCH void Helper(void) {\n}\n',
    }
    out = make(texts, ROW)
    assert out is not None
    assert out["src/a.c"].count("func_80123456") == 1


def test_a_shared_body_breadcrumb_moves_whole() -> None:
    crumb = "/* func_801F2C04 (area001), func_801F2D10\n   (area002) */"
    texts = {
        "src/a.h": f"{crumb}\nvoid Helper(void);\n",
        "src/a.c": "MATCH void Helper(void) {\n}\n",
    }
    out = make(texts, ROW)
    assert out is not None
    assert out["src/a.c"].startswith(crumb + "\nMATCH static void Helper")
    assert out["src/a.h"] == ""
