"""Verify party-change-anywhere, archive-compose, field rebuild, and post-writeback hooks."""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HOOK = r"""
int Probe_HookValue(int id, int value, ...);
int Probe_HookEvent(int id, ...);
#define HOOK_VALUE(id, ...) Probe_HookValue(id, __VA_ARGS__)
#define HOOK_EVENT(id, ...) Probe_HookEvent(id, __VA_ARGS__)
"""

PROBE = r"""
#include <assert.h>
#include <string.h>
#include "engine/game/00/game_00.h"
#include "hooks/bof3_hook_abi.h"
#include "hooks/mods.h"
#include "overlays/battle/battle/03/battle_03.h"

GameState g_Game;
GameAreaState g_GameArea;
SaveData g_SaveData;
BattleState g_Battle;
const u8 g_CharSlot[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
const u8 g_PartyArchiveMembers[PARTY_ARCHIVE_COUNT][PARTY_SLOT_COUNT] = {
    {0, 1, 2}, {0, 1, 5}, {0, 1, 6}, {0, 2, 5}, {0, 2, 6},
    {0, 3, 4}, {0, 5, 6}, {2, 4, 7}, {2, 5, 7}, {2, 6, 7},
    {2, 7, 8}, {2, 7, 10}, {3, 4, 9}, {4, 5, 7}, {4, 6, 7},
    {4, 7, 8}, {5, 6, 7}, {5, 7, 8}, {6, 7, 8}, {0, 0, 0},
};

#undef g_ScratchPad
static ScratchPad g_ScratchPad;

static int s_missing_calls;
static int s_compose_return;
static int s_compose_calls;
static int s_can_change_return;
static int s_can_change_calls;
static int s_sprite_loads;
static int s_last_sprite_char[3];
static int s_status_flag_calls;
static int s_script_select_calls;
static int s_archive_loads;
static int s_copy_chars_calls;
static int s_battle_end_calls;
static int s_battle_end_stage;
static int s_copy_before_event;

int Probe_HookValue(int id, int value, ...) {
    if (id == HOOK_CAN_CHANGE_PARTY) {
        s_can_change_calls++;
        return s_can_change_return;
    }
    if (id == HOOK_PARTY_COMPOSE_ARCHIVE) {
        s_compose_calls++;
        return s_compose_return;
    }
    return value;
}

int Probe_HookEvent(int id, ...) {
    __builtin_va_list args;

    if (id == HOOK_BATTLE_END) {
        __builtin_va_start(args, id);
        s_battle_end_stage = __builtin_va_arg(args, int);
        __builtin_va_end(args);
        s_copy_before_event = (s_copy_chars_calls == 1);
        s_battle_end_calls++;
    }
    return 0;
}

void SYS_ShowFileNotFound(void) { s_missing_calls++; }
s32 SYS_TestFlag(void* bits, s32 bit_index) { (void)bits; (void)bit_index; return 0; }
void EMI_ArchiveLoad(u32 id) { (void)id; s_archive_loads++; }
s32 EMI_IsReady(void) { return 1; }
void SYS_ThreadWait(u16 countdown) { (void)countdown; }
u8 Party_CountOrder(u8 order) {
    u8 n = 0;
    while (n < 3 && g_SaveData.party.order[order][n] != CHAR_ID_BLANK) {
        n++;
    }
    return n;
}
void Party_MemberLoadSprite(s32 character_id, s32 party_slot) {
    if (party_slot >= 0 && party_slot < 3) {
        s_last_sprite_char[party_slot] = character_id;
    }
    s_sprite_loads++;
}
void Party_SetFieldFlagsByStatus(void) { s_status_flag_calls++; }
void Script_Select(u8 direction) { (void)direction; s_script_select_calls++; }
void Battle_ClearEnemyBattlers(void) {}
void Battle_ClearEffectSlots(void) {}
void Battle_CopyCharactersToMembers(void) { s_copy_chars_calls++; }
void Char_RebuildStats(Character* chr) { (void)chr; }

#include "engine/emi/loader/emi_party_load.c"

int main(void) {
    const Bof3HookDescriptor* d_change;
    const Bof3HookDescriptor* d_compose;
    void* saved_self;
    u8 result;

    /* 1. Verify ABI descriptors. */
    d_change = Bof3Hook_FindByApi("menu.can_change_party");
    assert(d_change != NULL && d_change->id == HOOK_CAN_CHANGE_PARTY && d_change->id == 268u);
    assert(d_change->range_min == 0 && d_change->range_max == 1);

    d_compose = Bof3Hook_FindByApi("party.compose_archive");
    assert(d_compose != NULL && d_compose->id == HOOK_PARTY_COMPOSE_ARCHIVE && d_compose->id == 269u);
    assert(d_compose->range_min == -1 && d_compose->range_max == 254);

    /* 2. Verify HOOK_CAN_CHANGE_PARTY_CHECK. */
    s_can_change_calls = 0;
    s_can_change_return = 1;
    assert(HOOK_CAN_CHANGE_PARTY_CHECK(0, 12) == 1 && s_can_change_calls == 1);
    s_can_change_return = 0;
    assert(HOOK_CAN_CHANGE_PARTY_CHECK(1, 12) == 0 && s_can_change_calls == 2);

    /* 3. Verify HOOK_PARTY_COMPOSE_ARCHIVE fallback on unmatched triple (0, 3, 7). */
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    g_SaveData.emi_loaded_character_index = GAME_NONE;
    s_missing_calls = 0;
    s_compose_calls = 0;
    s_compose_return = 42;
    result = EMI_PartyFindArchive(0, 3, 7);
    assert(s_compose_calls == 1 && s_missing_calls == 0 && result == 42);

    s_missing_calls = 0;
    s_compose_calls = 0;
    s_compose_return = -1;
    result = EMI_PartyFindArchive(0, 3, 7);
    assert(s_compose_calls == 1 && s_missing_calls == 1 && result == GAME_NONE);

    s_missing_calls = 0;
    s_compose_calls = 0;
    s_compose_return = 255; /* GAME_NONE rejected */
    result = EMI_PartyFindArchive(0, 3, 7);
    assert(s_compose_calls == 1 && s_missing_calls == 1 && result == GAME_NONE);

    /* 4. Verify HOOK_PARTY_REBUILD_FIELD_ACTORS preserves position/facing/self and reloads sprites. */
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    g_SaveData.party.order[PARTY_ORDER_FIELD][0] = 0;
    g_SaveData.party.order[PARTY_ORDER_FIELD][1] = 2;
    g_SaveData.party.order[PARTY_ORDER_FIELD][2] = 5;
    g_SaveData.characters[0].character_id = 0;
    g_SaveData.characters[2].character_id = 2;
    g_SaveData.characters[5].character_id = 5;
    g_Game.members[0].pos.x.fixed = 12345;
    g_Game.members[0].pos.y.fixed = 67890;
    g_Game.members[0].facing = 7;
    ((Actor*)&g_Game.members[0])->direction = 7;
    saved_self = (void*)&g_Game.members[2];
    SELF_SET(saved_self);
    s_sprite_loads = 0;
    s_status_flag_calls = 0;
    s_script_select_calls = 0;
    HOOK_PARTY_REBUILD_FIELD_ACTORS();
    assert(g_Game.party_size == 3);
    assert(s_sprite_loads == 3 && s_status_flag_calls == 3 && s_script_select_calls == 3);
    assert(s_last_sprite_char[0] == 0 && s_last_sprite_char[1] == 2 && s_last_sprite_char[2] == 5);
    assert(g_Game.members[0].character_index == 0);
    assert(g_Game.members[1].character_index == 2);
    assert(g_Game.members[2].character_index == 5);
    assert(g_Game.members[0].pos.x.fixed == 12345 && g_Game.members[0].pos.y.fixed == 67890);
    assert(g_Game.members[0].facing == 7);
    assert(SELF(void) == saved_self);

    /* 5. Verify HOOK_BATTLE_END stage 4 fires after Battle_CopyCharactersToMembers. */
    s_copy_chars_calls = 0;
    s_battle_end_calls = 0;
    s_battle_end_stage = -1;
    s_copy_before_event = 0;
    Battle_CopyCharactersToMembers();
    (void)HOOK_EVENT(HOOK_BATTLE_END, 4);
    assert(s_battle_end_calls == 1 && s_battle_end_stage == 4 && s_copy_before_event == 1);

    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
@pytest.mark.parametrize(
    "extra_flags",
    [[], ["-fsanitize=undefined", "-fno-sanitize-recover=undefined"]],
)
def test_party_change_and_post_writeback(
    tmp_path: Path, extra_flags: list[str]
) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    hook = tmp_path / "hook.h"
    hook.write_text(HOOK)
    harness = tmp_path / "harness.c"
    harness.write_text(PROBE)
    binary = tmp_path / "party_change_and_post_writeback"
    cmd = [
        "gcc",
        "-std=gnu90",
        "-O2",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-fwrapv",
        "-fno-strict-aliasing",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        *extra_flags,
        "-include",
        str(hook),
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        str(harness),
        str(ROOT / "native" / "hook_descriptors.c"),
        "-o",
        str(binary),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([binary], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr


def test_ally_button_color_uses_can_change_party_hook() -> None:
    inc = (ROOT / "src/overlays/menu/shared/Menu_DrawCommandWindows.inc.c").read_text(
        encoding="utf-8"
    )
    assert "g_MenuCommandRows[row][1 + i] == 0x12" in inc
    assert "HOOK_CAN_CHANGE_PARTY_CHECK(" in inc
    assert (
        "(g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP), g_GameArea.area_id)"
        in inc
    )
