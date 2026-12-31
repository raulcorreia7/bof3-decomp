from __future__ import annotations

import shutil
from pathlib import Path

import pytest

from checks.kept import (
    Entities,
    Snapshot,
    compare,
    fact_problems,
    is_fact,
    owner_files,
    parse_layouts,
    rename_problems,
    run_clang,
    unused_defines,
)

LAYOUT = """
*** Dumping AST Record Layout
         0 | struct Actor
         0 |   u8 flags
         2 |   s16 hp
         4 |   struct Vec pos
         4 |     s16 x
         6 |     s16 y
         8 |   struct Work * work
           | [sizeof=12, align=4]
"""


def snapshot(
    entities: Entities, uses: dict[str, set[str]], defines=None, names=None, rows=None
):
    return Snapshot(entities, uses, defines or {}, names or {}, rows or {})


def records(layout: str) -> Entities:
    found = Entities()
    found.records["Actor"].append(parse_layouts(layout)[0]["struct Actor"])
    return found


def test_a_renamed_member_passes_and_an_unknown_or_raw_one_fails() -> None:
    before = records(LAYOUT)
    renamed = records(LAYOUT.replace("s16 hp", "s16 health"))
    unknown = records(LAYOUT.replace("s16 hp", "s16 unk_02"))
    raw = records(LAYOUT.replace("struct Work * work", "u32 work"))
    uses = {"a.h": {"Actor"}}
    assert compare(snapshot(before, uses), snapshot(renamed, uses), set()) == []
    assert compare(snapshot(before, uses), snapshot(unknown, uses), set()) == [
        "member Actor.hp at +0x2: became unk_02"
    ]
    assert compare(snapshot(before, uses), snapshot(raw, uses), set()) == [
        "member Actor.work at +0x8: struct Work * became u32"
    ]


def test_a_function_renamed_at_its_address_passes_and_one_set_back_to_func_fails() -> (
    None
):
    old = Entities(functions={"Battle_Run": "a.c"})
    place = {"Battle_Run": {("battle", 0x801D0000)}}
    before = snapshot(old, {"a.c": {"Battle_Run"}}, names=place)
    renamed = snapshot(
        Entities(),
        {"a.c": {"Battle_RunTurn"}},
        rows={("battle", 0x801D0000): "Battle_RunTurn"},
    )
    reverted = snapshot(
        Entities(),
        {"a.c": {"func_801D0000"}},
        rows={("battle", 0x801D0000): "func_801D0000"},
    )
    assert compare(before, renamed, set()) == []
    assert compare(before, reverted, set()) == [
        "function Battle_Run has only a default name now"
    ]


def test_a_define_passes_when_its_users_use_one_of_the_same_value() -> None:
    old = Entities(defines={"PARTY_RECORD_COUNT": "8"})
    before = snapshot(
        old, {"a.h": {"PARTY_RECORD_COUNT"}, "b.c": {"PARTY_RECORD_COUNT"}}
    )
    merged = snapshot(
        Entities(),
        {"a.h": set(), "b.c": {"CHARACTER_COUNT"}},
        defines={"CHARACTER_COUNT": "8"},
    )
    inlined = snapshot(Entities(), {"a.h": set(), "b.c": set()})
    assert compare(before, merged, set()) == []
    assert compare(before, inlined, set()) == ["#define PARTY_RECORD_COUNT is gone"]
    assert compare(before, inlined, {"PARTY_RECORD_COUNT"}) == []


def test_a_rename_passes_only_to_a_new_name_of_the_same_kind() -> None:
    before = snapshot(
        Entities(functions={"Ui_Draw": "a.c"}),
        {"a.c": {"Ui_Draw"}, "a.h": {"UI_SLOT", "UI_LAST"}},
        defines={"UI_SLOT": "4", "UI_LAST": "(UI_SLOT-1)"},
        names={"Ui_Draw": {("menu", 0x801D0000)}},
    )
    renames = {"Ui_Draw": "UI_Draw", "UI_SLOT": "UI_SLOTS", "UI_LAST": "UI_LAST_SLOT"}
    renamed = snapshot(
        Entities(functions={"UI_Draw": "a.c"}),
        {"a.c": {"UI_Draw"}, "a.h": {"UI_SLOTS", "UI_LAST_SLOT"}},
        defines={"UI_SLOTS": "4", "UI_LAST_SLOT": "(UI_SLOTS-1)"},
        names={"UI_Draw": {("menu", 0x801D0000)}},
    )
    assert rename_problems(renames, before, renamed) == {}
    changed = snapshot(
        Entities(),
        {"a.c": {"UI_Draw"}, "a.h": {"UI_SLOTS", "UI_LAST_SLOT"}},
        defines={"UI_Draw": "0", "UI_SLOTS": "4", "UI_LAST_SLOT": "(UI_SLOTS-2)"},
    )
    assert rename_problems(renames, before, changed) == {
        "UI_LAST": "Renamed: UI_LAST -> UI_LAST_SLOT, but the #define changes beyond the renamed names",
        "Ui_Draw": "Renamed: Ui_Draw -> UI_Draw, but Ui_Draw is a function and symbol row and UI_Draw is not",
    }


