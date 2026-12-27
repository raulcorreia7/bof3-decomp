"""Verify non-matching dragon AP upkeep runs once without underflow and before turn AP regen."""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HOOK = r"""
int Probe_Hook(int id, int value, ...);
#define HOOK_VALUE(id, ...) Probe_Hook(id, __VA_ARGS__)
"""

PROBE = r"""
#include <assert.h>
#include <string.h>
#include "overlays/battle/battle/03/battle_round_end.c"

GameState g_Game;
SaveData g_SaveData;
BattleState g_Battle;
EnemyBattler g_BattleEnemyBattlers[8];
u8 g_BattleMessageActive;
s32 g_SndVoiceStatus[SND_VOICE_COUNT];
u8 g_BattleTurnOrder[16];
u8 g_BattleEnemyCount;
u8 g_BattlePlayerCount;
volatile Ability g_Abilities[ABILITY_COUNT];
u8 g_TextVariables[TEXT_VARIABLE_SLOTS][TEXT_VARIABLE_LENGTH];
PORT(const) Callback g_BattleTurnLearnSubStepHandlers[BATTLE_TURN_LEARN_SUBSTEP_COUNT];
void* g_BattlePanelEntries;

u8 Battle_RollStatusRecovery(u32 battler_index) { (void)battler_index; return 0; }
void Battle_SetPoisonDamage(u32 battler_index) { (void)battler_index; }
void Battle_OpenPanel(void) {}
u8* UI_MessageGetText(u32 resource_id) { (void)resource_id; return 0; }
void Battle_SetTextEnemyName(u32 enemy_index) { (void)enemy_index; }
void Battle_SetTextPartyName(u32 party_slot) { (void)party_slot; }
u16 Battle_CureStatus(u8 battler_index, u16 status_mask) { (void)battler_index; (void)status_mask; return 0; }
void Battle_QueueEvent(u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload) {
    (void)event_type;
    (void)event_value;
    (void)group;
    (void)timer;
    (void)payload;
}

static int s_hook_cost;
static int s_regen_ap;
static int s_dragon_cost_calls;
static int s_regen_ap_calls;
static int s_trace[16];
static int s_trace_len;

static void Record(int ev) {
    if (s_trace_len < 16) {
        s_trace[s_trace_len++] = ev;
    }
}

u8 Battle_SlotIsBlocked(u32 slot) {
    (void)slot;
    return 0;
}

void Battle_SetSlotPending(u32 slot) {
    g_BattlePendingSlotFlags |= (u8)(1u << slot);
}

int Probe_Hook(int id, int value, ...) {
    __builtin_va_list args;
    int slot;

    __builtin_va_start(args, value);
    slot = __builtin_va_arg(args, int);
    __builtin_va_end(args);

    if (id == HOOK_DRAGON_AP_COST) {
        assert(slot == 0);
        s_dragon_cost_calls++;
        Record(1);
        return s_hook_cost;
    }
    if (id == HOOK_TURN_REGEN_AP && slot == 0) {
        s_regen_ap_calls++;
        Record(2);
        return s_regen_ap;
    }
    return value;
}

static void ResetDragon(u16 ap, int hook_cost, int regen_ap) {
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_Battle, 0, sizeof(g_Battle));
    g_BattlePendingSlotFlags = 0;
    g_BattleSubStep = 0;
    g_BattleState = 0;
    g_Battle.gene_ap_cost = 20;
    s_hook_cost = hook_cost;
    s_regen_ap = regen_ap;
    s_dragon_cost_calls = 0;
    s_regen_ap_calls = 0;
    s_trace_len = 0;

    g_Game.members[0].chr.character_id = CHAR_ID_RYU_ADULT;
    g_Game.members[0].chr.ap = ap;
    g_Game.members[0].chr.stats.max_ap = 100;
    g_Game.members[0].chr.hp = 100;
    g_Game.members[0].chr.stats.max_hp = 100;
    g_Game.members[0].u.turn.action_flags.volatile_value = BATTLER_ACTION_DRAGON_FORM;
    g_Battle.dragon_form = 1;
}

int main(void) {
    /* 1. ap=5, cost=10: reverts cleanly without touching AP; hook evaluated once. */
    ResetDragon(5, 10, 0);
    assert(Battle_StepBattlers() == 1);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 5);
    assert(g_Game.members[0].header.mode == 6);
    assert(g_Game.members[0].header.step == 4);
    assert(g_Game.members[0].sub.sub_step == 4);
    assert(g_BattlePendingSlotFlags == 1);

    /* 2. ap=12, cost=10: subtracts once to ap=2 (used to underflow u16 to 65528). */
    ResetDragon(12, 10, 0);
    assert(Battle_StepBattlers() == 1);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 2);
    assert(g_Game.members[0].u.turn.ap_change == 10);
    assert(g_Game.members[0].header.mode == 6);
    assert(g_Game.members[0].header.step == 5);
    assert(g_Game.members[0].sub.sub_step == 0);
    assert(g_Game.members[0].u.turn.target_flags == BATTLE_HIT_AP);
    assert(g_BattlePendingSlotFlags == 1);

    /* 3. ap=25, cost=10: pays upkeep once (ap=15, not 5). */
    ResetDragon(25, 10, 0);
    assert(Battle_StepBattlers() == 1);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 15);
    assert(g_Game.members[0].u.turn.ap_change == 10);

    /* 4. ap=10, cost=10: drops cleanly to ap=0 without underflow. */
    ResetDragon(10, 10, 0);
    assert(Battle_StepBattlers() == 1);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 0);
    assert(g_Game.members[0].u.turn.ap_change == 10);
    assert(g_Game.members[0].header.step == 5);

    /* 5. ap=10, cost=0: stays transformed, no deduction, no pending slot. */
    ResetDragon(10, 0, 0);
    assert(Battle_StepBattlers() == 0);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 10);
    assert(g_Game.members[0].u.turn.ap_change == 0);
    assert(g_BattlePendingSlotFlags == 0);

    /* 6. ap=10, cost=-5: negative hook cost clamped to 0 (no heal, no pending). */
    ResetDragon(10, -5, 0);
    assert(Battle_StepBattlers() == 0);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 10);
    assert(g_Game.members[0].u.turn.ap_change == 0);
    assert(g_BattlePendingSlotFlags == 0);

    /* 7. ap=60000, cost=70000: reverts cleanly without integer truncation. */
    ResetDragon(60000, 70000, 0);
    assert(Battle_StepBattlers() == 1);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 60000);
    assert(g_Game.members[0].header.mode == 6);
    assert(g_Game.members[0].header.step == 4);

    /* 7b. ap=40000, cost=35000: drains cleanly and clamps ap_change to s16 max (no negative wrap). */
    ResetDragon(40000, 35000, 0);
    assert(Battle_StepBattlers() == 1);
    assert(s_dragon_cost_calls == 1);
    assert(g_Game.members[0].chr.ap == 5000);
    assert(g_Game.members[0].u.turn.ap_change == 32767);
    assert(g_Game.members[0].header.mode == 6);
    assert(g_Game.members[0].header.step == 5);

    /* 8. Battle_RoundEndStatuses runs Dragon AP upkeep (step 9) BEFORE turn AP regen (step 11). */
    ResetDragon(5, 10, -10);
    g_Battle.phase.sub_step = BATTLE_ROUND_END_REGEN;
    Battle_RoundEndStatuses();
    assert(s_dragon_cost_calls == 1);
    assert(s_regen_ap_calls == 0);
    assert(g_Battle.phase.sub_step == BATTLE_ROUND_END_WAIT_REGEN);
    assert(g_Game.members[0].header.mode == 6);
    assert(g_Game.members[0].header.step == 4);
    assert(g_Game.members[0].sub.sub_step == 4);

    /* Finish revert animation wait -> advances to step 11 (turn regen). */
    g_BattlePendingSlotFlags = 0;
    g_BattleSubStep = g_Battle.phase.sub_step;
    Battle_RoundEndStatuses();
    assert(g_Battle.phase.sub_step == BATTLE_ROUND_END_DRAGON_AP);

    /* Step 11 runs Battle_ApplyTurnDamage and waits at step 12 for AP regen animation. */
    Battle_RoundEndStatuses();
    assert(s_regen_ap_calls == 1);
    assert(s_trace_len == 2 && s_trace[0] == 1 && s_trace[1] == 2);
    assert(g_Game.members[0].u.turn.ap_change == -10);
    assert(g_Battle.phase.sub_step == BATTLE_ROUND_END_WAIT_DRAGON_AP);

    /* Finish regen wait -> DONE -> reset sub_step=0 and advance phase.step. */
    g_BattlePendingSlotFlags = 0;
    g_BattleSubStep = g_Battle.phase.sub_step;
    Battle_RoundEndStatuses();
    assert(g_Battle.phase.sub_step == BATTLE_ROUND_END_DONE);
    Battle_RoundEndStatuses();
    assert(g_Battle.phase.sub_step == 0);
    assert(g_Battle.phase.step == 1);

    /* 9. ap=12, cost=10, regen_ap=-5: upkeep subtracts once to ap=2 BEFORE regen runs. */
    ResetDragon(12, 10, -5);
    g_Battle.phase.sub_step = BATTLE_ROUND_END_REGEN;
    Battle_RoundEndStatuses();
    assert(g_Game.members[0].chr.ap == 2);
    assert(g_Game.members[0].u.turn.ap_change == 10);
    assert(s_regen_ap_calls == 0);
    assert(g_Battle.phase.sub_step == BATTLE_ROUND_END_WAIT_REGEN);

    g_BattlePendingSlotFlags = 0;
    g_BattleSubStep = g_Battle.phase.sub_step;
    Battle_RoundEndStatuses();
    Battle_RoundEndStatuses();
    assert(s_trace_len == 2 && s_trace[0] == 1 && s_trace[1] == 2);
    assert(g_Game.members[0].u.turn.ap_change == -5);
    assert(g_Game.members[0].chr.ap == 2);
    assert(g_Battle.phase.sub_step == BATTLE_ROUND_END_WAIT_DRAGON_AP);

    /* 10. ap=12, cost=0, regen_ap=0: falls through 9 -> 11 -> advance in one call. */
    ResetDragon(12, 0, 0);
    g_Battle.phase.sub_step = BATTLE_ROUND_END_REGEN;
    Battle_RoundEndStatuses();
    assert(s_trace_len == 2 && s_trace[0] == 1 && s_trace[1] == 2);
    assert(g_Battle.phase.sub_step == 0);
    assert(g_Battle.phase.step == 1);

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
def test_dragon_ap_underflow_and_regen_order(
    tmp_path: Path, extra_flags: list[str]
) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    hook = tmp_path / "hook.h"
    hook.write_text(HOOK)
    harness = tmp_path / "harness.c"
    harness.write_text(PROBE)
    binary = tmp_path / "dragon_ap_round_end"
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
        "-o",
        str(binary),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([binary], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr
