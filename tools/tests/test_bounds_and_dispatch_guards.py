"""Verify bounds, lookup, dispatch, HOOK_SELECT, and widescreen seams."""

from __future__ import annotations

import re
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

#include "platform/port.h"
#include "sys/math.h"
#include "sys/dispatch.h"
#include "hooks/viewport.h"

static s32 s_calls;
static void* s_last_arg;

static void handler_zero(void) { s_calls += 1; }
static void handler_one(void* arg) { s_calls += 10; s_last_arg = arg; }

typedef void (*VoidFn)(void);
typedef void (*ArgFn)(void*);

int main(void) {
    /* Grid bounds and u8 read/write checks. */
    u8 codes[4 * 3];
    memset(codes, 0x11, sizeof(codes));
    assert(Port_GridInBounds(0, 0, 4, 3) == 1);
    assert(Port_GridInBounds(3, 2, 4, 3) == 1);
    assert(Port_GridInBounds(-1, 0, 4, 3) == 0);
    assert(Port_GridInBounds(0, -1, 4, 3) == 0);
    assert(Port_GridInBounds(4, 0, 4, 3) == 0);
    assert(Port_GridInBounds(0, 3, 4, 3) == 0);
    assert(Port_GridInBounds(0, 0, 0, 3) == 0);
    assert(Port_GridReadU8(NULL, 0, 0, 4, 3) == 0);
    assert(Port_GridReadU8(codes, -1, 0, 4, 3) == 0);
    assert(Port_GridReadU8(codes, 4, 0, 4, 3) == 0);
    assert(Port_GridReadU8(codes, 0, 3, 4, 3) == 0);
    Port_GridWriteU8(NULL, 0, 0, 4, 3, 0x22);
    Port_GridWriteU8(codes, -1, 0, 4, 3, 0x22);
    Port_GridWriteU8(codes, 4, 2, 4, 3, 0x22);
    Port_GridWriteU8(codes, 2, 3, 4, 3, 0x22);
    Port_GridWriteU8(codes, 2, 1, 4, 3, 0x5A);
    assert(Port_GridReadU8(codes, 2, 1, 4, 3) == 0x5A);
    assert(Port_GridReadU8(codes, 0, 0, 4, 3) == 0x11);

    /* Generic bounds and u8 table read checks. */
    const u8 char_slots[CHAR_ID_SLOT_COUNT] = {0, 1, 2, 3, 4, 5, 6, 0, 1, 0, 7, 0};
    assert(Port_ReadU8(char_slots, CHAR_ID_SLOT_COUNT, 5, 0u) == 5);
    assert(Port_ReadU8(char_slots, CHAR_ID_SLOT_COUNT, 12, 0u) == 0);
    assert(Port_ReadU8(char_slots, CHAR_ID_SLOT_COUNT, 0xFF, 0u) == 0);
    assert(Port_ReadU8(NULL, CHAR_ID_SLOT_COUNT, 1, 0u) == 0);

    const u8 actor_sel[8] = {32, 32, 50, 30, 31, 33, 34, 35};
    assert(Port_InBounds(0, 8) == 1);
    assert(Port_InBounds(7, 8) == 1);
    assert(Port_InBounds(8, 8) == 0);
    assert(Port_InBounds(0xFF, 8) == 0);
    assert(Port_ActorSlotValid(7, 8) == 1);
    assert(Port_ActorSlotValid(8, 8) == 0);
    assert(Port_ReadU8(actor_sel, 8, 2, 0u) == 50);
    assert(Port_ReadU8(actor_sel, 8, 8, 9u) == 9);
    assert(Port_ReadU8(actor_sel, 8, 0xFF, 0u) == 0);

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

    {
        TaskBytes task = {0};
        const VoidFn steps[5] = {NULL, NULL, handler_zero, NULL, handler_zero};
        task.step = 3;
        SYS_DISPATCH_TASK_FROM(steps, 1, step, &task);
        task.step = 4;
        SYS_DISPATCH_TASK_FROM(steps, 1, step, &task);
        task.step = 255;
        SYS_DISPATCH_TASK(steps, step, &task);
        assert(s_calls == 12);
        SYS_DISPATCH_BYTE_FROM(steps, 1, 3);
        SYS_DISPATCH_BYTE(steps, 5);
        SYS_DISPATCH_BYTE(steps, (s8)-1);
        SYS_DISPATCH_BYTE_FROM(steps, 1, 1);
        SYS_DISPATCH_BYTE_FROM(steps, 1, 4);
        assert(s_calls == 14);
    }

    /* Proportional split keeps 256/320 = 4/5 ratio across widescreen widths. */
    s_ws_left = 0;
    s_ws_right = 320;
    assert(VIEWPORT_PROPORTIONAL_X(0x100) == 256);
    s_ws_left = -54;
    s_ws_right = 374; /* width = 428, 428 * 256 / 320 = 342 -> -54 + 342 = 288 */
    assert(VIEWPORT_PROPORTIONAL_X(0x100) == 288);
    assert((VIEWPORT_PROPORTIONAL_X(0x100) - s_ws_left) == 342);
    assert((s_ws_right - VIEWPORT_PROPORTIONAL_X(0x100)) == 86);

    /* Generic s16 clamping and unsigned-to-s16 sentinel conversion. */
    assert(Port_UnsignedToS16(0) == 0);
    assert(Port_UnsignedToS16(0xFFFFu) == 0);
    assert(Port_UnsignedToS16(40000u) == 32767);
    assert(Port_UnsignedToS16(18000u) == 18000);
    assert(Port_UnsignedToS16(0x80000000u) == 32767);
    assert(Port_UnsignedToS16(Port_SubSatU16(0u, 1u)) == 0);
    assert(Port_UnsignedToS16(Port_SubSatU16(1u, 1u)) == 0);
    assert(Port_UnsignedToS16(Port_SubSatU16(0xFFFFu == 0xFFFFu ? 0u : 0xFFFFu, 1u)) == 0);
    assert(Port_UnsignedToS16(Port_SubSatU16(40000u, 1u)) == 32767);
    assert(Port_UnsignedToS16(Port_SubSatU16(32768u, 1u)) == 32767);
    assert(Port_UnsignedToS16(Port_SubSatU16(18001u, 1u)) == 18000);
    assert(Port_ClampS16(-5, 0, 32767) == 0);
    assert(Port_ClampS16(0, 0, 32767) == 0);
    assert(Port_ClampS16(50000, 0, 32767) == 32767);
    assert(Port_ClampS16(1234, 0, 32767) == 1234);

    /* Generic index fallback, sprite slot facade, and delegated wrappers. */
    assert(Port_PartySpriteSlot(0, 2) == 0);
    assert(Port_PartySpriteSlot(2, 0) == 2);
    assert(Port_PartySpriteSlot(3, 1) == 1);
    assert(Port_PartySpriteSlot(3, 9) == 0);
    assert(Port_PartySpriteSlot(-1, 2) == 2);
    assert(Port_WorldMapRegionIndex(2, 4) == 2u);
    assert(Port_WorldMapRegionIndex(9, 4) == 0u);
    assert(Port_PartyActorSlot(2, 3) == 2);
    assert(Port_PartyActorSlot(-1, 3) == 0);
    assert(Port_TurnRampSlot(2, 4) == 2);
    assert(Port_TurnRampSlot(9, 4) == 3);
    assert(Port_TurnRampSlotU32(9u, 4u) == 3u);

    /* Deferred drain and order-changed facades. */
    assert(Port_DeferDrainApply() == 1);
    {
        u8 prev[3] = {0, 1, 2};
        u8 same[3] = {0, 1, 2};
        u8 swapped[3] = {1, 0, 2};
        assert(Port_BytesDiffer(NULL, swapped, 3) == 0);
        assert(Port_BytesDiffer(prev, NULL, 3) == 0);
        assert(Port_BytesDiffer(prev, same, 3) == 0);
        assert(Port_BytesDiffer(prev, swapped, 3) == 1);
        assert(Port_OrderChanged(0, prev, swapped, 3) == 0);
        assert(Port_OrderChanged(1, prev, same, 3) == 0);
        assert(Port_OrderChanged(1, prev, swapped, 3) == 1);
    }

    /* Saturating arithmetic and ratio scaling primitives. */
    assert(Port_SubSatU16(10, 4) == 6);
    assert(Port_SubSatU16(4, 10) == 0);
    assert(Port_SubSatU16(0, 1) == 0);

    assert(Port_SubSatU32(1000u, 250u) == 750u);
    assert(Port_SubSatU32(250u, 1000u) == 0u);
    assert(Port_MulSatU32(250u, 3u) == 750u);
    assert(Port_MulSatU32(0x10000000u, 32u) == 0xFFFFFFFFu);
    assert(Port_SubSatU32(1000u, Port_MulSatU32(250u, 3u)) == 250u);
    assert(Port_SubSatU32(1000u, Port_MulSatU32(500u, 3u)) == 0u);
    assert(Port_SubSatU32(1000u, Port_MulSatU32(0x10000000u, 32u)) == 0u);
    assert(Port_SubSatU32(0xFFFFFFFFu, Port_MulSatU32(0x10000000u, 32u)) == 0u);

    assert(Port_NegUnsignedToS16(0) == 0);
    assert(Port_NegUnsignedToS16(0xFFFFu) == 0);
    assert(Port_NegUnsignedToS16(40000u) == -32767);
    assert(Port_NegUnsignedToS16(1200u) == -1200);

    assert(Port_LoopInBounds(0, 98, 99) == 1);
    assert(Port_LoopInBounds(98, 255, 99) == 1);
    assert(Port_LoopInBounds(99, 255, 99) == 0);

    assert(Port_ClampS16(40000, -32767, 32767) == 32767);
    assert(Port_ClampS16(-40000, -32767, 32767) == -32767);
    assert(Port_ClampS16(-123, -32767, 32767) == -123);

    assert(Port_AddSatU32(100u, 50, 999u) == 150u);
    assert(Port_AddSatU32(0xFFFFFF00u, 1000, 9999999u) == 9999999u);
    assert(Port_AddSatU32(100u, -200, 999u) == 0u);
    assert(Port_AddSatU32(0xFFFFFFFFu, 100, 0xFFFFFFFFu) == 0xFFFFFFFFu);

    assert(Port_LerpRatioU32(50u, 100u, 200u, 57u) == 0u);
    assert(Port_LerpRatioU32(250u, 100u, 200u, 57u) == 57u);
    assert(Port_LerpRatioU32(150u, 200u, 200u, 57u) == 0u);
    assert(Port_LerpRatioU32(150u, 100u, 200u, 57u) == 28u);
    assert(Port_LerpRatioU32(0x80000000u, 0x10000000u, 0xF0000000u, 57u) == 28u);

    /* Shared safe_math primitives and panel quad clamping. */
    assert(Shl32(-682, 16) == -44695552);
    assert(Shl32(-1, -1) == S32_MIN);
    assert(FIXED_MUL(0x40000001, 4) == 0);
    assert(FIXED_MUL(0x40000000, 2) == -524288);
    assert(*Port_TextVarCursor(NULL, 0, 1, 32) == 0);
    assert(MinS32(-5, 10) == -5);
    assert(MaxS32(-5, 10) == 10);
    assert(ClampS32(-20, -10, 10) == -10);
    assert(ClampS32(25, -10, 10) == 10);
    assert(MinU32(3u, 9u) == 3u);
    assert(MaxU32(3u, 9u) == 9u);
    assert(ClampU32(2u, 4u, 8u) == 4u);
    assert(ClampU32(12u, 4u, 8u) == 8u);
    assert(ClampU16(-5, 0u, 100u) == 0u);
    assert(ClampU16(200, 0u, 100u) == 100u);
    assert(ClampU8(-1, 1u, 255u) == 1u);
    assert(ClampU8(300, 1u, 255u) == 255u);
    assert(ModSafeU32(17u, 0u) == 0u);
    assert(ModSafeU32(17u, 5u) == 2u);

    {
        u32 panel_items[256];
        assert(Port_ClampPanelQuadCount(10u, &panel_items[0], panel_items, 256u) == 10u);
        assert(Port_ClampPanelQuadCount(20u, &panel_items[127], panel_items, 256u) == 20u);
        assert(Port_ClampPanelQuadCount(20u, &panel_items[250], panel_items, 256u) == 6u);
        assert(Port_ClampPanelQuadCount(20u, &panel_items[256], panel_items, 256u) == 0u);
    }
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
    area067 = (ROOT / "src/overlays/area/area067/14/area067_14.c").read_text(
        encoding="utf-8"
    )
    assert (
        "Area_ClaimPartyActor(0, g_AreaMaekyssGorgeType3MemberSpawns, 8U, 3)" in area067
    )

    area199 = (ROOT / "src/overlays/area/area199/13/area199_13.c").read_text(
        encoding="utf-8"
    )
    assert "VIEWPORT_PROPORTIONAL_X(0x100)" in area199

    scene = (ROOT / "src/engine/area/map/area_scene_dispatch.c").read_text(
        encoding="utf-8"
    )
    assert (
        "SYS_DISPATCH_CHECKED(g_AreaSceneModeHandlers, AREA_SCENE_MODE_COUNT, g_GameIndicatorMode)"
        in scene
    )

    sprites = (ROOT / "src/engine/party/party/party_sprites.c").read_text(
        encoding="utf-8"
    )
    assert "Port_PartySpriteSlot(index & BYTE_MASK, party_slot)" in sprites
    assert "ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT," in sprites

    area_h = (ROOT / "src/overlays/area/area.h").read_text(encoding="utf-8")
    assert "u32 entry_count" in area_h
    assert "ReturnIfOob(index, entry_count);" in area_h

    exp_prog = (ROOT / "src/overlays/menu/shared/Char_GetExpProgress.inc.c").read_text(
        encoding="utf-8"
    )
    assert "LerpRatioU32(exp, first, second, 0x18)" in exp_prog

    master_w = (ROOT / "src/overlays/menu/sisyou/00/master_windows.c").read_text(
        encoding="utf-8"
    )
    assert "LerpRatioU32(exp, level_exp, next_exp, 57)" in master_w


def _parse_dispatch_entries(source: str, table_name: str) -> list[str]:
    match = re.search(
        rf"\b(?:SceneActorCallback|Callback)\s+{re.escape(table_name)}\s*\[[^\]]+\][^=]*=\s*\{{(.*?)\}};",
        source,
        re.S,
    )
    assert match is not None, f"{table_name} definition not found"
    body = re.sub(r"/\*.*?\*/", "", match.group(1), flags=re.S)
    return [entry.strip() for entry in body.split(",") if entry.strip()]


def test_merged_dispatch_tables_and_no_split_overlay_tables() -> None:
    scena10_h = (ROOT / "src/overlays/scenario/scena10/00/scena10_00.h").read_text(
        encoding="utf-8"
    )
    scena10_c = (ROOT / "src/overlays/scenario/scena10/00/scena10_00.c").read_text(
        encoding="utf-8"
    )
    count_match = re.search(
        r"^#define\s+SCENE_ACTOR_DISPATCH_COUNT\s+(\d+)\b", scena10_h, re.M
    )
    assert count_match is not None and int(count_match.group(1)) >= 13
    scena10_entries = _parse_dispatch_entries(scena10_c, "g_SceneActorDispatch")
    assert len(scena10_entries) == int(count_match.group(1))
    assert scena10_entries[10] == "NULL"
    assert "Scene_BeginCaveTrigger" in scena10_entries[11]
    assert "Scene_BeginGaistTalk" in scena10_entries[12]

    area075_h = (ROOT / "src/overlays/area/area075/13/area075_13.h").read_text(
        encoding="utf-8"
    )
    area075_c = (ROOT / "src/overlays/area/area075/13/area075_13.c").read_text(
        encoding="utf-8"
    )
    step_match = re.search(r"^#define\s+AREA075_STEP_COUNT\s+(\d+)\b", area075_h, re.M)
    assert step_match is not None and int(step_match.group(1)) >= 15
    area075_entries = _parse_dispatch_entries(area075_c, "g_SteelShoreSteps")
    assert len(area075_entries) == int(step_match.group(1))
    assert "&g_SteelShoreSteps[2]" in area075_c
    # area_scripts starts at &g_SteelShoreSteps[2] and must cover indices 0..12.
    assert "Scene_SelectPickupScript" in area075_entries[10]
    assert "Scene_SpawnPartsWindows" in area075_entries[11]
    assert "Area_ScrollBothRopes" in area075_entries[12]
    assert "Area_RunContestPhase" in area075_entries[13]
    assert "Area_TrackScrollYUntilAreaChange" in area075_entries[14]

    # Ensure no unreferenced Callback or SceneActorCallback tables remain split
    # out past the end of another overlay dispatch table.
    table_decl = re.compile(r"\b(?:SceneActorCallback|Callback)\s+(\w+)\s*\[")
    for sub in ("area", "scenario"):
        base = ROOT / "src/overlays" / sub
        sources = {
            p: p.read_text(encoding="utf-8")
            for p in sorted(base.rglob("*"))
            if p.suffix in {".c", ".h"}
        }
        combined = "\n".join(sources.values())
        unreferenced = []
        for path, text in sources.items():
            if path.suffix != ".c":
                continue
            for m in table_decl.finditer(text):
                name = m.group(1)
                if len(re.findall(rf"\b{re.escape(name)}\b", combined)) <= 1:
                    unreferenced.append(f"{path.relative_to(ROOT)}:{name}")
        assert not unreferenced, f"unreferenced split callback tables: {unreferenced}"