def test_a_rename_to_an_absent_name_fails() -> None:
    before = snapshot(Entities(globals={"g_UIFlags": "u8"}), {"a.c": {"g_UIFlags"}})
    after = snapshot(Entities(), {"a.c": set()})
    assert rename_problems({"g_UIFlags": "g_UIFlags"}, before, after) == {
        "g_UIFlags": "Renamed: g_UIFlags -> g_UIFlags, but g_UIFlags is not in the tree"
    }
    assert (
        rename_problems({"g_UIFlags": "g_UIFlags"}, before, after, {"g_UIFlags"}) == {}
    )


def test_a_historical_rename_absent_from_before_is_ignored() -> None:
    before = snapshot(
        Entities(defines={"Port_InBounds": "(index)"}),
        {"a.h": {"Port_InBounds"}},
        defines={"Port_InBounds": "(index)"},
    )
    after = snapshot(Entities(), {"a.h": set()})
    assert rename_problems({"Seam_InBounds": "Port_InBounds"}, before, after) == {}


def test_a_removed_fake_helper_define_passes() -> None:
    old = Entities(defines={"FAKE_DECL_GAME_SCRATCH_BASE_SCALAR": ""})
    before = snapshot(old, {"a.c": {"FAKE_DECL_GAME_SCRATCH_BASE_SCALAR"}})
    assert compare(before, snapshot(Entities(), {"a.c": set()}), set()) == []


def test_a_dead_typedef_passes_with_removed_and_a_used_one_does_not() -> None:
    old = Entities(typedefs={"PanelView": "struct PanelView"})
    after = snapshot(Entities(), {"a.c": set(), "b.c": set()})
    dead = snapshot(old, {"a.c": {"PanelView"}, "b.c": set()})
    used = snapshot(old, {"a.c": {"PanelView"}, "b.c": {"PanelView"}})
    assert compare(dead, after, set(), {"PanelView"}) == []
    assert compare(dead, after, set()) == ["typedef PanelView is gone"]
    assert compare(used, after, set(), {"PanelView"}) == ["typedef PanelView is gone"]


def test_a_define_with_no_use_passes_with_removed_in_any_number_of_headers() -> None:
    old = Entities(defines={"PANEL_ITEM": "(x)"})
    uses = {"a.h": {"PANEL_ITEM"}, "b.h": {"PANEL_ITEM"}, "c.c": set()}
    after = snapshot(Entities(), {"a.h": set(), "b.h": set(), "c.c": set()})
    dead = snapshot(old, uses)
    dead.unused = {"PANEL_ITEM"}
    used = snapshot(old, uses)
    assert compare(dead, after, set(), {"PANEL_ITEM"}) == []
    assert compare(dead, after, set()) == ["#define PANEL_ITEM is gone"]
    assert compare(used, after, set(), {"PANEL_ITEM"}) == ["#define PANEL_ITEM is gone"]


def test_unused_defines_finds_only_names_with_no_use(tmp_path: Path) -> None:
    (tmp_path / "src").mkdir()
    (tmp_path / "src" / "a.h").write_text("#define DEAD(x) ((x).a)\n#define LIVE 1\n")
    (tmp_path / "src" / "b.h").write_text("#define DEAD(x) ((x).b)\n")
    (tmp_path / "src" / "c.c").write_text("int f(void) { return LIVE; } /* DEAD */\n")
    assert unused_defines(tmp_path) == {"DEAD"}


def test_enumerator_values_never_change() -> None:
    before = snapshot(
        Entities(enums={"STATE_IDLE": ("State", 0)}), {"a.h": {"STATE_IDLE"}}
    )
    after = snapshot(
        Entities(enums={"STATE_IDLE": ("State", 1)}), {"a.h": {"STATE_IDLE"}}
    )
    assert compare(before, after, set()) == [
        "enumerator STATE_IDLE changed value 0 -> 1"
    ]


@pytest.mark.skipif(not shutil.which("clang"), reason="needs clang")
def test_clang_reads_records_typedefs_enums_and_inlines(tmp_path: Path) -> None:
    (tmp_path / "include").mkdir()
    (tmp_path / "include" / "a.h").write_text(
        "typedef struct { short x; struct { char a; } inner; } Vec;\n"
        "enum Mode { MODE_IDLE, MODE_RUN = 4, MODE_STOP };\n"
        "static inline int Vec_Twice(int v) { return v * 2; }\n"
        "extern Vec g_Origin;\n"
    )
    found = run_clang(tmp_path, "include/a.h", {"include/a.h"})
    assert [m.path for m in found.records["Vec"][0]] == ["x", "inner", "inner.a"]
    assert found.enums == {
        "MODE_IDLE": ("Mode", 0),
        "MODE_RUN": ("Mode", 4),
        "MODE_STOP": ("Mode", 5),
    }
    assert set(found.inlines) == {"Vec_Twice"}
    assert set(found.globals) == {"g_Origin"}


