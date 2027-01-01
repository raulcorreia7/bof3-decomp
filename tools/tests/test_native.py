from __future__ import annotations

import pytest

from bof3.core.io import repo_layout
from build.native import (
    failed_units,
    kind_of,
    namespaces,
    native_images,
    owner_of,
    world,
)


def test_the_native_program_leaves_out_the_isolated_logo_player() -> None:
    root = repo_layout().root
    images = native_images(
        root, ["exe/logo", "exe/slus_004_22", "emi/battle/battle/03"]
    )
    assert images == ["exe/slus_004_22", "emi/battle/battle/03"]


def test_a_name_resolves_to_the_image_whose_range_holds_it() -> None:
    root = repo_layout().root
    images = [
        "exe/slus_004_22",
        "emi/etc/game/00",
        "emi/battle/battle/03",
        "emi/battle/battle/15",
    ]
    spelled = namespaces(root, world(root, images))
    assert spelled["exe/slus_004_22"] == {} == spelled["emi/etc/game/00"]
    # battle/03 and battle/15 both list Battle_AddStatus at 0x800A31E0, inside battle/15's range.
    assert (
        spelled["emi/battle/battle/03"]["Battle_AddStatus"]
        == "Battle_AddStatus__emi_battle_battle_15"
    )
    assert (
        spelled["emi/battle/battle/15"]["Battle_AddStatus"]
        == "Battle_AddStatus__emi_battle_battle_15"
    )


def test_owner_of_reads_the_suffix_back() -> None:
    resolve = {
        "emi/battle/battle/03": {},
        "exe/slus_004_22": {"g_Game": "exe/slus_004_22"},
    }
    assert owner_of("Foo__emi_battle_battle_03", "exe/slus_004_22", resolve) == (
        "Foo",
        "emi/battle/battle/03",
    )
    assert owner_of("g_Game", "exe/slus_004_22", resolve) == (
        "g_Game",
        "exe/slus_004_22",
    )


def test_kind_of_uses_the_address_name_then_the_row() -> None:
    kinds = {"Battle_Update": "func", "g_Battle": "data"}
    assert kind_of("func_801D0C00", kinds, set()) == "functions"
    assert kind_of("D_801D0C00", kinds, set()) == "data"
    assert kind_of("Battle_Update", kinds, set()) == "functions"
    assert kind_of("g_Battle", kinds, set()) == "data"
    assert kind_of("VSync", kinds, {"VSync"}) == "functions"
    assert kind_of("g_Nowhere", kinds, set()) == "unknown"


def test_failed_units_keeps_the_first_error_of_each_failed_object() -> None:
    log = (
        "[1/3] Building C object a.c.o\n"
        "FAILED: [code=1] CMakeFiles/x.dir/b.c.o \n"
        "/usr/bin/cc -c b.c\n"
        "src/b.c:3:5: error: first\n"
        "src/b.c:4:5: error: second\n"
        "FAILED: c.c.o\n"
        "/tmp/cc.s:9: Error: no such instruction: `lwc2'\n"
        "ninja: build stopped\n"
    )
    assert failed_units(log) == {
        "CMakeFiles/x.dir/b.c.o": "first",
        "c.c.o": "no such instruction: `lwc2'",
    }


def test_every_native_image_gets_a_data_unit_that_includes_its_prefix() -> None:
    from build.native import data_text

    root = repo_layout().root
    w = world(root, ["exe/slus_004_22", "emi/etc/game/00", "emi/battle/batl_end/00"])
    text, _ = data_text(
        root,
        w,
        "emi/battle/batl_end/00",
        ["src/overlays/battle/batl_end/00/battle_victory.c"],
        {},
    )
    lines = text.splitlines()
    assert lines[1] == '#include "prefix.h"'
    assert any(line.endswith('batl_end_00.h"') for line in lines)


def test_a_call_by_address_dispatches_through_the_callers_own_declaration() -> None:
    from build.native import dispatcher, prototypes

    text = "extern s32 func_800C1860(u8* table, void (*done)(void), s16);\nvoid func_800C1864(void);"
    found = prototypes(text)
    assert found["func_800C1864"] == ("void", [])
    ret, params = found["func_800C1860"]
    lines = dispatcher(
        "func_800C1860", "emi/battle/battle/03", ret, params
    ).splitlines()
    assert (
        lines[0]
        == "typedef s32 NativeCall_func_800C1860(u8* a0, void (*a1)(void), s16 a2);"
    )
    assert lines[2].startswith(
        "    return ((NativeCall_func_800C1860*)HOOK_OVERLAY_DISPATCH(native_slot_image(0x800C1860u), native_slot_find(0x800C1860u,"
    )
    assert lines[2].endswith('"emi/battle/battle/03")))(a0, a1, a2);')


def test_data_macro_uses_explicit_addr_for_named_cross_slot_symbol() -> None:
    from build.native import data_macro

    expr = data_macro(
        "g_ShisuModels", "emi/etc/shisu/00", "s32*", False, addr=0x801F501C
    )
    assert (
        expr
        == '(*(s32**)native_slot_data(0x801F501Cu, "g_ShisuModels", "emi/etc/shisu/00"))'
    )


def test_scene_table_stays_in_snapshots_and_preserves_the_shop_actor() -> None:
    from build.native import _scene_addresses, _scene_arity, parse_mutable_globals

    root = repo_layout().root
    source = (root / "src/engine/game/00/data.c").read_text()
    table = next(v for v in parse_mutable_globals(source) if v.name == "g_SceneObjects")
    assert table.has_init and 0x801F12C8 in _scene_addresses(root)
    shop = "src/overlays/commu/commu00/00/fairy_events.c"
    assert _scene_arity(root, shop, "Fairy_StockShopFromJob") == 1
    # Another overlay can occupy a scene address with an unrelated scalar call.
    pillar = "src/overlays/area/area100/13/area100_13.c"
    assert _scene_arity(root, pillar, "Area_WyndiaBasementStepTrigger") is None


def test_the_host_sdk_spells_the_ps1_long_as_32_bits_and_keeps_tag_cells() -> None:
    from build.native import host_sdk_text, records

    text = host_sdk_text(
        "typedef struct { long vx; unsigned long mask; } V;\n"
        "typedef struct { u_long tag; u_char code; } P;\n"
        "extern long RotTransPers(SVECTOR *v0, long *sxy);\n"
        '#define gte_ldv0( r0 ) __asm__ volatile ( \\\n\t"lwc2 $0, 0(%0)" : : "r"(r0))\n'
        '#define gte_rtps() __asm__ volatile ( "nop" )\n'
    )
    assert "int32_t vx; uint32_t mask;" in text
    assert "O_TAG tag;" in text
    assert "extern int32_t RotTransPers(SVECTOR *v0, int32_t *sxy);" in text
    assert "#define gte_ldv0( r0 ) ((void)(r0))" in text
    assert "#define gte_rtps() ((void)0)" in text
    assert "__asm__" not in text
    assert records(text) == {"V": False, "P": True}


def test_host_sdk_leaves_stddef_to_the_compiler(tmp_path) -> None:
    import subprocess

    from build.native import emit_host_psyq_headers

    # Reuse an output directory from a previous generation.
    (tmp_path / "stddef.h").write_text("#error stale SDK header\n")
    emit_host_psyq_headers(repo_layout().root, tmp_path)
    assert "memcpy(void *, const void *, size_t)" in (tmp_path / "memory.h").read_text(
        encoding="latin-1"
    )
    subprocess.run(
        ["cc", "-std=gnu90", "-isystem", str(tmp_path), "-fsyntax-only", "-xc", "-"],
        input="""#include <memory.h>
#include <stddef.h>
#include <libgte.h>
typedef char host_size[(sizeof(size_t) == sizeof(void *)) ? 1 : -1];
typedef char guest_word[(sizeof(u_long) == 4) ? 1 : -1];
struct pair { int a, b; };
typedef char offset[(offsetof(struct pair, b) == sizeof(int)) ? 1 : -1];
""",
        text=True,
        check=True,
    )


def test_host_sdk_gpu_tags_keep_links_lengths_and_commands_separate(tmp_path) -> None:
    import subprocess

    from build.native import emit_host_psyq_headers

    root = repo_layout().root
    headers = emit_host_psyq_headers(root, tmp_path / "psyq")
    probe = tmp_path / "gpu-tag"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-O2",
            "-DTARGET_PSX=0",
            "-D_LANGUAGE_C",
            "-I",
            str(root / "include"),
            "-isystem",
            str(headers),
            "-o",
            str(probe),
            "-xc",
            "-",
        ],
        input="""#include "platform/platform.h"

s32 GetGraphType(void) { return 0; }

int main(void) {
    struct { OT_TYPE link; uintptr_t marker; } ot = {0, 0x12345678};
    SPRT sprite = {0};
    POLY_FT4 quad = {0};
    DR_TPAGE page = {0};

    setSprt(&sprite);
    if (sprite.code != 0x64 || getcode(&sprite) != 0x64 || getlen(&sprite) != 4)
        return 1;
    setPolyFT4(&quad);
    setSemiTrans(&quad, 1);
    if (quad.code != 0x2e || getlen(&quad) != 9)
        return 2;

    termPrim(&ot.link);
    addPrim(&ot.link, &quad);
    addPrim(&ot.link, &sprite);
    if (ot.marker != 0x12345678 || nextPrim(&ot.link) != &sprite ||
        getaddr(&sprite) != (uintptr_t)&quad || nextPrim(&sprite) != &quad)
        return 3;
    if (!isendprim(&quad) || getlen(&quad) != 9 || quad.code != 0x2e)
        return 4;
    setlen(&sprite, 255);
    if (getaddr(&sprite) != (uintptr_t)&quad || getlen(&sprite) != 255 ||
        sprite.code != 0x64)
        return 5;

    setaddr(&page, &sprite);
    setDrawTPage(&page, 1, 1, 7);
    if (nextPrim(&page) != &sprite || page.code[0] != 0xe1000607u || getlen(&page) != 1)
        return 6;
    return 0;
}
""",
        text=True,
        check=True,
    )
    subprocess.run([probe], check=True)


