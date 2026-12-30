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
#include "hooks/safety.h"
#include "sys/math.h"
#include "sys/dispatch.h"
#include "hooks/viewport.h"
#include "hooks/mods/battle.h"
#include "hooks/mods/party.h"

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

    /* Root-cause safety seams (include/hooks/safety.h). */
    assert(SAFETY_ENCOUNTER_HOLY_MANTLE(0u) == 0u);
    assert(SAFETY_ENCOUNTER_HOLY_MANTLE(64u) == 128u);
    assert(SAFETY_ENCOUNTER_HOLY_MANTLE(127u) == 254u);
    assert(SAFETY_ENCOUNTER_HOLY_MANTLE(128u) == 255u);
    assert(SAFETY_ENCOUNTER_HOLY_MANTLE(200u) == 255u);
    assert(SAFETY_VALIDATE_ACTOR_SLOT(-2, 30) == -1);
    assert(SAFETY_VALIDATE_ACTOR_SLOT(-1, 30) == -1);
    assert(SAFETY_VALIDATE_ACTOR_SLOT(0, 30) == 0);
    assert(SAFETY_VALIDATE_ACTOR_SLOT(29, 30) == 29);
    assert(SAFETY_VALIDATE_ACTOR_SLOT(30, 30) == -1);
    {
        u8 zones[2 * 8] = {
            10, 10, 20, 20, 3, 0, 0, 0,
            0,  0,  5,  5,  5, 0, 0, 0,
        };
        const void* list[2] = {zones, NULL};
        u8* found = Safety_EncounterFindZone(list, 2u, zones, 2u, 8u, 0, 15, 15);
        assert(found == zones && found[4] == 3);
        assert(Safety_EncounterFindZone(list, 2u, zones, 2u, 8u, 0, 99, 99) == NULL);
        assert(Safety_EncounterFindZone(list, 2u, zones, 2u, 8u, 1, 1, 1) == NULL);
        assert(Safety_EncounterFindZone(list, 2u, zones, 2u, 8u, 5, 1, 1) == NULL);
    }
    assert(SAFETY_TEXT_GLYPH_OFFSET('0', '0') == 0);
    assert(SAFETY_TEXT_GLYPH_OFFSET('A', '0') == ('A' - '0'));
    assert(SAFETY_TEXT_GLYPH_OFFSET(1, '0') == 0);
    assert(SAFETY_MSG_NO_WAIT_SHOULD_LOOP(0x20u, 0x20u, 0u, 0u) == 1);
    assert(SAFETY_MSG_NO_WAIT_SHOULD_LOOP(0x20u, 0x20u, 2u, 0u) == 0);
    assert(SAFETY_MSG_NO_WAIT_SHOULD_LOOP(0x20u, 0x20u, 3u, 0u) == 0);
    assert(SAFETY_MSG_NO_WAIT_SHOULD_LOOP(0x20u, 0x20u, 4u, 0u) == 0);
    assert(SAFETY_MSG_NO_WAIT_SHOULD_LOOP(0u, 0x20u, 0u, 0u) == 0);
    {
        const u32 distinct = (1u) | (7u << 5) | (23u << 10) | (31u << 16) | (15u << 21) | (2u << 26);
        const u8 expected[6] = {1u, 7u, 23u, 31u, 15u, 2u};
        u32 pixels[2] = {distinct, 0x7FFF7FFFu};
        u8 out[16];
        s32 tail;
        s32 idx;

        for (tail = 1; tail <= 6; tail++) {
            memset(out, 0xAA, sizeof(out));
            Safety_ExpandRGB555(pixels, out, tail);
            for (idx = 0; idx < tail; idx++) {
                assert(out[idx] == expected[idx]);
            }
            assert(out[tail] == 0xAA);
        }
        memset(out, 0xAA, sizeof(out));
        Safety_ExpandRGB555(pixels, out, 7);
        for (idx = 0; idx < 6; idx++) {
            assert(out[idx] == expected[idx]);
        }
        assert(out[6] == 31u && out[7] == 0xAA);
        memset(out, 0xAA, sizeof(out));
        Safety_ExpandRGB555(&pixels[1], out, 6);
        for (idx = 0; idx < 6; idx++) {
            assert(out[idx] == 31u);
        }
        assert(out[6] == 0xAA);
        memset(out, 0xAA, sizeof(out));
        Safety_ExpandRGB555(pixels, out, 0);
        Safety_ExpandRGB555(pixels, out, -3);
        Safety_ExpandRGB555(NULL, out, 4);
        assert(out[0] == 0xAA);
    }
    {
        s32 failures = 0;
        SAFETY_LOGO_CD_RETRY_BEGIN();
        SAFETY_LOGO_CD_RETRY_RESET(failures);
        failures = 1;
        assert(!SAFETY_LOGO_CD_RETRY_EXHAUSTED(failures));
        SAFETY_LOGO_CD_RETRY_RESET(failures);
        assert(failures == 0);
        for (s32 r = 0; r < SAFETY_LOGO_CD_MAX_RETRIES; r++) {
            SAFETY_LOGO_CD_RETRY_RESET(failures);
            failures = 1;
        }
        assert(SAFETY_LOGO_CD_RETRY_EXHAUSTED(failures));
    }
    {
        u16 pc = 0u;
        u8 res = 0u;
        assert(Safety_ScriptRevPrep(&pc, 0u, &res) == 0);
        assert(Safety_ScriptRevPrep(&pc, 4u, &res) == 1 && pc == 8u && res == 1u);
        res = 0u;
        assert(Safety_ScriptRevPrep(&pc, 4u, &res) == 1 && pc == 8u && res == 0u);
        pc = 1u;
        assert(Safety_ScriptRevPrep(&pc, 3u, &res) == 1 && pc == 6u && res == 1u);
    }
    assert(SAFETY_LEVEL_AT_MAX(98u, 99u) == 0);
    assert(SAFETY_LEVEL_AT_MAX(99u, 99u) == 1);
    assert(SAFETY_LEVEL_AT_MAX(120u, 99u) == 1);
    assert(SAFETY_SAT_ADD_U16(65530u, 100) == 65535u);
    assert(SAFETY_SAT_ADD_U16(100u, 50) == 150u);
    {
        /* Nina kneeling (Wyndia case 22): active leader (mode 2) must NOT restart when scroll finishes. */
        assert(Hook_ShouldRestartWyndiaCase22Scene(0, 0u, 0u, 2u) == 0);
        assert(Hook_ShouldRestartWyndiaCase22Scene(0, 1u, 0u, 1u) == 0);
        assert(Hook_ShouldRestartWyndiaCase22Scene(0, 0u, 0u, 1u) == 1);
        assert(Hook_ShouldRestartWyndiaCase22Scene(1, 0u, 0u, 1u) == 0);
        assert(Hook_ShouldRestartWyndiaCase22Scene(0, 0u, 1u, 1u) == 0);
    }
    {
        /* Battle round-end voice mask: newly keyed regen voice (18) must not stall outcome==0
         * once pre-existing voice (17) clears; outcome!=0 still waits on all voices. */
        s32 voices[24] = {0};
        u8  pre_mask   = 0u;
        voices[17]     = 1;
        pre_mask       = Hook_RoundEndActiveVoiceMask(voices, 16u, 24u);
        assert(pre_mask == 0x02u);
        voices[18] = 1;
        assert(Hook_RoundEndHasBlockingVoice(voices, 16u, 24u, 0, &pre_mask) == 1);
        voices[17] = 0;
        assert(Hook_RoundEndHasBlockingVoice(voices, 16u, 24u, 0, &pre_mask) == 0);
        assert(pre_mask == 0u);
        assert(Hook_RoundEndHasBlockingVoice(voices, 16u, 24u, 1, &pre_mask) == 1);
        voices[18] = 0;
        assert(Hook_RoundEndHasBlockingVoice(voices, 16u, 24u, 1, &pre_mask) == 0);
    }
    return 0;
}
"""

ENHANCED_SOFTLOCK_PROBE = r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>

typedef int32_t  s32;
typedef uint32_t u32;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int8_t   s8;
typedef uint8_t  u8;
typedef uintptr_t uptr;

#define MATCHING   0
#define TARGET_PSX 0
#define MATCH
#define PORT(x) x
#define PORT_EXPR(matching_expr, port_expr) (port_expr)
#define PARTY_SLOT_COUNT   3
#define CHAR_ID_RYU_YOUNG  0
#define CHAR_ID_NINA_YOUNG 1
#define CHAR_ID_GARR       2
#define CHAR_ID_RYU_ADULT  5
#define CHAR_ID_NINA_ADULT 6
#define CHAR_ID_MOMO       7
#define CHAR_ID_BLANK      0xFF
#define EMI_FAMILY_PL      0
#define FACING_UP_LEFT     0
#define BYTE_MASK          0xFFu

#include "platform/port.h"
#include "sys/dispatch.h"
#include "hooks/safety.h"
#include "hooks/mods/party.h"

typedef struct {
    struct { u8 mode; } header;
    u8 move_mode;
    u8 script_index;
    u8 script_cursor;
    u8 callback_index;
} FakeActor;

typedef struct {
    struct { u8 character_id; } chr;
    struct { struct { s32 fixed; } x; struct { s32 fixed; } y; } pos;
} FakeMember;

typedef void (*FakeSceneActorCb)(FakeActor*, void*);

static struct {
    u8 state;
    u8 step;
} g_UIMessageState;

static struct {
    u8 step;
    u8 sub_step;
} g_ScenarioState;

static struct {
    u8         party_size;
    FakeMember members[PARTY_SLOT_COUNT];
} g_Game;

static u8 g_ScriptVars[4];
static u8 g_PartySize;
static u8 g_StashedPartyIds[PARTY_SLOT_COUNT];
static struct { s32 fixed; } g_AreaScrollTargetCoordX = {0x120000};
static struct { s32 fixed; } g_AreaScrollTargetCoordY = {0x340000};
static void* g_SceneFlags = NULL;

static s32 s_setup_rc;
static s32 s_clear_calls;
static s32 s_spawn_calls;
static s32 s_remove_calls;
static s32 s_removed_ids[8];
static s32 s_join_calls;
static s32 s_joined_ids[8];
static s32 s_archive_third;
static s32 s_actor_cb_calls;

static s32 Scene_SetupParty(s32 scene_id) { (void)scene_id; return s_setup_rc; }
static void Game_ClearScriptActive(void) { s_clear_calls++; }
static void Game_SpawnParty(s32 x, s32 y, s32 facing) { (void)x; (void)y; (void)facing; s_spawn_calls++; }
static void Party_MemberRemove(s32 id) { s_removed_ids[s_remove_calls++] = id; }
static void Party_LoadPalettes(void) {}
static void Party_MemberJoin(s32 id) {
    s_joined_ids[s_join_calls++] = id;
    if (g_Game.party_size < PARTY_SLOT_COUNT) {
        g_Game.members[g_Game.party_size++].chr.character_id = (u8)id;
    }
}
static void EMI_PartyLoadArchives(u8 a, u8 b, u8 c, u8 fam) { (void)a; (void)b; (void)fam; s_archive_third = c; }
static void test_actor_cb(FakeActor* a, void* f) { (void)a; (void)f; s_actor_cb_calls++; }
static void msg_neg_helper(s32 idx) { SAFETY_MSG_RETURN_IF_NEG_INDEX(idx); g_UIMessageState.state = 9; }

static s32 s_dispatch_calls;
static void dispatch_ok(void) { s_dispatch_calls++; }
typedef void (*VoidFn)(void);

#define Actor FakeActor
#define SceneActorCallback FakeSceneActorCb
#define SCENE_ACTOR_DISPATCH_COUNT 2
static FakeSceneActorCb g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] = {test_actor_cb, NULL};
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"
#include "overlays/scenario/shared/Scene_StashPartyExceptRyuAdult.inc.c"
#include "overlays/scenario/shared/Scene_RebuildRyuGarrParty.inc.c"

int main(void) {
    /* Scene_DispatchActor safety */
    FakeActor act = {{0}, 0, 0, 0, 0};
    Scene_DispatchActor(NULL);
    act.callback_index = 1;
    Scene_DispatchActor(&act);
    act.callback_index = 2;
    Scene_DispatchActor(&act);
    act.callback_index = 0xFF;
    Scene_DispatchActor(&act);
    assert(s_actor_cb_calls == 0);
    act.callback_index = 0;
    Scene_DispatchActor(&act);
    assert(s_actor_cb_calls == 1);

    /* SYS_DISPATCH_BYTE bounds + NULL + negative s8 safety */
    {
        const VoidFn tbl[2] = {dispatch_ok, NULL};
        s8 neg = -1;
        SYS_DISPATCH_BYTE(tbl, neg);
        SYS_DISPATCH_BYTE(tbl, 1);
        SYS_DISPATCH_BYTE(tbl, 2);
        SYS_DISPATCH_BYTE(tbl, 255);
        assert(s_dispatch_calls == 0);
        SYS_DISPATCH_BYTE(tbl, 0);
        assert(s_dispatch_calls == 1);

        /* Thunder Clap has one mode followed by four bolt steps. */
        const VoidFn bolt[5] = {NULL, NULL, dispatch_ok, NULL, dispatch_ok};
        SYS_DISPATCH_BYTE_FROM(bolt, 1, neg);
        SYS_DISPATCH_BYTE_FROM(bolt, 1, 0);
        SYS_DISPATCH_BYTE_FROM(bolt, 1, 1);
        SYS_DISPATCH_BYTE_FROM(bolt, 1, 3);
        SYS_DISPATCH_BYTE_FROM(bolt, 1, 4);
        SYS_DISPATCH_BYTE_FROM(bolt, 1, 255);
        assert(s_dispatch_calls == 3);
    }

    /* SAFETY_MSG_RETURN_IF_NEG_INDEX exits cleanly */
    g_UIMessageState.state = 1;
    g_UIMessageState.step = 7;
    msg_neg_helper(-1);
    assert(g_UIMessageState.state == 2 && g_UIMessageState.step == 1);

    /* HOOK_SCENE_SETUP_PARTY_OR_CLEAR */
    s_clear_calls = 0;
    s_setup_rc = 0;
    HOOK_SCENE_SETUP_PARTY_OR_CLEAR(2);
    assert(s_clear_calls == 0);
    s_setup_rc = -1;
    HOOK_SCENE_SETUP_PARTY_OR_CLEAR(2);
    assert(s_clear_calls == 1);

    /* HOOK_SCENE_SETUP_PARTY_AND_SET_VAR0 */
    s_clear_calls = 0;
    g_ScriptVars[0] = 0x55;
    s_setup_rc = 0;
    HOOK_SCENE_SETUP_PARTY_AND_SET_VAR0(4, 0x20);
    assert(g_ScriptVars[0] == 0x20 && s_clear_calls == 0);
    s_setup_rc = 1;
    HOOK_SCENE_SETUP_PARTY_AND_SET_VAR0(4, 0x20);
    assert(g_ScriptVars[0] == 0 && s_clear_calls == 1);

    /* HOOK_SCENE_START_ACTOR */
    memset(&act, 0, sizeof(act));
    s_clear_calls = 0;
    s_setup_rc = 1;
    HOOK_SCENE_START_ACTOR(&act, 3, 5);
    assert(act.header.mode == 0 && act.move_mode == 0 && s_clear_calls == 1);
    s_setup_rc = 0;
    HOOK_SCENE_START_ACTOR(&act, 3, 5);
    assert(act.header.mode == 4 && act.move_mode == 2 && act.script_index == 5 && act.script_cursor == 0);

    /* HOOK_GAME_ENTER_AREA_SETUP_PARTY */
    s_clear_calls = 0;
    s_spawn_calls = 0;
    s_setup_rc = 1;
    g_Game.members[0].pos.x.fixed = 0;
    g_Game.members[0].pos.y.fixed = 0;
    g_ScenarioState.step = 0;
    HOOK_GAME_ENTER_AREA_SETUP_PARTY(0);
    assert(s_spawn_calls == 1 && s_clear_calls == 1);
    g_ScenarioState.step = 6;
    HOOK_GAME_ENTER_AREA_SETUP_PARTY(0);
    assert(s_spawn_calls == 2 && s_clear_calls == 1);

    /* Scene_StashPartyExceptRyuAdult & Scene_RebuildRyuGarrParty with 1-member and 2-member party */
    memset(&g_Game, 0, sizeof(g_Game));
    g_PartySize = 1;
    g_Game.members[0].chr.character_id = CHAR_ID_RYU_ADULT;
    g_StashedPartyIds[0] = 99;
    g_StashedPartyIds[1] = 99;
    g_StashedPartyIds[2] = 99;
    s_remove_calls = 0;
    Scene_StashPartyExceptRyuAdult();
    assert(s_remove_calls == 0);
    assert(g_StashedPartyIds[0] == CHAR_ID_RYU_ADULT);
    assert(g_StashedPartyIds[1] == CHAR_ID_BLANK);
    assert(g_StashedPartyIds[2] == CHAR_ID_BLANK);

    s_join_calls = 0;
    g_StashedPartyIds[1] = CHAR_ID_RYU_YOUNG;
    g_StashedPartyIds[2] = CHAR_ID_BLANK;
    Scene_RebuildRyuGarrParty();
    assert(s_archive_third == CHAR_ID_NINA_ADULT);
    assert(s_join_calls == 3 && s_joined_ids[0] == CHAR_ID_RYU_ADULT && s_joined_ids[1] == CHAR_ID_GARR &&
           s_joined_ids[2] == CHAR_ID_NINA_ADULT);

    g_PartySize = 2;
    g_Game.members[0].chr.character_id = CHAR_ID_RYU_ADULT;
    g_Game.members[1].chr.character_id = CHAR_ID_MOMO;
    s_remove_calls = 0;
    Scene_StashPartyExceptRyuAdult();
    assert(s_remove_calls == 1 && s_removed_ids[0] == CHAR_ID_MOMO);
    assert(g_StashedPartyIds[2] == CHAR_ID_BLANK);
    s_join_calls = 0;
    Scene_RebuildRyuGarrParty();
    assert(s_archive_third == CHAR_ID_MOMO && s_joined_ids[2] == CHAR_ID_MOMO);
    return 0;
}
"""


def test_enhanced_softlock_and_dispatch_guards(tmp_path: Path) -> None:
    cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
    if cc is None:
        pytest.skip("no host C compiler available")
    src = tmp_path / "softlock_probe.c"
    exe = tmp_path / "softlock_probe"
    src.write_text(ENHANCED_SOFTLOCK_PROBE, encoding="utf-8")
    subprocess.run(
        [
            cc,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-fsanitize=undefined,address",
            f"-I{ROOT / 'include'}",
            f"-I{ROOT / 'src'}",
            str(src),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)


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
