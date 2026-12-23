"""Verify bounds, lookup, dispatch, HOOK_SELECT, and widescreen seams."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT

PROBE = r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>

typedef int32_t  s32;
typedef uint32_t u32;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int8_t   s8;
typedef uint8_t  u8;

#ifndef MATCHING
  #define MATCHING 0
#endif

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240
#define CHAR_ID_SLOT_COUNT 12

static s32 s_ws_left  = 0;
static s32 s_ws_right = 320;
#define HOOK_VIEWPORT_LEFT()  (s_ws_left)
#define HOOK_VIEWPORT_RIGHT() (s_ws_right)

#include "platform/seams.h"
#include "hooks/viewport.h"

static s32 s_calls;
static void* s_last_arg;

static void handler_zero(void) { s_calls += 1; }
static void handler_one(void* arg) { s_calls += 10; s_last_arg = arg; }

typedef void (*VoidFn)(void);
typedef void (*ArgFn)(void*);

int main(void) {
    /* Map cell code read/write bounds checks. */
    u8 codes[4 * 3];
    memset(codes, 0x11, sizeof(codes));
    assert(Seam_MapCellCoordInBounds(0, 0, 4, 3) == 1);
    assert(Seam_MapCellCoordInBounds(3, 2, 4, 3) == 1);
    assert(Seam_MapCellCoordInBounds(-1, 0, 4, 3) == 0);
    assert(Seam_MapCellCoordInBounds(0, -1, 4, 3) == 0);
    assert(Seam_MapCellCoordInBounds(4, 0, 4, 3) == 0);
    assert(Seam_MapCellCoordInBounds(0, 3, 4, 3) == 0);
    assert(Seam_MapCellCoordInBounds(0, 0, 0, 3) == 0);
    assert(Seam_ReadMapCellCode(NULL, 0, 0, 4, 3) == 0);
    assert(Seam_ReadMapCellCode(codes, -1, 0, 4, 3) == 0);
    assert(Seam_ReadMapCellCode(codes, 4, 0, 4, 3) == 0);
    assert(Seam_ReadMapCellCode(codes, 0, 3, 4, 3) == 0);
    Seam_WriteMapCellCode(NULL, 0, 0, 4, 3, 0x22);
    Seam_WriteMapCellCode(codes, -1, 0, 4, 3, 0x22);
    Seam_WriteMapCellCode(codes, 4, 2, 4, 3, 0x22);
    Seam_WriteMapCellCode(codes, 2, 3, 4, 3, 0x22);
    Seam_WriteMapCellCode(codes, 2, 1, 4, 3, 0x5A);
    assert(Seam_ReadMapCellCode(codes, 2, 1, 4, 3) == 0x5A);
    assert(Seam_ReadMapCellCode(codes, 0, 0, 4, 3) == 0x11);

    /* Char slot & party actor selection bounds checks. */
    const u8 char_slots[CHAR_ID_SLOT_COUNT] = {0, 1, 2, 3, 4, 5, 6, 0, 1, 0, 7, 0};
    assert(Seam_CharSlotOrDefault(char_slots, CHAR_ID_SLOT_COUNT, 5) == 5);
    assert(Seam_CharSlotOrDefault(char_slots, CHAR_ID_SLOT_COUNT, 12) == 0);
    assert(Seam_CharSlotOrDefault(char_slots, CHAR_ID_SLOT_COUNT, 0xFF) == 0);
    assert(Seam_CharSlotOrDefault(NULL, CHAR_ID_SLOT_COUNT, 1) == 0);

    const u8 actor_sel[8] = {32, 32, 50, 30, 31, 33, 34, 35};
    assert(Seam_PartyActorIndexValid(0, 8) == 1);
    assert(Seam_PartyActorIndexValid(7, 8) == 1);
    assert(Seam_PartyActorIndexValid(8, 8) == 0);
    assert(Seam_PartyActorIndexValid(0xFF, 8) == 0);
    assert(Seam_GetPartyActorSelection(actor_sel, 8, 2, 0) == 50);
    assert(Seam_GetPartyActorSelection(actor_sel, 8, 8, 0) == 0);
    assert(Seam_GetPartyActorSelection(actor_sel, 8, 0xFF, 0) == 0);

    /* Checked indirect dispatch tables. */
    const VoidFn vtable[4] = {handler_zero, NULL, handler_zero, NULL};
    const ArgFn  atable[3] = {handler_one, NULL, handler_one};
    int dummy = 7;
    s_calls = 0;
    s_last_arg = NULL;
    SYS_DISPATCH_CHECKED(vtable, 4, 0);
    SYS_DISPATCH_CHECKED(vtable, 4, 1);
    SYS_DISPATCH_CHECKED(vtable, 4, 4);
    SYS_DISPATCH_CHECKED(vtable, 4, 63);
    SYS_DISPATCH_CHECKED_1(atable, 3, 2, &dummy);
    SYS_DISPATCH_CHECKED_1(atable, 3, 1, &dummy);
    SYS_DISPATCH_CHECKED_1(atable, 3, 63, &dummy);
    assert(s_calls == 11);
    assert(s_last_arg == &dummy);

    /* Proportional split keeps 256/320 = 4/5 ratio across widescreen widths. */
    s_ws_left = 0;
    s_ws_right = 320;
    assert(VIEWPORT_PROPORTIONAL_X(0x100) == 256);
    s_ws_left = -54;
    s_ws_right = 374; /* width = 428, 428 * 256 / 320 = 342 -> -54 + 342 = 288 */
    assert(VIEWPORT_PROPORTIONAL_X(0x100) == 288);
    assert((VIEWPORT_PROPORTIONAL_X(0x100) - s_ws_left) == 342);
    assert((s_ws_right - VIEWPORT_PROPORTIONAL_X(0x100)) == 86);

    /* s16 hp_change / sentinel clamping. */
    assert(Seam_ClampHPChangeS16(0) == 0);
    assert(Seam_ClampHPChangeS16(0xFFFFu) == 0);
    assert(Seam_ClampHPChangeS16(40000u) == 32767);
    assert(Seam_ClampHPChangeS16(18000u) == 18000);
    assert(Seam_ClampHPMinusOneS16(0) == 0);
    assert(Seam_ClampHPMinusOneS16(1) == 0);
    assert(Seam_ClampHPMinusOneS16(0xFFFFu) == 0);
    assert(Seam_ClampHPMinusOneS16(40000u) == 32767);
    assert(Seam_ClampHPMinusOneS16(32768u) == 32767);
    assert(Seam_ClampHPMinusOneS16(18001u) == 18000);
    assert(Seam_ClampRollHPDamage(-5) == 0);
    assert(Seam_ClampRollHPDamage(0) == 0);
    assert(Seam_ClampRollHPDamage(50000) == 32767);
    assert(Seam_ClampRollHPDamage(1234) == 1234);

    /* Party_MemberLoadSprite section slot clamp. */
    assert(Seam_ClampSpriteSlot(0, 2) == 0);
    assert(Seam_ClampSpriteSlot(2, 0) == 2);
    assert(Seam_ClampSpriteSlot(3, 1) == 1);
    assert(Seam_ClampSpriteSlot(3, 9) == 0);
    assert(Seam_ClampSpriteSlot(-1, 2) == 2);

    /* Deferred drain flag and ordered party-change detection. */
    assert(Seam_IsDrainDeferred() == 1);
    {
        u8 prev[3] = {0, 1, 2};
        u8 same[3] = {0, 1, 2};
        u8 swapped[3] = {1, 0, 2};
        u8 changed = 0;
        Seam_GuardPartyChangedOrdered(changed, 0, prev, swapped, 3);
        assert(changed == 0);
        Seam_GuardPartyChangedOrdered(changed, 1, prev, same, 3);
        assert(changed == 0);
        Seam_GuardPartyChangedOrdered(changed, 1, prev, swapped, 3);
        assert(changed == 1);
    }
    /* Underflow/overflow hardening seams. */
    assert(Seam_SubClampU16(10, 4) == 6);
    assert(Seam_SubClampU16(4, 10) == 0);
    assert(Seam_SubClampU16(0, 1) == 0);

    assert(Seam_ClampNegHPChangeS16(0) == 0);
    assert(Seam_ClampNegHPChangeS16(0xFFFFu) == 0);
    assert(Seam_ClampNegHPChangeS16(40000u) == -32767);
    assert(Seam_ClampNegHPChangeS16(1200u) == -1200);

    assert(Seam_ClampSignedS16(40000) == 32767);
    assert(Seam_ClampSignedS16(-40000) == -32767);
    assert(Seam_ClampSignedS16(-123) == -123);

    assert(Seam_SubMulClampU32(1000u, 250u, 3u) == 250u);
    assert(Seam_SubMulClampU32(1000u, 500u, 3u) == 0u);
    assert(Seam_SubMulClampU32(1000u, 0x10000000u, 32u) == 0u);

    assert(Seam_AddSatU32(100u, 50, 999u) == 150u);
    assert(Seam_AddSatU32(0xFFFFFF00u, 1000, 9999999u) == 9999999u);
    assert(Seam_AddSatU32(100u, -200, 999u) == 0u);
    assert(Seam_AddSatU32(0xFFFFFFFFu, 100, 0xFFFFFFFFu) == 0xFFFFFFFFu);

    assert(Seam_ScaleExpBar(50u, 100u, 200u, 57u) == 0u);
    assert(Seam_ScaleExpBar(250u, 100u, 200u, 57u) == 57u);
    assert(Seam_ScaleExpBar(150u, 200u, 200u, 57u) == 0u);
    assert(Seam_ScaleExpBar(150u, 100u, 200u, 57u) == 28u);
    assert(Seam_ScaleExpBar(0x80000000u, 0x10000000u, 0xF0000000u, 57u) == 28u);

    assert(Seam_LevelGrowthInRange(0, 98, 99) == 1);
    assert(Seam_LevelGrowthInRange(98, 255, 99) == 1);
    assert(Seam_LevelGrowthInRange(99, 255, 99) == 0);
    return 0;
}
"""