def test_data_by_address_routes_through_the_slot_runtime_except_static_inits() -> None:
    from build.native import (
        SlotExport,
        _static_init_data_refs,
        data_declarations,
        data_macro,
        slots_text,
    )

    decls = data_declarations(
        "extern u16 D_801FD6FC;\nextern u8 D_801FE4EC[];\nextern BattleEffect* volatile D_801EC2E0;\n"
    )
    assert decls == {
        "D_801FD6FC": ("u16", False),
        "D_801FE4EC": ("u8", True),
        "D_801EC2E0": ("BattleEffect* volatile", False),
    }
    assert (
        data_macro("D_801FD6FC", "emi/boss/boss018/16", *decls["D_801FD6FC"])
        == '(*(u16*)native_slot_data(0x801FD6FCu, "D_801FD6FC", "emi/boss/boss018/16"))'
    )
    assert (
        data_macro("D_801FE4EC", "emi/boss/boss025/13", *decls["D_801FE4EC"])
        == '((u8*)native_slot_data(0x801FE4ECu, "D_801FE4EC", "emi/boss/boss025/13"))'
    )
    assert _static_init_data_refs(
        "void* t[] = { &D_801F3FF8 }; void f(void) { D_801FD6FC = 1; }"
    ) == {"D_801F3FF8"}
    root = repo_layout().root
    w = world(root, ["exe/slus_004_22", "emi/scenario/scena06/00"])
    text = slots_text(
        w,
        {
            "emi/scenario/scena06/00": [
                SlotExport("func", 0x801F7000, 0, "func_801F7000", "src/a.c"),
                SlotExport("data", 0x801FE4E4, 1, "g_SceneSavedPartySize", "src/a.c"),
            ]
        },
    )
    assert "native_export_801F7000__emi_scenario_scena06_00" in text
    assert "native_data_export_801FE4E4__emi_scenario_scena06_00" in text
    assert "native_slot_lookup(" in text
    assert "void* native_slot_data(" in text


def test_slus_data_skips_psyq_sdk_symbols() -> None:
    root = repo_layout().root
    text = (root / "native/slus_bss.c").read_text(encoding="utf-8")
    for sym in (
        "_spu_RXX",
        "_spu_IRQCallback",
        "_spu_rev_startaddr",
        "_spu_rev_workareasize",
        "_spu_rev_param",
        "SQRT",
        "rsin_tbl",
        "rcossin_tbl",
        "g_CDIndex",
        "g_GpuGp1",
    ):
        assert sym not in text
    assert "g_SysStartupReturn" in text


def _run_slot_driver(tmp_path, *units: str) -> None:
    import subprocess
    import sys

    cc = ["cc", "-std=gnu90", "-Wall", "-Wextra", "-Werror"]
    sources = ["slots.c", *units, "driver.c"]
    subprocess.run([*cc, *sources, "-o", "driver"], cwd=tmp_path, check=True)
    subprocess.run(["./driver"], cwd=tmp_path, check=True)

    if sys.platform != "linux":
        return

    # A linked executable keeps module globals reachable at exit. Unloading the
    # shared object exposes leaked snapshots and overrides to LeakSanitizer.
    cc.append("-fsanitize=address")
    subprocess.run(
        [*cc, "-shared", "-fPIC", "-Dmain=exercise", *sources, "-o", "slots.so"],
        cwd=tmp_path,
        check=True,
    )
    subprocess.run(
        [*cc, "-x", "c", "-", "-ldl", "-o", "reload"],
        input="""\
#include <assert.h>
#include <dlfcn.h>
int main(void) {
    int i;
    for (i = 0; i < 3; ++i) {
        void* first = dlopen("./slots.so", RTLD_NOW);
        void* second = dlopen("./slots.so", RTLD_NOW);
        int (*exercise)(void);
        assert(first && second);
        assert(dlclose(first) == 0);
        exercise = (int (*)(void))dlsym(second, "exercise");
        assert(exercise && exercise() == 0);
        assert(dlclose(second) == 0);
    }
    return 0;
}
""",
        text=True,
        cwd=tmp_path,
        check=True,
    )
    subprocess.run(["./reload"], cwd=tmp_path, check=True)


def test_slots_isolate_resident_images_and_support_lifecycle(tmp_path) -> None:
    from build.native import slots_header_text, slots_text

    root = repo_layout().root
    images = [
        "emi/battle/battle/15",
        "emi/etc/game/00",
        "exe/slus_004_22",
    ]
    w = world(root, images)
    (tmp_path / "native_slots.h").write_text(slots_header_text(), encoding="utf-8")
    (tmp_path / "slots.c").write_text(slots_text(w, {}), encoding="utf-8")
    driver = tmp_path / "driver.c"
    driver.write_text(
        "#include <assert.h>\n"
        "#include <string.h>\n"
        '#include "native_slots.h"\n'
        "int main(void) {\n"
        "    int slus = -1, game = -1, b15 = -1, i;\n"
        "    assert(native_image_count == 3);\n"
        "    assert(native_slot_count == 3);\n"
        "    for (i = 0; i < native_image_count; i++) {\n"
        '        if (strcmp(native_images[i].id, "exe/slus_004_22") == 0) slus = i;\n'
        '        if (strcmp(native_images[i].id, "emi/etc/game/00") == 0) game = i;\n'
        '        if (strcmp(native_images[i].id, "emi/battle/battle/15") == 0) b15 = i;\n'
        "    }\n"
        "    assert(slus >= 0 && game >= 0 && b15 >= 0);\n"
        "    /* Resident SLUS and overlay battle/15 share lo=0x80096800 but MUST hold separate slots. */\n"
        "    assert(native_images[slus].slot != native_images[b15].slot);\n"
        "    assert(native_images[slus].is_resident == 1);\n"
        "    assert(native_images[game].is_resident == 1);\n"
        "    assert(native_images[b15].is_resident == 0);\n"
        "    assert(native_images[b15].module_id != NATIVE_MODULE_ID_NONE);\n"
        "    assert(native_images[b15].disc_id[0] != '\\0');\n"
        "    assert(native_slot_current[native_images[slus].slot] == slus);\n"
        "    assert(native_slot_current[native_images[b15].slot] == -1);\n"
        "    native_slot_load(b15);\n"
        "    assert(native_slot_current[native_images[slus].slot] == slus);\n"
        "    assert(native_slot_current[native_images[b15].slot] == b15);\n"
        "    /* Unloading [0x80096800, 0x800B8000) evicts battle/15 but NEVER evicts resident SLUS. */\n"
        "    native_slot_unload_range(0x80096800u, 0x800B8000u);\n"
        "    assert(native_slot_current[native_images[slus].slot] == slus);\n"
        "    assert(native_slot_current[native_images[b15].slot] == -1);\n"
        "    native_slot_load(b15);\n"
        "    native_slot_reset();\n"
        "    assert(native_slot_current[native_images[slus].slot] == slus);\n"
        "    assert(native_slot_current[native_images[game].slot] == game);\n"
        "    assert(native_slot_current[native_images[b15].slot] == -1);\n"
        "    return 0;\n"
        "}\n",
        encoding="utf-8",
    )
    _run_slot_driver(tmp_path)


