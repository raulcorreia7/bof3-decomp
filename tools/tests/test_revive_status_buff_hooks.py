"""Verify non-matching revive, status/ability hit, and stat-change hooks under GCC -O2."""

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
int Probe_Fix(int id);
#define HOOK_VALUE(id, ...) Probe_Hook(id, __VA_ARGS__)
#define HOOK_FIX(id) Probe_Fix(id)
"""

PROBE = r"""
#include <assert.h>
#include <string.h>
#include "overlays/battle/battle/15/battle_15.h"

GameState g_Game;
SaveData g_SaveData;
BattleState g_Battle;
EnemyBattler g_BattleEnemyBattlers[8];
BattleEffect g_BattleEffects[BATTLE_EFFECT_COUNT];
volatile Ability g_Abilities[ABILITY_COUNT];
Stats g_BattleCalcStats[BATTLE_CALC_STATS_COUNT];
#undef g_ScratchPad
static ScratchPad g_ScratchPad;

static int s_rng_val;
static int s_rng_calls;
static int s_hook_calls;
static int s_last_mode;
static int s_last_attacker;
static int s_last_target;
static int s_last_value;
static int s_override_pct;
static int s_use_override;
static int s_fix_immunity_owner;

int rand(void) {
    s_rng_calls++;
    return s_rng_val;
}

void Battle_StartStatusFade(u32 status) { (void)status; }
void GFX_PaletteFreeFadeTarget(void* target) { (void)target; }
void Battle_RestoreQueuedItem(u32 slot) { (void)slot; }
void Battle_CancelTurn(u8 slot) { (void)slot; }

int Probe_Fix(int id) {
    return (id == HOOK_FIX_STATUS_IMMUNITY_OWNER) ? s_fix_immunity_owner : 0;
}

int Probe_Hook(int id, int value, ...) {
    __builtin_va_list args;

    if (id != HOOK_HIT_CHANCE) {
        return value;
    }
    __builtin_va_start(args, value);
    s_last_attacker = __builtin_va_arg(args, int);
    s_last_target = __builtin_va_arg(args, int);
    s_last_mode = __builtin_va_arg(args, int);
    __builtin_va_end(args);
    s_last_value = value;
    s_hook_calls++;
    return s_use_override ? s_override_pct : value;
}

/* Pull in the three real functions directly. */
#include "overlays/battle/battle/15/battle_item_effects.c"

static void Reset(void) {
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_Battle, 0, sizeof(g_Battle));
    memset((u8*)g_BattleEnemyBattlers, 0, sizeof(g_BattleEnemyBattlers));
    memset((u8*)g_BattleCalcStats, 0, sizeof(g_BattleCalcStats));
    g_Battle.active_battler = 0;
    g_Battle.target = 1;
    g_Battle.target_record = &g_Game.members[1].u.turn;
    s_rng_val = 0;
    s_rng_calls = 0;
    s_hook_calls = 0;
    s_last_mode = -1;
    s_last_attacker = -1;
    s_last_target = -1;
    s_last_value = -999;
    s_override_pct = 0;
    s_use_override = 0;
    s_fix_immunity_owner = 0;
}