def test_bounds_dispatch_and_proportional_widescreen_seams(tmp_path: Path) -> None:
    cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
    if cc is None:
        pytest.skip("no host C compiler available")
    src = tmp_path / "probe.c"
    exe = tmp_path / "probe"
    src.write_text(PROBE, encoding="utf-8")
    subprocess.run(
        [
            cc,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-fsanitize=undefined,address",
            "-DMATCHING=0",
            "-DTARGET_PSX=0",
            "-DDECOMP_FEATURE_WIDESCREEN=1",
            f"-I{ROOT / 'include'}",
            str(src),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)


def test_area_sources_use_composable_seams() -> None:
    area049 = (ROOT / "src/overlays/area/area049/14/area049_14.c").read_text(
        encoding="utf-8"
    )
    assert (
        "HOOK_SELECT(g_SaveData.party.order[PARTY_ORDER_FIELD][1], g_Game.members[1].chr.character_id)"
        in area049
    )
    assert (
        "HOOK_SELECT(g_SaveData.party.order[PARTY_ORDER_FIELD][2], g_Game.members[2].chr.character_id)"
        in area049
    )

    area067 = (ROOT / "src/overlays/area/area067/14/area067_14.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_GetPartyActorSelection(g_AreaMaekyssGorgeType3MemberSpawns" in area067
    assert (
        "HOOK_SELECT(g_SaveData.party.order[PARTY_ORDER_FIELD][0], g_Game.members[0].chr.character_id)"
        in area067
    )
    assert (
        "HOOK_SELECT(g_SaveData.party.order[PARTY_ORDER_FIELD][1], g_Game.members[1].chr.character_id)"
        in area067
    )
    assert (
        "HOOK_SELECT(g_SaveData.party.order[PARTY_ORDER_FIELD][2], g_Game.members[2].chr.character_id)"
        in area067
    )

    area199 = (ROOT / "src/overlays/area/area199/13/area199_13.c").read_text(
        encoding="utf-8"
    )
    assert "VIEWPORT_PROPORTIONAL_X(0x100)" in area199

    bundle = (ROOT / "src/engine/area/map/area_draw_parts.c").read_text(
        encoding="utf-8"
    )
    assert (
        "SYS_DISPATCH_CHECKED_1(g_BundleOpcodes, BUNDLE_OPCODE_COUNT, opcode, record)"
        in bundle
    )
    assert (
        "Seam_MapCellCoordInBounds(column, row, g_AreaMapBundle.width, g_AreaMapBundle.height)"
        in bundle
    )

    scene = (ROOT / "src/engine/area/map/area_scene_dispatch.c").read_text(
        encoding="utf-8"
    )
    assert (
        "SYS_DISPATCH_CHECKED(g_AreaSceneModeHandlers, AREA_SCENE_MODE_COUNT, g_GameIndicatorMode)"
        in scene
    )

    battle_items = (
        ROOT / "src/overlays/battle/battle/15/battle_item_effects.c"
    ).read_text(encoding="utf-8")
    assert (
        "SYS_DISPATCH_CHECKED(g_BattleItemEffects, BATTLE_ITEM_EFFECT_COUNT, effect)"
        in battle_items
    )
    assert "Seam_IsDrainDeferred()" in battle_items

    battle_dmg = (
        ROOT / "src/overlays/battle/battle/15/battle_damage_rules.c"
    ).read_text(encoding="utf-8")
    assert "Seam_ClampRollHPDamage(mod)" in battle_dmg

    battle_ab = (
        ROOT / "src/overlays/battle/battle/15/battle_ability_effects.c"
    ).read_text(encoding="utf-8")
    assert "Seam_ClampHPMinusOneS16(base)" in battle_ab
    assert "Seam_ClampHPMinusOneS16(value)" in battle_ab

    battle_re = (ROOT / "src/overlays/battle/battle/03/battle_round_end.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_ClampHPChangeS16(ENEMY_COMBATANT(slot).hp)" in battle_re

    sprites = (ROOT / "src/engine/party/party/party_sprites.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_ClampSpriteSlot(index & BYTE_MASK, party_slot)" in sprites
    assert "Seam_CharSlotOrDefault(g_CharSlot, CHAR_ID_SLOT_COUNT," in sprites

    area_h = (ROOT / "src/overlays/area/area.h").read_text(encoding="utf-8")
    assert "u32 entry_count" in area_h
    assert "Seam_GuardPartyActorIndex(index, entry_count);" in area_h

    menu_start = (ROOT / "src/overlays/menu/start/08/menu_start.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_GuardPartyChangedOrdered(" in menu_start

    menu_party = (ROOT / "src/overlays/menu/start/08/menu_start_party.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_CharSlotOrDefault(g_CharSlot, CHAR_ID_SLOT_COUNT," in menu_party

    battle_party = (ROOT / "src/overlays/battle/battle/03/battle_party.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_SubClampU16(work->chr.ap, g_Battle.ap_cost)" in battle_party

    battle_dmg_c = (ROOT / "src/overlays/battle/battle/03/battle_damage.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_ClampSignedS16(damage)" in battle_dmg_c
    assert "Seam_ClampSignedS16(-damage)" in battle_dmg

    shop = (ROOT / "src/overlays/menu/shop/00/shop.c").read_text(encoding="utf-8")
    assert "Seam_SubMulClampU32(*zenny, g_ShopItemPrice, g_ShopItemCount)" in shop

    exp_give = (ROOT / "src/overlays/battle/battle/03/battle_party_stats.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_AddSatU32(" in exp_give

    zenny_add = (ROOT / "src/engine/party/party/party_zenny.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_AddSatU32(" in zenny_add

    exp_line = (
        ROOT / "src/overlays/menu/shared/Menu_DrawCommandWindows.inc.c"
    ).read_text(encoding="utf-8")
    assert "Seam_ScaleExpBar(exp, first, second, 57)" in exp_line

    exp_prog = (ROOT / "src/overlays/menu/shared/Char_GetExpProgress.inc.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_ScaleExpBar(exp, first, second, 0x18)" in exp_prog

    master_w = (ROOT / "src/overlays/menu/sisyou/00/master_windows.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_ScaleExpBar(exp, level_exp, next_exp, 57)" in master_w

    levelup = (ROOT / "src/overlays/battle/batl_end/00/battle_levelup.c").read_text(
        encoding="utf-8"
    )
    assert "Seam_LevelGrowthInRange(" in levelup