def test_slots_emi_lookup_and_overrides(tmp_path) -> None:
    from build.native import SlotExport, slots_header_text, slots_text

    root = repo_layout().root
    images = [
        "emi/battle/battle/15",
        "emi/etc/game/00",
        "exe/slus_004_22",
    ]
    w = world(root, images)
    exports = {
        "emi/battle/battle/15": [
            SlotExport("func", 0x800B0020, 0, "Battle_FnB", scene_arity=2),
            SlotExport("func", 0x800B0010, 0, "Battle_FnA"),
            SlotExport("data", 0x800B1000, 0x10, "g_BattleData"),
        ],
    }
    assert len(w.emi_slot_paths) == 887
    (tmp_path / "native_slots.h").write_text(slots_header_text(), encoding="utf-8")
    (tmp_path / "slots.c").write_text(
        slots_text(w, exports, scene_addresses={0x800B0020}), encoding="utf-8"
    )
    driver = tmp_path / "driver.c"
    driver.write_text(
        "#include <assert.h>\n"
        "#include <string.h>\n"
        '#include "native_slots.h"\n'
        "static int g_hits = 0;\n"
        "static unsigned char g_base_data[16] = {1,2,3,4,5,6,7,8};\n"
        "static unsigned char g_ovr_data[16] = {9,8,7,6,5,4,3,2};\n"
        "static void base_fn_a(void) { g_hits += 1; }\n"
        "static void base_fn_b(void) { g_hits += 2; }\n"
        "static void ovr_fn_a(void) { g_hits += 100; }\n"
        "static void ovr_scene_b(void* a, void* b) { (void)a; (void)b; g_hits += 1000; }\n"
        "const NativeFn native_export_800B0010__emi_battle_battle_15 = base_fn_a;\n"
        "const NativeFn native_export_800B0020__emi_battle_battle_15 = base_fn_b;\n"
        "void native_export_800B0020__emi_battle_battle_15_scene(void* a, void* b) {\n"
        "    (void)a; (void)b; g_hits += 20;\n"
        "}\n"
        "const void* const native_data_export_800B1000__emi_battle_battle_15 = g_base_data;\n"
        "void native_scene_func_800B0020(void* actor, void* flags);\n"
        "int main(void) {\n"
        "    int slus = -1, game = -1, b15 = -1, i;\n"
        "    for (i = 0; i < native_image_count; i++) {\n"
        '        if (strcmp(native_images[i].id, "exe/slus_004_22") == 0) slus = i;\n'
        '        if (strcmp(native_images[i].id, "emi/etc/game/00") == 0) game = i;\n'
        '        if (strcmp(native_images[i].id, "emi/battle/battle/15") == 0) b15 = i;\n'
        "    }\n"
        "    assert(native_images[slus].emi_slot == -1 && native_images[slus].emi_entry == -1);\n"
        "    assert(native_images[game].emi_slot >= 0 && native_images[game].emi_entry == 0);\n"
        "    assert(native_images[b15].emi_slot == 6 && native_images[b15].emi_entry == 15);\n"
        "    assert(native_find_image_by_emi(6, 15) == b15);\n"
        "    assert(native_find_image_by_emi(7, 15) == b15);\n"
        "    assert(native_find_image_by_emi(native_images[game].emi_slot, 0) == game);\n"
        "    assert(native_find_image_by_emi(-1, 0) == -1);\n"
        "    assert(native_find_image_by_emi(9999, 0) == -1);\n"
        '    assert(strcmp(native_emi_slot_path(0), "BIN/BATTLE/BATL_DRA.EMI") == 0);\n'
        '    assert(strcmp(native_emi_slot_path(707), "BIN/WORLD00/AREA024.EMI") == 0);\n'
        '    assert(strcmp(native_emi_slot_path(886), "SLUS_004.22") == 0);\n'
        "    assert(native_emi_slot_path(-1) == 0);\n"
        "    assert(native_emi_slot_path(887) == 0);\n"
        "    assert(native_emi_slot_path(9999) == 0);\n"
        "    native_slot_load(b15);\n"
        '    native_slot_find(0x800B0010u, "a", "t")();\n'
        '    native_slot_find(0x800B0020u, "b", "t")();\n'
        "    native_scene_func_800B0020(0, 0);\n"
        "    assert(g_hits == 23);\n"
        '    assert(native_slot_data(0x800B1000u, "d", "t") == g_base_data);\n'
        '    assert(native_slot_data(0x800B1004u, "d", "t") == g_base_data + 4);\n'
        "    assert(native_register_override(0x800B0010u, ovr_fn_a, 0, 0ul) == 0);\n"
        "    assert(native_register_override(0x800B0020u, (NativeFn)ovr_scene_b, 0, 0ul) == 0);\n"
        "    assert(native_register_override(0x800B1000u, 0, g_ovr_data, 16ul) == 0);\n"
        '    native_slot_find(0x800B0010u, "a", "t")();\n'
        "    native_scene_func_800B0020(0, 0);\n"
        "    assert(g_hits == 1123);\n"
        '    assert(native_slot_data(0x800B1004u, "d", "t") == g_ovr_data + 4);\n'
        "    native_unregister_override(0x800B0010u);\n"
        '    native_slot_find(0x800B0010u, "a", "t")();\n'
        "    assert(g_hits == 1124);\n"
        "    native_clear_overrides();\n"
        "    native_scene_func_800B0020(0, 0);\n"
        "    assert(g_hits == 1144);\n"
        '    assert(native_slot_data(0x800B1000u, "d", "t") == g_base_data);\n'
        "    return 0;\n"
        "}\n",
        encoding="utf-8",
    )
    _run_slot_driver(tmp_path)


def test_encounter_rates_are_native_state_but_the_zone_index_is_fixed() -> None:
    from build.native import parse_mutable_globals

    source = repo_layout().root / "src/engine/actor/task/actor_owner_run.c"
    names = {v.name for v in parse_mutable_globals(source.read_text(encoding="utf-8"))}
    assert "g_AreaEncounterZones" in names
    assert "g_EncounterZones" not in names


def test_port_wrapped_definitions_are_native_state() -> None:
    from build.native import parse_mutable_globals

    vars_ = parse_mutable_globals(
        "PORT(u8 s_Plain[4];)\n"
        "PORT(u8 s_Init[4] = {1, 2, 3, 4};)\n"
        "PORT(const) int g_HostReadOnly = 9;\n"
        "int g_Ordinary = PORT(5) FAKE(6);\n"
    )
    assert [(v.name, v.has_init) for v in vars_] == [
        ("s_Plain", False),
        ("s_Init", True),
        ("g_Ordinary", True),
    ]


def test_comma_separated_globals_are_native_state() -> None:
    from build.native import parse_mutable_globals

    vars_ = parse_mutable_globals(
        "static u8 pad_a = 0, pad_b = 0, pad_c;\n"
        "const char *p1 = 0, *const p2 = 0, *p3;\n"
    )
    assert [(v.name, v.c_type, v.has_init) for v in vars_] == [
        ("pad_a", "u8", True),
        ("pad_b", "u8", True),
        ("pad_c", "u8", False),
        ("p1", "char *", True),
        ("p3", "char *", False),
    ]
    source = repo_layout().root / "src/overlays/area/area030/05/area030_05.c"
    names = {v.name for v in parse_mutable_globals(source.read_text(encoding="utf-8"))}
    for sym in (
        "s_ListCursor",
        "s_ShopItemCount",
        "s_ListItemId",
        "s_ShopDeclined",
        "s_ShopMode",
    ):
        assert sym in names


def test_vital_item_counts_are_native_state() -> None:
    from build.native import parse_mutable_globals

    source = repo_layout().root / "src/engine/game/00/data.c"
    names = {v.name for v in parse_mutable_globals(source.read_text(encoding="utf-8"))}
    assert "s_VitalItemCounts" in names
    assert "g_ItemCategoryCounts" in names


def test_state_regions_reset_data_and_bss_and_expose_pointer_spans(tmp_path) -> None:
    from build.native import (
        parse_mutable_globals,
        pointer_chunk_symbol,
        slots_header_text,
        slots_text,
        state_and_pointer_lines,
        state_chunk_symbol,
    )

    sample = (
        "typedef struct { int a; void* p; } Pair;\n"
        "typedef struct { int pad; Pair entries[2]; } Block;\n"
        "const int g_ReadOnly = 7;\n"
        "PORT(const) int g_HostReadOnly = 9;\n"
        "const char* g_MutPtrToConst = 0;\n"
        "const char* const g_ConstPtr = 0;\n"
        "static int s_Data = 42;\n"
        "static int s_Bss;\n"
        "static Pair s_Pairs[3] = {{1, 0}, {2, 0}, {3, 0}};\n"
        "static Block s_Block;\n"
    )
    vars_ = parse_mutable_globals(sample)
    assert [(v.name, v.has_init) for v in vars_] == [
        ("g_MutPtrToConst", True),
        ("s_Data", True),
        ("s_Bss", False),
        ("s_Pairs", True),
        ("s_Block", False),
    ]
    structs = {
        "Pair": ("struct", "int a; void* p;"),
        "Block": ("struct", "int pad; Pair entries[2];"),
    }
    image = "emi/battle/battle/15"
    lines, sc, pc = state_and_pointer_lines(image, "u0", vars_, structs)
    assert sc == 5
    assert pc == 3
    root = repo_layout().root
    w = world(root, ["exe/slus_004_22", image])
    (tmp_path / "native_slots.h").write_text(slots_header_text(), encoding="utf-8")
    (tmp_path / "slots.c").write_text(
        slots_text(
            w,
            {},
            state_chunks={image: [(state_chunk_symbol(image, "u0"), sc)]},
            ptr_chunks={image: [(pointer_chunk_symbol(image, "u0"), pc)]},
        ),
        encoding="utf-8",
    )
    (tmp_path / "unit.c").write_text(
        '#include "native_slots.h"\n'
        "#define PORT(x) x\n" + sample + "\n".join(lines) + "\n"
        "void mutate_unit(void) { s_Data = 99; s_Bss = 123; s_Pairs[1].a = 77; s_Pairs[2].p = (void*)&s_Data; }\n"
        "int check_unit_initial(void) { return s_Data == 42 && s_Bss == 0 && s_Pairs[1].a == 2 && s_Pairs[2].p == 0; }\n",
        encoding="utf-8",
    )
    (tmp_path / "driver.c").write_text(
        "#include <assert.h>\n"
        "#include <string.h>\n"
        '#include "native_slots.h"\n'
        "extern void mutate_unit(void);\n"
        "extern int check_unit_initial(void);\n"
        "int main(void) {\n"
        "    int b15 = -1, i;\n"
        "    for (i = 0; i < native_image_count; i++) {\n"
        '        if (strcmp(native_images[i].id, "emi/battle/battle/15") == 0) b15 = i;\n'
        "    }\n"
        "    assert(b15 >= 0);\n"
        "    assert(native_images[b15].state_chunk_count == 1);\n"
        "    assert(native_images[b15].state_chunks[0].count == 5);\n"
        "    assert(native_images[b15].pointer_chunk_count == 1);\n"
        "    assert(native_images[b15].pointer_chunks[0].count == 3);\n"
        "    assert(native_images[b15].pointer_chunks[0].spans[1].count == 3ul);\n"
        "    assert(native_images[b15].pointer_chunks[0].spans[1].field_offset > 0ul);\n"
        "    assert(native_images[b15].pointer_chunks[0].spans[2].count == 2ul);\n"
        "    assert(native_images[b15].pointer_chunks[0].spans[2].field_offset ==\n"
        "           native_images[b15].pointer_chunks[0].spans[1].field_offset);\n"
        "    assert(check_unit_initial());\n"
        "    mutate_unit();\n"
        "    assert(!check_unit_initial());\n"
        "    native_image_reset(b15);\n"
        "    assert(check_unit_initial());\n"
        "    mutate_unit();\n"
        "    assert(!check_unit_initial());\n"
        "    native_slot_load(b15);\n"
        "    assert(check_unit_initial());\n"
        "    mutate_unit();\n"
        "    native_state_reset_all();\n"
        "    assert(check_unit_initial());\n"
        "    assert(native_slot_current[native_images[b15].slot] == -1);\n"
        "    return 0;\n"
        "}\n",
        encoding="utf-8",
    )
    _run_slot_driver(tmp_path, "unit.c")