int main(void) {
    s8* stat_rec;

    /* 1. Revive mode=2: base 75, override 100 guarantees revive without missing. */
    Reset();
    g_Game.members[1].chr.status = STATUS_KO;
    g_Game.members[1].chr.stats.max_hp = 200;
    s_use_override = 1;
    s_override_pct = 100;
    s_rng_val = 99;
    Battle_ReviveQuarterHP();
    assert(s_hook_calls == 1 && s_last_mode == 2);
    assert(s_last_attacker == 0 && s_last_target == 1 && s_last_value == 75);
    assert(s_rng_calls == 0);
    assert((g_Game.members[1].chr.status & STATUS_KO) == 0);
    assert(g_Game.members[1].u.turn.target_flags == 0);
    assert(g_Battle.living_party_count == 1);

    /* 2. Revive mode=2 classic 75%: rng=74 hits, rng=75 misses. */
    Reset();
    g_Game.members[1].chr.status = STATUS_KO;
    g_Game.members[1].chr.stats.max_hp = 200;
    s_rng_val = 74;
    Battle_ReviveQuarterHP();
    assert(s_last_mode == 2 && (g_Game.members[1].chr.status & STATUS_KO) == 0);

    Reset();
    g_Game.members[1].chr.status = STATUS_KO;
    g_Game.members[1].chr.stats.max_hp = 200;
    s_rng_val = 75;
    Battle_ReviveQuarterHP();
    assert(s_last_mode == 2 && (g_Game.members[1].chr.status & STATUS_KO) != 0);
    assert(g_Game.members[1].u.turn.target_flags == 1);

    /* 3. Stat change mode=4: scales delta before [-25, 50] clamp. */
    Reset();
    s_use_override = 1;
    s_override_pct = 15;
    Battle_AddStatClamped(10, 0);
    stat_rec = (s8*)g_Battle.target_record;
    assert(s_hook_calls == 1 && s_last_mode == 4 && s_last_value == 10);
    assert(stat_rec[0x14] == 15);

    s_override_pct = 90;
    Battle_AddStatClamped(20, 0);
    assert(stat_rec[0x14] == 50);

    s_override_pct = -100;
    Battle_AddStatClamped(-20, 0);
    assert(stat_rec[0x14] == -25);

    /* 4. Element/Status hit mode=3: 0=hit, 1=miss; neutral enemy resistance = 100. */
    Reset();
    g_BattleCalcStats[1].intelligence = 100; /* threshold = 70 */
    g_BattleCalcStats[0].intelligence = 125; /* rate = 100 */
    g_BattleEnemyBattlers[1].stats.resistances[RES_INDEX_STATUS] = 2;
    s_rng_val = 69;
    assert(Battle_RollElementHit(0, 4, ELEM_STATUS) == 0);
    assert(s_hook_calls == 1 && s_last_mode == 3 && s_last_value == 70);
    assert(s_last_attacker == 0 && s_last_target == 4);

    Reset();
    g_BattleCalcStats[1].intelligence = 100;
    g_BattleCalcStats[0].intelligence = 125;
    g_BattleEnemyBattlers[2].stats.resistances[RES_INDEX_STATUS] = 2;
    s_use_override = 1;
    s_override_pct = 100;
    s_rng_val = 99;
    assert(Battle_RollStatusHit(0, 5) == 0);
    assert(s_hook_calls == 1 && s_last_mode == 3 && s_last_value == 70);

    Reset();
    g_BattleCalcStats[1].intelligence = 100;
    g_BattleCalcStats[0].intelligence = 125;
    g_BattleEnemyBattlers[2].stats.resistances[RES_INDEX_STATUS] = 2;
    s_use_override = 1;
    s_override_pct = 0;
    s_rng_val = 0;
    assert(Battle_RollStatusHit(0, 5) == 1);

    /* Guaranteed hit (temp == -1): returns 0 without calling hook. */
    Reset();
    assert(Battle_RollElementHit(0, 4, 0) == 0);
    assert(s_hook_calls == 0);
    g_BattleEnemyBattlers[1].stats.resistances[RES_INDEX_STATUS] = 0;
    assert(Battle_RollStatusHit(0, 4) == 0);
    assert(s_hook_calls == 0);

    /* Battle_PickAbility / Battle_RollHitForSelection also uses mode=3. */
    Reset();
    g_BattleCalcStats[1].intelligence = 100;
    g_BattleCalcStats[0].intelligence = 125;
    g_BattleEnemyBattlers[3].stats.resistances[RES_INDEX_STATUS] = 2;
    g_Battle.action_id = 0;
    *(u16*)&g_Abilities[0].element = ELEM_STATUS;
    s_use_override = 1;
    s_override_pct = 100;
    assert(Battle_PickAbility(0, 6) == 0);
    assert(s_hook_calls == 1 && s_last_mode == 3 && s_last_value == 70);
    assert(s_last_attacker == 0 && s_last_target == 6);

    /* 5. Equipment status immunity (64-bit struct offset + HOOK_FIX_STATUS_IMMUNITY_OWNER + NULL/enemy guards). */
    /* 5a. NULL g_Game.current with both fix=0 and fix=1 must never deref NULL or index OOB on enemies. */
    Reset();
    g_Game.current = NULL;
    s_fix_immunity_owner = 0;
    assert(Battle_LacksAccessory(0, 9) == true);
    assert(Battle_LacksAccessory(3, 9) == true);
    assert(Battle_LacksArmor(0, 0x2B) == 1);
    assert(Battle_LacksArmor(3, 0x2B) == 1);
    assert(Battle_LacksArmor(7, 0x2B) == 1);
    assert(Battle_LacksHelmet(0, 0x2B) == 1);
    assert(Battle_LacksHelmet(3, 0x2B) == 1);
    assert(Battle_LacksHelmet(7, 0x2B) == 1);
    Battle_AddStatus(3, STATUS_BLIND);
    assert((g_BattleEnemyBattlers[0].status & STATUS_BLIND) != 0);

    Reset();
    g_Game.current = NULL;
    s_fix_immunity_owner = 1;
    assert(Battle_LacksAccessory(3, 9) == true);
    assert(Battle_LacksArmor(7, 0x2B) == 1);
    assert(Battle_LacksHelmet(7, 0x2B) == 1);
    Battle_AddStatus(7, STATUS_BLIND);
    assert((g_BattleEnemyBattlers[4].status & STATUS_BLIND) != 0);

    /* 5b. 64-bit canary: chr.name[0..1]=0x2B must NOT spoof helmet/armor immunity in either mode. */
    Reset();
    g_Game.current = &g_Game.members[0];
    g_Game.members[0].chr.name[0] = 0x2B;
    g_Game.members[0].chr.name[1] = 0x2B;
    g_Game.members[1].chr.name[0] = 0x2B;
    g_Game.members[1].chr.name[1] = 0x2B;
    s_fix_immunity_owner = 0;
    assert(Battle_LacksHelmet(1, 0x2B) == 1 && Battle_LacksArmor(1, 0x2B) == 1);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) != 0);
    g_Game.members[1].chr.status = 0;
    g_Battle.pending_status = 0;
    s_fix_immunity_owner = 1;
    assert(Battle_LacksHelmet(1, 0x2B) == 1 && Battle_LacksArmor(1, 0x2B) == 1);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) != 0);

    /* 5c. Mismatched g_Game.current=&members[0] vs target=1 wearing Sun Mask (0x2B) alone. */
    Reset();
    g_Game.current = &g_Game.members[0];
    g_Game.members[0].chr.equip.helmet = 0;
    g_Game.members[0].chr.equip.armor = 0;
    g_Game.members[1].chr.equip.helmet = 0x2B;
    g_Game.members[1].chr.equip.armor = 0x19;
    s_fix_immunity_owner = 0; /* vanilla checks g_Game.current (members[0]) */
    assert(Battle_LacksHelmet(1, 0x2B) == 1 && Battle_LacksArmor(1, 0x19) == 1);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) != 0);
    g_Game.members[1].chr.status = 0;
    g_Battle.pending_status = 0;
    s_fix_immunity_owner = 1; /* fixed checks target members[1] */
    assert(Battle_LacksHelmet(1, 0x2B) == 0 && Battle_LacksArmor(1, 0x19) == 0);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) == 0);
    Battle_AddStatus(2, STATUS_BLIND);
    assert((g_Game.members[2].chr.status & STATUS_BLIND) != 0);

    /* 5d. Reverse mismatch: g_Game.current=&members[0] wears Sun Mask, target=1 does not. */
    Reset();
    g_Game.current = &g_Game.members[0];
    g_Game.members[0].chr.equip.helmet = 0x2B;
    s_fix_immunity_owner = 0;
    assert(Battle_LacksHelmet(1, 0x2B) == 0);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) == 0);
    g_Battle.pending_status = 0;
    s_fix_immunity_owner = 1;
    assert(Battle_LacksHelmet(1, 0x2B) == 1);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) != 0);

    /* 5e. Isolated accessory=9 mismatch with fix=0 vs fix=1. */
    Reset();
    g_Game.current = &g_Game.members[0];
    g_Game.members[1].chr.equip.accessories[1] = 9;
    s_fix_immunity_owner = 0;
    assert(Battle_LacksAccessory(1, 9) == true);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) != 0);
    g_Game.members[1].chr.status = 0;
    g_Battle.pending_status = 0;
    s_fix_immunity_owner = 1;
    assert(Battle_LacksAccessory(1, 9) == false);
    Battle_AddStatus(1, STATUS_BLIND);
    assert((g_Game.members[1].chr.status & STATUS_BLIND) == 0);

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
def test_revive_status_buff_hooks(tmp_path: Path, extra_flags: list[str]) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    hook = tmp_path / "hook.h"
    hook.write_text(HOOK)
    harness = tmp_path / "harness.c"
    harness.write_text(PROBE)
    binary = tmp_path / "revive_status_buff_hooks"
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
