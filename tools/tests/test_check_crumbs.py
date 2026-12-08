from __future__ import annotations

import pytest

from checks.crumbs import fix, inventory, judge, top_statements

ROWS = {
    "emi/x/one/00": {
        "Run": (0x80100000, False),
        "g_Data": (0x80100100, False),
        "Body": (0x80100200, False),
    },
    "emi/x/two/00": {"Body": (0x80100300, False)},
}
UNITS = [("src/one.c", "emi/x/one/00"), ("src/two.c", "emi/x/two/00")]
SHARED = {
    "src/one.c": '#include "body.inc.c"\n',
    "src/two.c": '#include "body.inc.c"\n',
}


def states(files: dict[str, str]) -> dict[str, str]:
    items, _ = inventory(files, ROWS, UNITS)
    return {i.stmt.name: i.state for i in items}


@pytest.mark.parametrize(
    ("text", "state"),
    [
        ("/* func_80100000 */\nMATCH void Run(void) {\n}\n", "ok"),
        ("MATCH void Run(void) {\n}\n", "missing"),
        ("/* func_80100004 */\nMATCH void Run(void) {\n}\n", "stale"),
        ("/* Runs. */\nMATCH void Run(void) {\n}\n", "missing"),
        ("/* func_80100000 */\n\nMATCH void Run(void) {\n}\n", "missing"),
        ("MATCH void Other(void) {\n}\n", "norow"),
        ("MATCH void func_80100010(void) {\n}\n", None),
    ],
)
def test_a_function_definition_needs_the_address_of_its_row(
    text: str, state: str | None
) -> None:
    found = states({"src/one.c": text})
    assert (
        found.get("Run" if "Run" in text else text.split("(")[0].split()[-1]) == state
    )


@pytest.mark.parametrize(
    ("text", "state"),
    [
        ("/* D_80100100 */\nu8 g_Data[4] = {0};\n", "ok"),
        ("u8 g_Data[4] = {0};\n", "missing"),
        ("static u8 g_Data[4];\n/* D_80100100 */\nstatic u8 g_Data[4] = {0};\n", "ok"),
        ("extern u8 g_Data[];\n", "missing"),
        ("/* D_80100100 */\nextern u8 g_Data[];\n", "ok"),
    ],
)
def test_a_data_definition_or_asm_defined_extern_needs_its_breadcrumb(
    text: str, state: str
) -> None:
    files = (
        {"src/one.c": text}
        if "extern" not in text
        else {"src/one.c": '#include "a.h"\n', "src/a.h": text}
    )
    assert states(files)["g_Data"] == state


def test_a_shared_body_lists_every_image() -> None:
    body = "MATCH void Body(void) {\n}\n"
    files = {**SHARED, "src/body.inc.c": body}
    assert states(files)["Body"] == "missing"
    for crumb, state in (
        ("/* func_80100200 (one) */", "stale"),
        ("/* func_80100200 (one), func_80100300 (two) */", "ok"),
        ("/* func_80100300 (two), func_80100200 (one) */", "ok"),
    ):
        assert (
            states({**SHARED, "src/body.inc.c": crumb + "\n" + body})["Body"] == state
        )


def test_fix_writes_one_form_for_a_shared_body() -> None:
    files = {**SHARED, "src/body.inc.c": "MATCH void Body(void) {\n}\n"}
    items, _ = inventory(files, ROWS, UNITS)
    out = fix(files, items, ROWS)
    assert out["src/body.inc.c"].startswith(
        "/* func_80100200 (one), func_80100300 (two) */\nMATCH void Body"
    )
    again = {**files, **out}
    assert states(again)["Body"] == "ok"


def test_fix_replaces_a_stale_breadcrumb_and_adds_a_missing_one_below_prose() -> None:
    files = {
        "src/one.c": "/* func_80100004 */\nMATCH void Run(void) {\n}\n\n/* Reads. */\nu8 g_Data[4] = {0};\n"
    }
    items, _ = inventory(files, ROWS, UNITS)
    text = fix(files, items, ROWS)["src/one.c"]
    assert text.startswith("/* func_80100000 */\nMATCH void Run")
    assert "/* Reads. */\n/* D_80100100 */\nu8 g_Data" in text


def test_an_address_name_needs_no_breadcrumb() -> None:
    assert (
        states(
            {"src/one.c": "u8 D_80100100 = 0;\nMATCH void func_80100000(void) {\n}\n"}
        )
        == {}
    )


def test_a_breadcrumb_above_nothing_is_listed() -> None:
    _, orphans = inventory(
        {"src/one.c": "/* func_80100000 */\n#define X 1\n"}, ROWS, UNITS
    )
    assert [o[1] for o in orphans] == [1]


def test_top_statements_read_bodies_and_initialisers() -> None:
    found = top_statements(
        "a.c",
        "static const u8 t[2] = {1, 2};\nvoid f(void) {\n    int x = 1;\n}\nvoid g(void);\n",
    )
    assert [(s.name, s.kind, s.body) for s in found] == [
        ("t", "data", True),
        ("f", "func", True),
        ("g", "func", False),
    ]


def test_aligned_and_packed_declarations_classify_as_data() -> None:
    found = top_statements(
        "a.c",
        "u8 g_Data[8] ALIGNED(4) = {0};\n"
        "u8 g_Packed[4] PACKED = {0};\n"
        "struct PackedRow { u8 a; } PACKED;\n"
        "static struct { u8 a; } PACKED s_Anon = {0};\n",
    )
    assert [(s.name, s.kind, s.body, s.extern) for s in found] == [
        ("g_Data", "data", True, False),
        ("g_Packed", "data", True, False),
        ("s_Anon", "data", True, False),
    ]
    files = {
        "src/a.h": "extern u8 g_Data[8];\n",
        "src/one.c": '#include "a.h"\n/* D_80100100 */\nu8 g_Data[8] ALIGNED(4) = {0};\n',
    }
    items, _ = inventory(files, ROWS, UNITS)
    assert {i.stmt.name: (i.stmt.kind, i.state) for i in items} == {
        "g_Data": ("data", "ok")
    }
    assert judge(items) == []


def test_judge_rejects_missing_and_stale_breadcrumbs() -> None:
    for text in (
        "MATCH void Run(void) {\n}\n",
        "/* func_80100004 */\nMATCH void Run(void) {\n}\n",
    ):
        items, _ = inventory({"src/one.c": text}, ROWS, UNITS)
        assert len(judge(items)) == 1
    ok_items, _ = inventory(
        {"src/one.c": "/* func_80100000 */\nMATCH void Run(void) {\n}\n"},
        ROWS,
        UNITS,
    )
    assert judge(ok_items) == []