@pytest.mark.slow
def test_native_emit_restores_missing_slot_header(tmp_path) -> None:
    from build.native import emit

    root = repo_layout().root
    header = tmp_path / "native_slots.h"
    emit(root, tmp_path, None, host_sdk=False)
    expected = header.read_bytes()
    header.unlink()
    emit(root, tmp_path, None, host_sdk=False)
    assert header.read_bytes() == expected


@pytest.mark.slow
def test_native_emit_reuses_content_cache(tmp_path) -> None:
    from build.native import emit

    root = repo_layout().root
    cache = tmp_path / "cache"
    first = tmp_path / "out1"
    second = tmp_path / "out2"
    assert emit(root, first, None, host_sdk=False, cache_dir=cache) == 0
    assert emit(root, second, None, host_sdk=False, cache_dir=cache) == 0
    assert (second / "sources.tsv").read_bytes() == (first / "sources.tsv").read_bytes()
    assert (second / "native_slots.h").read_bytes() == (
        first / "native_slots.h"
    ).read_bytes()
    assert (second / ".inputs").read_bytes() == (first / ".inputs").read_bytes()


def test_no_host_sdk_excludes_engine_sdk_units() -> None:
    from build.native import SDK_UNIT_PREFIX, native_unit_rows, stub_text, unit_rows

    root = repo_layout().root
    with_sdk = [src for _, src, _ in native_unit_rows(root, host_sdk=True)]
    without_sdk = [src for _, src, _ in native_unit_rows(root, host_sdk=False)]
    sdk_units = sorted(s for s in with_sdk if s.startswith(SDK_UNIT_PREFIX))
    assert sdk_units == [
        "src/engine/sdk/SpuInit.c",
        "src/engine/sdk/SsSetAutoKeyOffMode.c",
        "src/engine/sdk/SsUtAutoPan.c",
        "src/engine/sdk/SsUtAutoVol.c",
        "src/engine/sdk/SsUtReverbOff.c",
        "src/engine/sdk/stup2.c",
    ]
    hardware = SDK_UNIT_PREFIX + "SpuGetKeyStatus.c"
    assert hardware in {src for _, src, _ in unit_rows(root)}
    assert hardware not in with_sdk
    stub = stub_text(root, ["exe/slus_004_22"])
    assert "int SpuGetKeyStatus(unsigned int voices)" in stub
    assert "void SpuGetKeyStatus" not in stub
    assert not any(s.startswith(SDK_UNIT_PREFIX) for s in without_sdk)
    assert len(with_sdk) - len(without_sdk) == len(sdk_units)


def test_dwarf_pointer_span_check_catches_missing_fnptr_table(tmp_path) -> None:
    import subprocess

    from checks.native_pointers import check_binary

    src = tmp_path / "prog.c"
    src.write_text(
        "#include <stdio.h>\n"
        "#include <string.h>\n"
        "typedef void (*MyCb)(void);\n"
        "struct Row { int id; MyCb cbs[2]; };\n"
        "static void noop(void) {}\n"
        "struct Row g_Row = { 1, { noop, noop } };\n"
        "const int native_images[1] = { 0 };\n"
        "int main(int argc, char** argv) {\n"
        '    if (argc > 1 && strcmp(argv[1], "--dump-spans") == 0) {\n'
        "        const char* ref = (const char*)&native_images[0];\n"
        '        printf("R test g_Row %ld %lu\\n", (long)((const char*)&g_Row - ref), (unsigned long)sizeof(g_Row));\n'
        "        return 0;\n"
        "    }\n"
        "    return 0;\n"
        "}\n",
        encoding="utf-8",
    )
    exe = tmp_path / "prog"
    subprocess.run(["cc", "-g", "-std=gnu90", str(src), "-o", str(exe)], check=True)
    total, missing, errors = check_binary(exe)
    assert total == 1
    assert missing == 1
    assert len(errors) == 1
    assert "g_Row" in errors[0]
    assert "missing 2/2" in errors[0]


def test_unsized_interior_alias_arrays_never_emit_length_one() -> None:
    from build.native import _typed_lvalue, _unsized_array_count

    ptrs = frozenset({"Callback"})
    sizes = {"BattleSelectionType": 0x14, "FishingSceneCue": 0x24}

    assert _unsized_array_count("u8", "", 32, ptrs, sizes) == 32
    assert _unsized_array_count("u16", "[7]", 28, ptrs, sizes) == 2
    assert (
        _unsized_array_count(
            "volatile BattleSelectionType", "", 228 * 0x14 - 0x10, ptrs, sizes
        )
        == 228
    )
    assert (
        _unsized_array_count("u8", "[sizeof(FishingSceneCue)]", 808, ptrs, sizes) == 23
    )
    assert _unsized_array_count("u16", "", 2, ptrs, sizes) is None
    assert _unsized_array_count("UnknownType", "", 64, ptrs, sizes) is None

    assert _typed_lvalue("u8", "[]", "p + 1", count=32) == "(*(u8 (*)[32])(p + 1))"
    assert (
        _typed_lvalue("u16", "[][7]", "p + 16", count=2) == "(*(u16 (*)[2][7])(p + 16))"
    )
    assert _typed_lvalue("u8", "[]", "p + 1", count=None) == "((u8*)(p + 1))"
    assert (
        _typed_lvalue("u16", "[][7]", "p + 16", count=None) == "((u16 (*)[7])(p + 16))"
    )
    assert _typed_lvalue("u16", "[][7]", "p + 16", count=1) == "((u16 (*)[7])(p + 16))"


def test_game_headers_leave_hook_defaults_to_callers(tmp_path) -> None:
    import subprocess

    from build.native import emit_host_psyq_headers

    root = repo_layout().root
    emit_host_psyq_headers(root, tmp_path)
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-DTARGET_PSX=0",
            "-D_LANGUAGE_C",
            "-DLANGUAGE_C",
            "-Iinclude",
            "-Isrc",
            "-isystem",
            str(tmp_path),
            "-fsyntax-only",
            "-xc",
            "-",
        ],
        cwd=root,
        input="""#include "game.h"
#if defined(HOOK_RESUME_SITE) || defined(HOOK_EMI_LOAD_ENTRY) || defined(HOOK_VIEWPORT_LEFT)
#error Game headers installed host defaults
#endif
#define HOOK_RESUME_SITE(site) ((site) + 10)
#define HOOK_EMI_LOAD_ENTRY(arg, first, size) (size)
#include "hooks/hooks.h"
typedef char resume_override[(HOOK_RESUME_SITE(HOOK_RESUME_MAIN_LOOP) == 11) ? 1 : -1];
typedef char overlay_override[(HOOK_EMI_LOAD_ENTRY(0, 0, 7) == 7) ? 1 : -1];
""",
        text=True,
        check=True,
    )


def test_native_consumer_selects_one_provider_without_smoke_stubs(tmp_path) -> None:
    import subprocess

    # Give the target graph a single pre-generated unit instead of emitting every image.
    (tmp_path / "CMakeLists.txt").write_text(
        """cmake_minimum_required(VERSION 3.24)
project(consumer C)
set(BLD "${CMAKE_BINARY_DIR}/decomp")
set(BOF3_DECOMP_NATIVE_PRELUDE "${BLD}/prelude.h")
find_program(BOF3_DECOMP_GENERATOR_PYTHON true REQUIRED)
file(WRITE "${BLD}/native/sources.tsv" "unit.c\\t${BLD}\\texe/main\\n")
file(WRITE "${BLD}/native/unit.c" "")
file(WRITE "${BLD}/native/slots.c" "")
add_library(compat INTERFACE)
add_library(other INTERFACE)
add_subdirectory("${ROOT}" "${BLD}")
get_target_property(provider native_game LINK_LIBRARIES)
if(NOT provider STREQUAL "compat" OR TARGET native_stub OR TARGET native-smoke)
  message(FATAL_ERROR "Unexpected native platform: ${provider}")
endif()
"""
    )
    configure = ["cmake", "-S", ".", "-B", "out", f"-DROOT={repo_layout().root}"]
    for target, error in (
        ("", "A native prelude requires"),
        ("missing", "must name one existing target"),
        ("compat;other", "must name one existing target"),
        ("compat", ""),
    ):
        result = subprocess.run(
            [*configure, f"-DBOF3_DECOMP_NATIVE_PSYQ_TARGET={target}"],
            cwd=tmp_path,
            capture_output=True,
            text=True,
            check=False,
        )
        if error:
            assert result.returncode != 0
            assert error in result.stderr
        else:
            assert result.returncode == 0, result.stderr


