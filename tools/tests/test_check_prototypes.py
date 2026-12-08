from __future__ import annotations

from checks.prototypes import family, find, fix, judge

HEADER = "src/engine/x/x.h"
SOURCE = "src/engine/x/x.c"


def sites(header: str, source: str) -> dict[tuple[str, str, str], str]:
    found, _ = find({HEADER: header + "\n", SOURCE: source + "\n"})
    return found


def test_a_prototype_with_other_names_is_a_site_and_fix_copies_the_definitions() -> (
    None
):
    header, source = "void f(s32 a, s32 b);", "void f(s32 x, s32 y) {\n}"
    assert list(sites(header, source)) == [(HEADER, "f", "name-differs")]
    changed = fix({HEADER: header + "\n", SOURCE: source + "\n"}, ("name-differs",))
    assert changed == {HEADER: "void f(s32 x, s32 y);\n"}


def test_an_unnamed_parameter_takes_its_definitions_name() -> None:
    header, source = "void f(s32, u8);", "void f(s32 x, u8 y) {\n}"
    assert list(sites(header, source)) == [(HEADER, "f", "unnamed")]
    assert (
        fix({HEADER: header + "\n", SOURCE: source + "\n"}, ("unnamed",))[HEADER]
        == "void f(s32 x, u8 y);\n"
    )


def test_empty_parentheses_become_the_definitions_list() -> None:
    header, source = "void f();", "void f(void) {\n}"
    assert list(sites(header, source)) == [(HEADER, "f", "empty-parens")]
    assert (
        fix({HEADER: header + "\n", SOURCE: source + "\n"}, ("empty-parens",))[HEADER]
        == "void f(void);\n"
    )


def test_placeholders_and_a_read_unused_are_sites_a_named_pointer_is_not_unnamed() -> (
    None
):
    found = sites(
        "void g(s32 arg0);\nvoid h(void (*cb)(void));",
        "void k(s32 unused) {\n    use(unused);\n}",
    )
    assert (HEADER, "g", "placeholder") in found
    assert (SOURCE, "k", "placeholder") in found
    assert not any(c == "unnamed" for _, _, c in found)


def test_a_site_needs_a_row_with_a_reason_and_a_stale_row_fails() -> None:
    found = {(HEADER, "f", "unnamed"): "line 1"}
    assert judge(found, "")[0]
    assert (
        judge(
            found,
            f'[[kept]]\nfile = "{HEADER}"\nname = "f"\nkind = "unnamed"\nreason = "no body"\n',
        )[0]
        == []
    )
    assert (
        "stale"
        in judge(
            {},
            f'[[kept]]\nfile = "{HEADER}"\nname = "f"\nkind = "unnamed"\nreason = "no body"\n',
        )[0][0]
    )
    assert any(
        "no reason" in h
        for h in judge(
            found,
            f'[[kept]]\nfile = "{HEADER}"\nname = "f"\nkind = "unnamed"\nreason = ""\n',
        )[0]
    )
    assert family("src/overlays/area/a1/13/x.c") == "area"