def test_a_record_folded_into_a_role_typedef_needs_its_line_unless_every_member_stays() -> (
    None
):
    old = Entities()
    old.records["Anchor"].append(parse_layouts(LAYOUT)[0]["struct Actor"])
    old.record_sizes["Anchor"] = 12
    generic = Entities(typedefs={"Anchor": "Vec12"})
    raw = LAYOUT.replace("struct Actor", "struct Vec12").replace(
        "struct Work * work", "u32 work"
    )
    generic.records["Vec12"].append(parse_layouts(raw)[0]["struct Vec12"])
    generic.record_sizes["Vec12"] = 12
    uses = {"a.h": {"Anchor"}}
    before, after = snapshot(old, uses), snapshot(generic, uses)
    assert compare(before, after, set()) == [
        "member Anchor.work at +0x8: struct Work * became u32"
    ]
    assert compare(before, after, set(), folds={"Anchor": "Vec12"}) == []
    generic.record_sizes["Vec12"] = 16
    assert compare(before, after, set(), folds={"Anchor": "Vec12"}) != []


def test_a_renamed_to_name_declared_in_an_untouched_header_is_accepted(
    tmp_path: Path,
) -> None:
    (tmp_path / "src" / "engine").mkdir(parents=True)
    (tmp_path / "src" / "engine" / "owner.h").write_text("void UI_Draw(void);\n")
    (tmp_path / "src" / "engine" / "other.h").write_text("void Other(void);\n")
    (tmp_path / "src" / "a.c").write_text("void f(void) { UI_Draw(); }\n")
    assert owner_files(tmp_path, {"UI_Draw"}, {"src/a.c"}) == {"src/engine/owner.h"}
    before = snapshot(
        Entities(functions={"func_801D0000": "a.h"}), {"a.c": {"func_801D0000"}}
    )
    found = Entities(functions={"UI_Draw": "src/engine/owner.h"})
    renames = {"func_801D0000": "UI_Draw"}
    seen = snapshot(found, {"a.c": {"UI_Draw"}})
    assert rename_problems(renames, before, seen) == {}
    lost = snapshot(Entities(), {"a.c": {"UI_Draw"}})
    assert rename_problems(renames, before, lost) == {
        "func_801D0000": "Renamed: func_801D0000 -> UI_Draw, but func_801D0000 is a function and UI_Draw is not"
    }


def test_is_fact_picks_addresses_offsets_and_counts_only() -> None:
    assert is_fact("FISHING_ROD_TABLE", str(0x801E2748))
    assert is_fact("SAVE_NAME", "3744")
    assert is_fact("ENCOUNTER_COUNT", "1600")
    assert is_fact("EMI_TOC_ENTRY_SIZE", "16")
    assert not is_fact("UI_WINDOW_OPEN_ALL", "240")
    assert not is_fact("BATTLE_IS_RANDOM()", "(g_Battle.encounter==0)")
    assert not is_fact("ENEMY_COUNT", None)


def test_a_removed_fact_define_must_name_where_the_fact_lives(tmp_path: Path) -> None:
    (tmp_path / "docs").mkdir()
    (tmp_path / "docs" / "save.md").write_text("the save layout\n")
    after = snapshot(
        Entities(),
        {"a.h": {"SaveData", "summary"}},
        names={"g_PartyStandby": {("emi/etc/shop/00", 0x801E6244)}},
    )
    before = {
        "SAVE_NAME": "3744",
        "PARTY_STANDBY": str(0x801E6244),
        "WINDOW_ALL": "240",
    }

    def problems(removed: dict[str, str]) -> list[str]:
        return fact_problems(removed, before, after, tmp_path)

    assert problems({"WINDOW_ALL": "no reader"}) == []
    assert (
        problems(
            {"SAVE_NAME": "-> SaveData.summary", "PARTY_STANDBY": "-> g_PartyStandby"}
        )
        == []
    )
    assert problems({"SAVE_NAME": "-> docs/save.md#layout"}) == []
    assert problems({"SAVE_NAME": "-> wiki:data/records"}) == []
    assert problems({"SAVE_NAME": "no reader"}) == [
        "#define SAVE_NAME (3744) is an address, offset or count: its line needs '-> <symbol | Record.member | path>'"
    ]
    assert problems({"SAVE_NAME": "-> SaveData.nickname"}) == [
        "#define SAVE_NAME: SaveData.nickname is not in the tree"
    ]
    assert problems({"PARTY_STANDBY": "-> docs/missing.md"}) == [
        "#define PARTY_STANDBY: docs/missing.md is not in the tree"
    ]