def test_native_consumer_owns_its_targets(tmp_path) -> None:
    import subprocess

    # Stand in for the two generators with a complete, two-image manifest.
    (tmp_path / "CMakeLists.txt").write_text(
        r"""cmake_minimum_required(VERSION 3.24)
project(consumer C)
include("${ROOT}/cmake/native.cmake")
find_program(python true REQUIRED)
set(out "${CMAKE_BINARY_DIR}/generated files")
set(dir "${out}/native")
file(WRITE "${dir}/sources.tsv"
  "exe+main/main.c\t${out}/local\texe/main\n"
  "emi+area/area.c\t${out}/local\temi/area\n")
file(WRITE "${out}/local/local.h" "#define LOCAL 1\n")
file(WRITE "${out}/prelude.h" "#define PRELUDE 1\n")
file(WRITE "${dir}/native_slots.h" "")
file(WRITE "${dir}/slots.c" "#ifdef PROVIDER\n#error provider leaked\n#endif\nint slot;\n")
foreach(image IN ITEMS exe+main emi+area)
  file(WRITE "${dir}/${image}/prefix.h" "")
  file(WRITE "${out}/images/${image}.image.h" "")
endforeach()
file(WRITE "${dir}/exe+main/main.c" "
#include <local.h>
#if TARGET_PSX || !defined(TARGET_PSX) || !defined(LANGUAGE_C) || !defined(_LANGUAGE_C)
#error missing game definitions
#endif
typedef char check[(char)-1 > 0 && PROVIDER && PRELUDE && LOCAL && CALLER ? 1 : -1];
int value(void) { return CALLER; }
")
file(WRITE "${dir}/emi+area/area.c" "int area;\n")
decomp_prepare(game PYTHON "${python}" OUTPUT_DIR "${out}")
decomp_module_sources(units game exe/main)
decomp_source(unit game exe/main main.c)
if(NOT units STREQUAL unit OR NOT game_MODULES STREQUAL "exe/main;emi/area"
   OR NOT "${dir}/native_slots.h" IN_LIST game_HEADERS OR TARGET native_game OR TARGET native_stub)
  message(FATAL_ERROR "Unexpected game manifest or targets")
endif()
add_library(compat INTERFACE)
target_compile_definitions(compat INTERFACE PROVIDER=1)
foreach(kind IN ITEMS STATIC SHARED)
  add_library(${kind}_game ${kind})
  target_compile_definitions(${kind}_game PRIVATE CALLER=1)
  decomp_target_game(${kind}_game game PROVIDER "${provider}" PRELUDE "${out}/prelude.h" MODULES exe/main)
  get_target_property(selected ${kind}_game SOURCES)
  if(NOT selected STREQUAL unit)
    message(FATAL_ERROR "Unexpected sources: ${selected}")
  endif()
endforeach()
add_library(slots OBJECT)
decomp_target_slots(slots game)
"""
    )
    configure = ["cmake", "-S", ".", "-B", "out", f"-DROOT={repo_layout().root}"]
    for provider in ("", "missing", "compat;slots"):
        result = subprocess.run(
            [*configure, f"-Dprovider={provider}"],
            check=False,
            cwd=tmp_path,
            capture_output=True,
            text=True,
        )
        assert result.returncode != 0
        assert "PROVIDER must name one existing target" in result.stderr
    subprocess.run([*configure, "-Dprovider=compat"], cwd=tmp_path, check=True)
    subprocess.run(["cmake", "--build", "out"], cwd=tmp_path, check=True)


def test_matching_rejects_host_hooks() -> None:
    import subprocess

    for header, override in (
        ("runtime", "HOOK_RESUME_SITE(site)=save(site)"),
        ("runtime", "HOOK_FIELD_CAMERA(f,a,s,c,x,y,z)=observe(c)"),
        ("runtime", "HOOK_FIELD_CAMERA_RESET()=reset()"),
        ("overlay", "HOOK_EMI_LOAD_ENTRY(arg,first,size)=1"),
        ("viewport", "DECOMP_FEATURE_WIDESCREEN=1"),
    ):
        result = subprocess.run(
            ["cc", "-E", "-Iinclude", "-DTARGET_PSX=1", f"-D{override}", "-xc", "-"],
            cwd=repo_layout().root,
            input=f'#include "hooks/{header}.h"\n',
            capture_output=True,
            text=True,
            check=False,
        )
        assert result.returncode != 0, override
        assert "matching build" in result.stderr


def test_native_widescreen_bounds_and_hook_calls(tmp_path) -> None:
    import subprocess

    src = tmp_path / "viewport.c"
    src.write_text(
        """\
#include <assert.h>
#define DECOMP_FEATURE_WIDESCREEN 1
#define HOOK_VIEWPORT_LEFT() (++left_calls, left)
#define HOOK_VIEWPORT_RIGHT() (++right_calls, right)
#include "hooks/hooks.h"
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define ANGLE_45 512
#define ACTOR_FLAG_OFFSCREEN 1
static int left, right = SCREEN_WIDTH, left_calls, right_calls, drawn;
static struct { int vx, vz; } g_AreaCameraAngle = { -682, ANGLE_45 };
static struct { struct { int flags; } header; } sprite;

static void draw(u16 x, u16 y) {
    drawn = 0;
    VIEWPORT_SPRITE_CULL(&sprite, x, y);
    drawn = 1;
}

int main(void) {
    int x;
    for (x = -32768; x <= 32767; ++x) {
        assert(VIEWPORT_CELL_CULL_X(x) == ((u16)(x + 0x32) >= 0x1A5U));
        draw(x, 0);
        assert(drawn == ((u16)(x + 0x40) <= 0x1C0));
        assert(sprite.header.flags == !drawn);
    }
    assert(VIEWPORT_RING_INSET(4) == 4);
    /* Bridge clouds and both desert sky layers scroll in 256-pixel tiles. */
    assert(VIEWPORT_CLOUD_START() == 0);
    for (x = 0; x <= 120; ++x) {
        int phase;
        left = -x;
        right = SCREEN_WIDTH + x;
        for (phase = 0; phase < 256; ++phase) {
            assert(phase + (VIEWPORT_CLOUD_START() - 1) * 256 <= left);
            assert(phase + 2 * 256 >= right);
        }
        assert(VIEWPORT_LEFT_IF(1, 0) == left);
        assert(VIEWPORT_RIGHT_IF(1, 320) == right);
        assert(VIEWPORT_LEFT_IF(0, 60) == 60);
        assert(VIEWPORT_RIGHT_IF(0, 260) == 260);
    }
    left = -40;
    right = 361;
    left_calls = right_calls = 0;
    assert(VIEWPORT_RING_INSET(10) == 2);
    assert(left_calls == 1 && right_calls == 1);
    assert(VIEWPORT_RING_INSET(8) == 0);
    assert(VIEWPORT_RING_INSET(1) == 0);
    /* Both extra flanks skip the gameplay RNG. The original columns still consume it. */
    for (x = 0; x < 26; ++x) {
        assert(DecompWs_MarginRecord(x, 1, 4, 0, 28) == (x < 3 || x >= 23));
        assert(!DecompWs_MarginRecord(x, 1, 1, 0, 28));
    }
    for (x = 0; x < 28; ++x) {
        assert(DecompWs_MarginRecord(x, 0, 4, 1, 28) == (x < 2 || x >= 26));
        assert(!DecompWs_MarginRecord(x, 0, 1, 1, 28));
    }
    left_calls = right_calls = 0;
    assert(!VIEWPORT_CELL_CULL_X(-210));
    assert(left_calls == 1 && right_calls == 1);
    assert(VIEWPORT_CELL_CULL_X(-211));
    assert(!VIEWPORT_CELL_CULL_X(531));
    assert(VIEWPORT_CELL_CULL_X(532));
    left_calls = right_calls = 0;
    assert(!VIEWPORT_SCENE_CULL_X(-210));
    assert(left_calls == 1 && right_calls == 1);
    assert(VIEWPORT_SCENE_CULL_X(-211));
    assert(!VIEWPORT_SCENE_CULL_X(531));
    assert(VIEWPORT_SCENE_CULL_X(532));
    /* Vertical cell, part, sprite-pair, and scene cull margins on widescreen. */
    assert(!VIEWPORT_CELL_CULL_Y(-320));
    assert(VIEWPORT_CELL_CULL_Y(-321));
    assert(!VIEWPORT_CELL_CULL_Y(480));
    assert(VIEWPORT_CELL_CULL_Y(481));
    assert(VIEWPORT_PART_VISIBLE_Y(-256, 0x95, 0x1C1U));
    assert(!VIEWPORT_PART_VISIBLE_Y(-257, 0x95, 0x1C1U));
    assert(VIEWPORT_PART_VISIBLE_Y(440, 0x95, 0x1C1U));
    assert(!VIEWPORT_PART_VISIBLE_Y(441, 0x95, 0x1C1U));
    assert(VIEWPORT_SPRITE_PAIR_VISIBLE_Y(-256, 440));
    assert(!VIEWPORT_SPRITE_PAIR_VISIBLE_Y(-257, 440));
    assert(!VIEWPORT_SPRITE_PAIR_VISIBLE_Y(-256, 441));
    assert(!VIEWPORT_SCENE_CULL_Y(-256));
    assert(VIEWPORT_SCENE_CULL_Y(-257));
    assert(!VIEWPORT_SCENE_CULL_Y(440));
    assert(VIEWPORT_SCENE_CULL_Y(441));
    /* Sprite draw cull widens by +0x60 + margin/4 horizontally and +0x40 vertically
     * while ACTOR_FLAG_OFFSCREEN stays tied to retail bounds. */
    draw(-210, 368);
    assert(drawn && sprite.header.flags);
    draw(-211, 368);
    assert(!drawn && sprite.header.flags);
    draw(531, -128);
    assert(drawn && sprite.header.flags);
    draw(532, -128);
    assert(!drawn && sprite.header.flags);
    draw(0, 369);
    assert(!drawn && sprite.header.flags);
    draw(0, -129);
    assert(!drawn && sprite.header.flags);
    /* The sand fan uses a different projected pitch on alternate facings. */
    assert(DecompWs_DesertPad(0, 1) == 0);
    assert(DecompWs_DesertPad(1, 0) == 1);
    assert(DecompWs_DesertPad(416, 1) == 21);
    assert(DecompWs_DesertPad(416, 0) == 16);
    /* The next row must connect the step to this room, never to a
     * disconnected surface. A sculpted edge retains its platform. */
    {
        const u32 entries[5] = { 0, 0, 0, 0, 1u << 30 };
        const u16 caps[4] = { 4, 0, 4, 4 };
        const u16 tiles[8] = { 1, 0, 1, 0, 2, 4, 0, 0 };
        const u16 gap[6] = { 1, 0, 0, 0, 1, 2 };
        const s8 flat[4] = { -24, -24, -24, -24 };
        const s8 ledge[4] = { 16, -24, 16, -24 };
        const u16 rotated[6] = { 1, 1, 2, 0, 0, 4 };
        assert(DecompWs_SteppedEdge(entries, tiles, 2, 4, 0, 0, 0));
        assert(DecompWs_SteppedEdge(entries, rotated, 3, 2, 0, 0, 1));
        assert(!DecompWs_SteppedEdge(entries, tiles, 2, 2, 0, 0, 0));
        assert(!DecompWs_SteppedEdge(entries, tiles, 2, 4, 1, 0, 0));
        assert(!DecompWs_SteppedEdge(entries, tiles, 2, 4, 0, 3, 1));
        assert(!DecompWs_SteppedEdge(entries, tiles, 2, 4, 0, 2, 0));
        assert(!DecompWs_SteppedEdge(entries, gap, 2, 3, 0, 0, 0));
        assert(!DecompWs_SteppedEdge(entries, caps, 2, 2, 0, 0, 0));
        assert(DecompWs_WallList(0, 0, 12, 1, flat) == 0);
        assert(DecompWs_WallList(1, 1u << 15, 11, 1, flat) == 1);
        assert(DecompWs_WallList(0, 0, 12, 1, ledge) == 2);
        assert(DecompWs_WallList(1, 0, 11, 0, flat) == 3);
    }
    /* Floor-div outer-ring coordinate mapping and bijection inverse. */
    {
        int px, py, origin_x = 12, origin_y = 34;
        for (px = -24; px <= 79; ++px) {
            for (py = -14; py <= 41; ++py) {
                int tx = DecompWs_ExtTileX(origin_x, px, py);
                int ty = DecompWs_ExtTileY(origin_y, px, py);
                int dx = tx - origin_x;
                int dy = ty - origin_y;
                assert(dx + dy == px);
                assert(DecompWs_FloorDiv2(dx - dy) == py);
                if (px >= 0) {
                    assert(tx == origin_x + (px + 1) / 2 + py);
                    assert(ty == origin_y + px / 2 - py);
                }
            }
        }
        assert(DecompWs_FloorDiv2(-1) == -1);
        assert(DecompWs_FloorDiv2(-2) == -1);
        assert(DecompWs_FloorDiv2(-3) == -2);
        assert(DecompWs_ExtPadCols(0, 0) == 0 && DecompWs_ExtPadRows(0, 0) == 0);
        assert(DecompWs_ExtPadCols(0, 1) == 16 && DecompWs_ExtPadRows(0, 1) == 28);
        assert(DecompWs_ExtPadCols(500, 0) == 28 && DecompWs_ExtPadRows(500, 0) == 48);
        assert(!DecompWs_InExtBand(0, 0, 48, 28));
        assert(!DecompWs_InExtBand(54, 27, 48, 28));
        assert(DecompWs_InExtBand(55, 27, 48, 28));
        assert(DecompWs_InExtBand(-1, 0, 48, 28));
        assert(DecompWs_InExtBand(56, 0, 48, 28));
        assert(DecompWs_InExtBand(0, -1, 48, 28));
        assert(DecompWs_InExtBand(0, 28, 48, 28));
        assert(!DecompWs_InExtBand(-49, 0, 48, 28));
        assert(!DecompWs_InExtBand(0, 56, 48, 28));
        /* Inner-ring flank columns skipped by inset are included in the extended band. */
        assert(DecompWs_InExtBandInset(0, 0, 48, 28, 3));
        assert(DecompWs_InExtBandInset(0, 2, 48, 28, 3));
        assert(!DecompWs_InExtBandInset(0, 3, 48, 28, 3));
        assert(!DecompWs_InExtBandInset(0, 24, 48, 28, 3));
        assert(DecompWs_InExtBandInset(0, 25, 48, 28, 3));
        assert(DecompWs_InExtBandInset(55, 14, 48, 28, 3));
    }
    left = 0;
    right = SCREEN_WIDTH;
    /* Rotated 4:3 widens cell X cull pad to 160 so rotated tiles do not notch at edges. */
    g_AreaCameraAngle.vz = ANGLE_45 + 64;
    assert(!VIEWPORT_CELL_CULL_X(-160));
    assert(VIEWPORT_CELL_CULL_X(-161));
    assert(!VIEWPORT_CELL_CULL_X(480));
    assert(VIEWPORT_CELL_CULL_X(481));
    g_AreaCameraAngle.vz = ANGLE_45;
    assert(!VIEWPORT_SCENE_CULL_X(-60));
    assert(VIEWPORT_SCENE_CULL_X(-61));
    assert(!VIEWPORT_SCENE_CULL_X(380));
    assert(VIEWPORT_SCENE_CULL_X(381));
    return 0;
}
""",
        encoding="utf-8",
    )
    exe = tmp_path / "viewport"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-Wall",
            "-Wextra",
            "-Werror",
            f"-I{repo_layout().root / 'include'}",
            str(src),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)


def test_clang_searches_the_unit_directory_from_the_source_manifest(tmp_path) -> None:
    import shutil

    import pytest

    from checks.native_clang import main

    if not shutil.which("clang"):
        pytest.skip("clang not installed")

    native = tmp_path / "native"
    native.mkdir()
    headers = tmp_path / "headers"
    headers.mkdir()
    (headers / "unit_private.h").write_text("int value;\n")
    (native / "clang.rsp").write_text("-DTARGET_PSX=0\n")
    (native / "unit.c").write_text(
        '#include "unit_private.h"\nint target = TARGET_PSX;\n'
    )
    (native / "sources.tsv").write_text(f"unit.c\t{headers}\timage\n")
    assert main(["native_clang.py", str(tmp_path)]) == 0


def test_section_sound_adds_the_bank_before_narrowing(tmp_path) -> None:
    import subprocess

    exe = tmp_path / "section"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-Werror=cast-function-type",
            "-Iinclude",
            "-Isrc",
            "-xc",
            "-",
            "-o",
            str(exe),
        ],
        cwd=repo_layout().root,
        input="""#include "slus/sound.h"
static u16 received;
static u32 calls;
void SND_SEPlay(u16 cue) {
    ++calls;
    received = cue;
}
int main(void) {
    u32 section;
    for (section = 0; section <= 0xffff; ++section) {
        SND_PlaySectionSE((u16)section);
        if (received != (u16)(section + 0x100u) || calls != section + 1)
            return 1;
    }
    return 0;
}
""",
        text=True,
        check=True,
    )
    subprocess.run([str(exe)], check=True)


def test_interior_offset_macros_do_not_clobber_header_macros(tmp_path) -> None:
    from build.native import emit

    root = repo_layout().root
    emit(root, tmp_path, None, host_sdk=False)
    wrapper = (
        tmp_path / "emi+etc+commu00+00" / "overlays+commu+commu00+00+fairy_village.c"
    ).read_text(encoding="utf-8")
    for sym in (
        "g_FairyCultureThresholds",
        "g_FairyJobProgressCaps",
        "g_FairyMusicLevelCaps",
    ):
        assert f"#ifndef {sym}\n#define {sym} " in wrapper
        assert f"#define NATIVE_DATA_MACRO_{sym}\n#endif\n" in wrapper
        assert (
            f"#ifdef NATIVE_DATA_MACRO_{sym}\n"
            f"#undef {sym}\n"
            f"#undef NATIVE_DATA_MACRO_{sym}\n"
            f"#endif\n"
        ) in wrapper


def test_bss_alias_widths_match_fake_alias_decls(tmp_path) -> None:
    import re
    import subprocess

    from build.native import emit_host_psyq_headers

    root = repo_layout().root
    bss = (root / "include/match/bss_aliases.h").read_text(encoding="utf-8")
    aliases = {
        m.group(1): m.group(2).strip()
        for m in re.finditer(r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+(.+)$", bss, re.M)
        if m.group(1) != "MATCH_BSS_ALIASES_H"
    }
    decls: dict[str, set[str]] = {}
    for path in list(root.glob("src/**/*.[ch]")) + list(root.glob("include/**/*.h")):
        if "psyq/" in path.as_posix():
            continue
        text = path.read_text(encoding="utf-8", errors="ignore")
        for m in re.finditer(r"FAKE_ALIAS_DECL\(\s*([^)]+)\)", text):
            inner = " ".join(m.group(1).split())
            dm = re.match(
                r"^(?:const\s+|volatile\s+)*([A-Za-z_][\w\s\*]*?)\s*\b([A-Za-z_]\w*)\s*(\[[^\]]*\])?$",
                inner,
            )
            if dm and not dm.group(3) and dm.group(2) in aliases:
                decls.setdefault(dm.group(2), set()).add(dm.group(1).strip())

    assert decls, "expected scalar FAKE_ALIAS_DECL entries matching bss_aliases.h"
    psyq = tmp_path / "psyq"
    emit_host_psyq_headers(root, psyq)
    lines = [
        '#include "game.h"',
        '#include "engine/slus/slus.h"',
        '#include "engine/game/00/game_00.h"',
        '#include "match/bss_aliases.h"',
        "extern u8 g_SaveCardDirectory[256];",
    ]
    idx = 0
    for name in sorted(decls):
        for typ in sorted(decls[name]):
            lines.append(
                f"typedef char check_{idx}_{name}[(sizeof({typ}) == sizeof({name})) ? 1 : -1];"
            )
            idx += 1
    src = tmp_path / "check_bss_widths.c"
    src.write_text("\n".join(lines) + "\n", encoding="utf-8")
    res = subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-DTARGET_PSX=0",
            "-D_LANGUAGE_C",
            "-DLANGUAGE_C",
            f"-I{root / 'include'}",
            f"-I{root / 'src'}",
            "-isystem",
            str(psyq),
            "-fsyntax-only",
            str(src),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert res.returncode == 0, res.stderr


def test_no_overlay_defines_non_alias_slus_bss_symbol() -> None:
    """Overlay symbol tables must never define non-alias data symbols in SLUS BSS; otherwise native builds allocate a detached copy disconnected from the resident global."""
    import re

    root = repo_layout().root
    slus_text = (root / "config/symbols/exe+slus_004_22.toml").read_text(
        encoding="utf-8"
    )
    slus_bss: list[tuple[str, int, int]] = []
    for m in re.finditer(r"^([A-Za-z_]\w*)\s*=\s*\{([^\n]+)\}", slus_text, re.M):
        name, body = m.group(1), m.group(2)
        if "alias = true" in body or 'type = "func"' in body:
            continue
        am = re.search(r"addr\s*=\s*(0x[0-9A-Fa-f]+)", body)
        if not am:
            continue
        addr = int(am.group(1), 16)
        if 0x80140000 <= addr < 0x8014A000:
            sm = re.search(r"size\s*=\s*(0x[0-9A-Fa-f]+|\d+)", body)
            size = int(sm.group(1), 0) if sm else 1
            slus_bss.append((name, addr, size))

    bad: list[str] = []
    for path in sorted((root / "config/symbols").glob("emi+*.toml")):
        text = path.read_text(encoding="utf-8")
        for m in re.finditer(r"^([A-Za-z_]\w*)\s*=\s*\{([^\n]+)\}", text, re.M):
            name, body = m.group(1), m.group(2)
            if "alias = true" in body or 'type = "func"' in body:
                continue
            am = re.search(r"addr\s*=\s*(0x[0-9A-Fa-f]+)", body)
            if not am:
                continue
            addr = int(am.group(1), 16)
            if 0x80140000 <= addr < 0x8014A000:
                owners = [n for n, a, s in slus_bss if a <= addr < a + s]
                if owners:
                    bad.append(f"{path.name}: {name} @ 0x{addr:08X} overlaps {owners}")
    assert not bad, "Non-alias overlay SLUS BSS symbols found:\n" + "\n".join(bad)


def test_area_trigger_hooks_forward_coordinates() -> None:
    """Area and return-point hook prototypes must retain their coordinate arguments."""
    import re

    from build.native import prototypes

    root = repo_layout().root
    header = (root / "src/engine/game/00/game_00.h").read_text(encoding="utf-8")
    found = prototypes(header)
    data = (root / "src/engine/game/00/data.c").read_text(encoding="utf-8")
    rows = re.findall(
        r"\{\s*(AREA_ID_\w+),\s*\{\s*0,\s*0,\s*0\s*\},\s*(?:\(Callback\))?func_([0-9A-F]{8})\s*\}",
        data,
    )
    assert len(rows) == 28 and len({address for _, address in rows}) == 19
    maps = dict(
        re.findall(
            r"(AREA_ID_\w+)\s*=\s*(\d+)", (root / "include/area/map.h").read_text()
        )
    )
    areas = root / "src/overlays/area"
    for map_id, address in rows:
        area = f"area{int(maps[map_id]):03d}"
        symbols = "\n".join(
            p.read_text(encoding="utf-8")
            for p in sorted((root / "config/symbols").glob(f"*+{area}+*.toml"))
        )
        target = re.search(rf'^(\w+) = .*?0x{address}, type = "func"', symbols, re.M)
        assert target, map_id
        source = "\n".join(
            p.read_text(encoding="utf-8")
            for p in sorted((areas / area).rglob("*.[hc]"))
        )
        if "Area_FairyVillageCells.inc.c" in source:
            source += (areas / "shared/Area_FairyVillageCells.inc.c").read_text()
        declaration = re.search(rf"\b(u8|s32)\s+{target[1]}\(([^)]*)\)", source)
        assert declaration, map_id
        ret, params = found[f"func_{address}"]
        assert ret == declaration[1] and len(params) == 2, map_id
        assert [p.split()[0] for p in params] == [
            p.split()[0] for p in declaration[2].split(",")
        ], map_id

    scene = (root / "src/engine/state/scene/scene_return_point.c").read_text(
        encoding="utf-8"
    )
    for name, args in re.findall(r"return (func_[0-9A-F]{8})\(([^)]*)\);", scene):
        expected = 0 if not args.strip() else len(args.split(","))
        assert len(found[name][1]) == expected, name


def test_bundle_helpers_isolate_assert_size_and_guarded_headers(tmp_path) -> None:
    """Archive bundling separates ASSERT_SIZE enums and guarded header prefix diffs."""
    from pathlib import Path

    from build.native import (
        _archive_group_key,
        _build_archive_bundles,
        _split_generated_data_unit,
        _undef_epilogue,
        _unit_tag_defs,
    )

    assert _archive_group_key("exe/slus_004_22") == "exe"
    assert _archive_group_key("emi/etc/game/00") == "etc_game"
    assert _archive_group_key("emi/etc/start/08") == "etc"
    assert _archive_group_key("emi/world01/area020/13") == "world01"

    epilogue = _undef_epilogue(
        ["g_Foo", "g_Bar"],
        {"LOCAL_M", "GUARD_H"},
    )
    assert "#undef g_Foo\n" in epilogue
    assert "#undef g_Bar\n" in epilogue
    assert "#undef LOCAL_M\n" in epilogue
    assert "GUARD_H" not in epilogue
    for protected in ("PSX_ADDR", "HOOK_FRAME_BOUNDARY", "HOOK_LOGO_MOVIE"):
        assert f"#undef {protected}" not in epilogue

    # Unguarded static header included by data.c must block folding.
    bad_hdr = tmp_path / "static_helper.h"
    bad_hdr.write_text("static int helper(void) { return 1; }\n", encoding="utf-8")
    can_fold, need_slots, _ = _split_generated_data_unit(
        f'#include "prefix.h"\n#include "native_slots.h"\n#include "{bad_hdr.as_posix()}"\n',
        exclude_widescreen=False,
    )
    assert not can_fold
    assert need_slots

    # ASSERT_SIZE in an .inc.c creates a synthetic psx_sizeof_<T> collision token.
    unit_dir = tmp_path / "u"
    unit_dir.mkdir()
    src_a = unit_dir / "a.c"
    src_a.write_text("ASSERT_SIZE(Cell2, 2);\n", encoding="utf-8")
    assert "psx_sizeof_Cell2" in _unit_tag_defs(tmp_path, src_a)

    # Guarded shared header whose identifier has differing prefix.h mappings blocks merge.
    out = tmp_path / "out"
    out.mkdir()
    shared_h = tmp_path / "shared.h"
    shared_h.write_text(
        "#ifndef SHARED_H\n#define SHARED_H\nextern int g_Shared;\n#endif\n",
        encoding="utf-8",
    )
    u1 = tmp_path / "u1.c"
    u2 = tmp_path / "u2.c"
    u3 = tmp_path / "u3.c"
    for p in (u1, u2, u3):
        p.write_text(
            f'#include "{shared_h.name}"\nint f(void) {{ return 0; }}\n',
            encoding="utf-8",
        )

    def _rec(img: str, src: Path) -> dict[str, object]:
        return {
            "image": img,
            "path": out / f"{img.replace('/', '+')}.c",
            "rel": f"{img.replace('/', '+')}.c",
            "batch": [
                {
                    "source": src.relative_to(tmp_path).as_posix(),
                    "body": "int f(void) { return 0; }\n",
                    "need_slots": False,
                    "statics": frozenset(),
                    "macros": frozenset(),
                    "typedefs": frozenset(),
                    "tags": frozenset(),
                    "unit_dir": tmp_path.as_posix(),
                }
            ],
            "unit_dirs": tmp_path.as_posix(),
            "member_rels": src.name,
            "skip_pch": False,
        }

    records = [
        _rec("emi/world01/area001/13", u1),
        _rec("emi/world01/area002/13", u2),
        _rec("emi/world01/area003/13", u3),
    ]
    spelled = {
        "emi/world01/area001/13": {"g_Shared": "g_Shared__a1"},
        "emi/world01/area002/13": {"g_Shared": "g_Shared__a1"},
        "emi/world01/area003/13": {"g_Shared": "g_Shared__a3"},
    }
    res = _build_archive_bundles(tmp_path, out, records, spelled, set())
    # a1 and a2 share identical prefix mapping and merge; a3 differs and stays separate.
    assert len(res) == 2
    assert any(str(r["rel"]).startswith("_archive/") for r in res)


def test_archive_bundle_preserves_host_prelude_macros(tmp_path) -> None:
    """Bundled multi-image TUs include native_preamble.h once and preserve arbitrary prelude macros."""
    import subprocess
    from pathlib import Path

    from build.native import (
        _NATIVE_HOOK_PREAMBLE,
        _build_archive_bundles,
        _unit_bundle_hazards,
        flat,
    )

    out = tmp_path / "out"
    out.mkdir()
    (out / "native_preamble.h").write_text(
        "/* TU-scoped host hook fallbacks. */\n" + _NATIVE_HOOK_PREAMBLE,
        encoding="utf-8",
    )
    for img in ("emi/world01/area001/13", "emi/world01/area002/13"):
        d = out / flat(img)
        d.mkdir(parents=True)
        (d / "prefix.h").write_text(
            f"#define g_Local g_Local__{flat(img)}\n",
            encoding="utf-8",
        )
    d1 = tmp_path / "d1"
    d2 = tmp_path / "d2"
    d1.mkdir()
    d2.mkdir()
    u1 = d1 / "u1.c"
    u2 = d2 / "u2.c"
    u1.write_text(
        "#ifndef CUSTOM_PORT_HOOK\n"
        "#define CUSTOM_PORT_HOOK() 0\n"
        "#endif\n"
        "#define LOCAL_UNIT_A 1\n",
        encoding="utf-8",
    )
    u2.write_text(
        "#ifndef CUSTOM_PORT_HOOK\n"
        "#define CUSTOM_PORT_HOOK() 0\n"
        "#endif\n"
        "#define LOCAL_UNIT_B 2\n",
        encoding="utf-8",
    )
    _, _, _, m1, _ = _unit_bundle_hazards(tmp_path, u1, None)
    _, _, _, m2, _ = _unit_bundle_hazards(tmp_path, u2, None)
    assert "CUSTOM_PORT_HOOK" not in m1
    assert "CUSTOM_PORT_HOOK" not in m2
    assert "LOCAL_UNIT_A" in m1
    assert "LOCAL_UNIT_B" in m2

    def _rec(
        img: str,
        src: Path,
        unit_dir: Path,
        fn: str,
        addr: str,
        macros: frozenset[str],
    ) -> dict[str, object]:
        return {
            "image": img,
            "path": out / f"{flat(img)}.c",
            "rel": f"{flat(img)}.c",
            "batch": [
                {
                    "source": src.relative_to(tmp_path).as_posix(),
                    "body": (
                        f"void* {fn}(void) {{\n"
                        "    HOOK_FRAME_BOUNDARY();\n"
                        "    (void)HOOK_LOGO_MOVIE();\n"
                        "    (void)CUSTOM_PORT_HOOK();\n"
                        f"    return PSX_ADDR({addr});\n"
                        "}\n"
                    ),
                    "need_slots": False,
                    "statics": frozenset(),
                    "macros": macros,
                    "typedefs": frozenset(),
                    "tags": frozenset(),
                    "unit_dir": unit_dir.as_posix(),
                }
            ],
            "unit_dirs": unit_dir.as_posix(),
            "member_rels": src.name,
            "skip_pch": False,
        }

    records = [
        _rec("emi/world01/area001/13", u1, d1, "img_one_call", "0x80010000u", m1),
        _rec("emi/world01/area002/13", u2, d2, "img_two_call", "0x80020000u", m2),
    ]
    spelled = {
        "emi/world01/area001/13": {"g_Local": "g_Local__1"},
        "emi/world01/area002/13": {"g_Local": "g_Local__2"},
    }
    bundled = _build_archive_bundles(tmp_path, out, records, spelled, set())
    assert len(bundled) == 1
    bundle_c = Path(str(bundled[0]["path"]))
    text = bundle_c.read_text(encoding="utf-8")
    assert text.count('#include "native_preamble.h"') == 1
    assert "#undef PSX_ADDR" not in text
    assert "#undef HOOK_FRAME_BOUNDARY" not in text
    assert "#undef HOOK_LOGO_MOVIE" not in text
    assert "#undef CUSTOM_PORT_HOOK" not in text
    assert "#undef LOCAL_UNIT_A" in text
    assert "#undef LOCAL_UNIT_B" in text

    prelude = tmp_path / "port_prelude.h"
    prelude.write_text(
        "extern void* custom_host_ptr(unsigned int addr);\n"
        "extern void custom_frame_boundary(void);\n"
        "extern int custom_logo_movie(void);\n"
        "extern int custom_port_hook(void);\n"
        "#define PSX_ADDR(addr) custom_host_ptr((unsigned int)(addr))\n"
        "#define HOOK_FRAME_BOUNDARY() custom_frame_boundary()\n"
        "#define HOOK_LOGO_MOVIE() custom_logo_movie()\n"
        "#define CUSTOM_PORT_HOOK() custom_port_hook()\n",
        encoding="utf-8",
    )
    obj = tmp_path / "bundle.o"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-Wall",
            "-Wextra",
            "-Werror",
            f"-I{out}",
            "-include",
            str(prelude),
            "-c",
            str(bundle_c),
            "-o",
            str(obj),
        ],
        check=True,
    )
    nm = subprocess.run(
        ["nm", "-u", str(obj)], capture_output=True, text=True, check=True
    )
    undefs = {
        line.strip().split()[-1] for line in nm.stdout.splitlines() if line.strip()
    }
    for forbidden in (
        "native_psx_addr",
        "native_on_frame_boundary",
        "native_play_logo_movie",
    ):
        assert forbidden not in undefs
    for required in (
        "custom_host_ptr",
        "custom_frame_boundary",
        "custom_logo_movie",
        "custom_port_hook",
    ):
        assert required in undefs


def test_archive_bundle_undefs_image_local_header_macros(tmp_path) -> None:
    import subprocess
    from pathlib import Path

    from build.native import _build_archive_bundles, flat

    out = tmp_path / "out"
    d1 = tmp_path / "src/overlays/bmagic/magic001/00"
    d2 = tmp_path / "src/overlays/bmagic/magic002/00"
    shared = tmp_path / "src/overlays/bmagic"
    for folder in (
        d1,
        d2,
        shared,
        out / flat("emi/bmagic/magic001/00"),
        out / flat("emi/bmagic/magic002/00"),
    ):
        folder.mkdir(parents=True, exist_ok=True)
    (shared / "bmagic.h").write_text(
        "#ifndef BMAGIC_H\n#define BMAGIC_H\n#define BMAGIC_SHARED 1\n#endif\n",
        encoding="utf-8",
    )
    (d1 / "magic001_00.h").write_text(
        "#ifndef MAGIC001_00_H\n#define MAGIC001_00_H\n"
        "#define BMAGIC_EFFECT_MODE_COUNT 2\n"
        '#include "overlays/bmagic/bmagic.h"\n#endif\n',
        encoding="utf-8",
    )
    (d2 / "magic002_00.h").write_text(
        "#ifndef MAGIC002_00_H\n#define MAGIC002_00_H\n"
        "#define BMAGIC_EFFECT_MODE_COUNT 5\n"
        '#include "overlays/bmagic/bmagic.h"\n#endif\n',
        encoding="utf-8",
    )
    u1 = d1 / "spell_a.c"
    u2 = d2 / "spell_b.c"
    u1.write_text(
        '#include "magic001_00.h"\nint spell_a(void) { return BMAGIC_EFFECT_MODE_COUNT + BMAGIC_SHARED; }\n',
        encoding="utf-8",
    )
    u2.write_text(
        '#include "magic002_00.h"\nint spell_b(void) { return BMAGIC_EFFECT_MODE_COUNT + BMAGIC_SHARED; }\n',
        encoding="utf-8",
    )
    for img, _ in (("emi/bmagic/magic001/00", d1), ("emi/bmagic/magic002/00", d2)):
        (out / flat(img) / "prefix.h").write_text("", encoding="utf-8")
    (out / "native_preamble.h").write_text("", encoding="utf-8")

    def _rec(img: str, src: Path, unit_dir: Path) -> dict[str, object]:
        return {
            "image": img,
            "path": out / f"{flat(img)}.c",
            "rel": f"{flat(img)}.c",
            "batch": [
                {
                    "source": src.relative_to(tmp_path).as_posix(),
                    "body": f'#include "{src.as_posix()}"\n',
                    "need_slots": False,
                    "statics": frozenset(),
                    "macros": frozenset(),
                    "typedefs": frozenset(),
                    "tags": frozenset(),
                    "unit_dir": unit_dir.as_posix(),
                }
            ],
            "unit_dirs": unit_dir.as_posix(),
            "member_rels": src.name,
            "skip_pch": False,
            "extra_parts": [
                f'#include "{(unit_dir / ("magic001_00.h" if img.endswith("001/00") else "magic002_00.h")).as_posix()}"\n'
            ],
        }

    records = [
        _rec("emi/bmagic/magic001/00", u1, d1),
        _rec("emi/bmagic/magic002/00", u2, d2),
    ]
    spelled = {"emi/bmagic/magic001/00": {}, "emi/bmagic/magic002/00": {}}
    bundled = _build_archive_bundles(tmp_path, out, records, spelled, set())
    assert len(bundled) == 1
    bundle_c = Path(str(bundled[0]["path"]))
    text = bundle_c.read_text(encoding="utf-8")
    assert "#undef BMAGIC_EFFECT_MODE_COUNT" in text
    assert "#undef BMAGIC_SHARED" not in text
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-Wall",
            "-Wextra",
            "-Werror",
            f"-I{tmp_path / 'src'}",
            f"-I{out}",
            "-c",
            str(bundle_c),
            "-o",
            str(tmp_path / "b.o"),
        ],
        check=True,
    )


def test_extract_module_id_prefers_base_symbol_over_earlier_data(
    tmp_path: object,
) -> None:
    from pathlib import Path

    import pytest

    from bof3.resolve.module_id import extract_module_id

    root = Path(str(tmp_path))
    cdir = root / "src/overlays/area/area016/13"
    cdir.mkdir(parents=True)
    (cdir / "area016_13.c").write_text(
        "static const u8 s_Helper[] = {0x17, 0x00, 0x00, 0x00};\n"
        "const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(16);\n",
        encoding="utf-8",
    )
    rows = [(0x801F2C00, "c", "overlays/area/area016/13/area016_13")]
    assert extract_module_id(root, "src", rows, base_symbol="g_AreaModuleId") == 0x44
    with pytest.raises(ValueError, match="g_BMagicModule"):
        extract_module_id(root, "src", rows, base_symbol="g_BMagicModule")

    bdir = root / "src/overlays/bmagic/magic001/00"
    bdir.mkdir(parents=True)
    (bdir / "magic001_00.c").write_text(
        "static const u8 s_Helper[] = {0x99, 0x00, 0x00, 0x00};\n"
        "static const u32 s_BMagicModuleId = 0x144;\n",
        encoding="utf-8",
    )
    brows = [(0x801C0000, "c", "overlays/bmagic/magic001/00/magic001_00")]
    assert extract_module_id(root, "src", brows, base_symbol="g_BMagicModule") == 0x144
