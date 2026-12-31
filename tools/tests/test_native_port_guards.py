"""Consolidated native seam, call-type, battle mechanic, save, memory, and SDK tests."""

from __future__ import annotations

import hashlib
import re
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build import objdiff_config
from checks.host_c32 import FLAGS_C64, HOST_PSYQ_DIR
from harness import cc
from harness.cparse import mask, strip_comments

INCLUDE = ROOT / "include"
_BATTLE15 = ROOT / "src/overlays/battle/battle/15"
_MEM_FLAGS = [
    "gcc",
    "-m32",
    "-std=gnu89",
    "-w",
    "-DTARGET_PSX=0",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    "include/platform/psx/psyq",
]
_LITERAL_CAST = re.compile(
    r"\(\s*[A-Za-z_][\w\s]*\*+\s*\)\s*\(?\s*0[xX]8[0-9A-Fa-f]{7}"
)


def _run_c_probe(
    tmp_path: Path,
    name: str,
    source: str,
    sdk: Path,
    *,
    sources: list[str | Path] = (),
    extra_flags: list[str] = (),
    std: str = "gnu89",
    stdin: bool = False,
) -> None:
    exe = tmp_path / name
    cmd = [
        "gcc",
        f"-std={std}",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        *extra_flags,
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        *[str(s) for s in sources],
        "-o",
        str(exe),
    ]
    if stdin:
        cmd.extend(["-xc", "-"])
        build = subprocess.run(
            cmd, input=source, cwd=ROOT, capture_output=True, text=True, check=False
        )
    else:
        harness = tmp_path / f"{name}.c"
        harness.write_text(source)
        cmd.append(str(harness))
        build = subprocess.run(
            cmd, cwd=ROOT, capture_output=True, text=True, check=False
        )
    assert build.returncode == 0, build.stderr
    run = subprocess.run([str(exe)], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stdout + run.stderr


def _compile_syntax(
    compiler: str,
    std: str,
    code: str,
    *,
    extra: list[str] | None = None,
    tmp_path: Path,
) -> subprocess.CompletedProcess[str]:
    cmd = [
        compiler,
        f"-std={std}",
        "-DTARGET_PSX=0",
        f"-I{INCLUDE}",
        "-isystem",
        str(INCLUDE / "platform/psx/psyq"),
        *(extra or []),
        "-x",
        "c++" if compiler.endswith("++") else "c",
        "-fsyntax-only",
        "-",
    ]
    return subprocess.run(
        cmd, input=code, capture_output=True, text=True, check=False, cwd=tmp_path
    )


def _has_tool(name: str) -> bool:
    return shutil.which(name) is not None


_BATTLE_DROPS_HARNESS = """\
#include <assert.h>
#include <string.h>
#include "overlays/battle/battle/03/battle_enemy_events.c"

static int s_rng_calls;

int rand(void) {
    s_rng_calls++;
    return 0;
}

BattleState g_Battle;
GameState g_Game;
EnemyBattler* g_BattleCurrentEnemy;
DropChances g_BattleDropChances = {{0, 255, 255, 255, 255, 255, 255, 255}};

static void SeedDrops(u8 count) {
    u8 k;
    memset(&g_Battle.outcome, 0, sizeof(g_Battle.outcome));
    g_Battle.outcome.drop_count = count;
    for (k = 0; k < count && k < 16; k++) {
        g_Battle.outcome.drops.items[k] = (u16)(100 + k);
        g_Battle.outcome.drops.item_counts[k] = 1;
    }
}

int main(void) {
    EnemyBattler enemy;
    memset(&enemy, 0, sizeof(enemy));
    g_BattleCurrentEnemy = &enemy;

    SeedDrops(14);
    enemy.drops[0].item = 200;
    enemy.drops[0].rate = 1;
    enemy.drops[1].item = 0;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 1);
    assert(g_Battle.outcome.drop_count == 15);
    assert(g_Battle.outcome.drops.items[14] == 200 && g_Battle.outcome.drops.item_counts[14] == 1);
    assert(enemy.drops[0].item == 0);

    SeedDrops(15);
    enemy.drops[0].item = 105;
    enemy.drops[0].rate = 1;
    enemy.drops[1].item = 201;
    enemy.drops[1].rate = 1;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 2);
    assert(g_Battle.outcome.drop_count == 15);
    assert(g_Battle.outcome.drops.item_counts[5] == 2);
    assert(g_Battle.outcome.drops.items[15] == 201 && g_Battle.outcome.drops.item_counts[15] == 1);
    assert(enemy.drops[0].item == 0 && enemy.drops[1].item == 0);

    SeedDrops(0);
    enemy.drops[0].item = 203;
    enemy.drops[0].rate = 0xFF;
    enemy.drops[1].item = 0;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 1);
    assert(g_Battle.outcome.drop_count == 1 && g_Battle.outcome.drops.items[0] == 203);

    SeedDrops(16);
    g_Battle.outcome.drop_count = 16;
    enemy.drops[0].item = 202;
    enemy.drops[0].rate = 1;
    enemy.drops[1].item = 0;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 1 && g_Battle.outcome.drop_count == 15);
    assert(g_Battle.outcome.drops.items[15] == 202 && g_Battle.outcome.drops.item_counts[15] == 1);
    assert(enemy.drops[0].item == 0);

    SeedDrops(16);
    g_Battle.outcome.drop_count = 255;
    enemy.drops[0].item = 0;
    enemy.drops[1].item = 0;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 0 && g_Battle.outcome.drop_count == 15);
    return 0;
}
"""


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host GCC")
@pytest.mark.parametrize(
    "extra_flags", [[], ["-fsanitize=bounds", "-fno-sanitize-recover=bounds"]]
)
def test_battle_roll_enemy_drops_o3_bounds(
    tmp_path: Path, host_psyq_headers: Path, extra_flags: list[str]
) -> None:
    _run_c_probe(
        tmp_path,
        "battle-drops",
        _BATTLE_DROPS_HARNESS,
        host_psyq_headers,
        extra_flags=["-O3", "-Werror=stringop-overflow", *extra_flags],
    )


_FORMATION_TARGET_HARNESS = """\
#include <assert.h>
#include "overlays/battle/battle/03/battle_enemy_ai.c"

static unsigned int s_blocked_mask;
static int s_rng_calls;
static int s_rng_value;

int rand(void) {
    s_rng_calls++;
    return s_rng_value;
}

u8 Battle_SlotIsBlocked(u32 slot) {
    return (u8)((s_blocked_mask & (1u << slot)) != 0u);
}

GameState g_Game;
volatile Ability g_Abilities[ABILITY_COUNT];
BattleState g_Battle;
SaveData g_SaveData;
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
u8 g_BattleAIActionSlots[36];
EnemyBattler* g_BattleCurrentEnemy;
u8 Battle_CheckInfluenceTarget(u8 slot) { (void)slot; return 1; }
BattlePartialTargetWeights s_BattlePartialPartyTargetWeights[BATTLE_PARTIAL_FORMATION_COUNT] = {
    {{0x09, 0x07}},
    {{0x0C, 0x04}},
    {{0x08, 0x08}},
};
u8 s_BattleFullPartyTargetWeights[6][3] = {
    {0x06, 0x06, 0x04},
    {0x0A, 0x03, 0x03},
    {0x06, 0x05, 0x05},
    {0x08, 0x05, 0x03},
    {0x06, 0x06, 0x04},
    {0x08, 0x05, 0x03},
};

int main(void) {
    int r;

    g_Battle.flags = 0;
    g_Battle.living_enemy_count = 1;
    g_BattleEnemyBattlers[0].choice_ai = 0;
    g_BattleAIActionSlots[0] = 0;
    g_BattleEnemyBattlers[0].event_flags = 0;
    g_BattleEnemyBattlers[0].status = 0;
    g_BattleEnemyBattlers[0].turn.action_flags.value = 0;

    g_Battle.party_count = 2;
    s_blocked_mask = 0x3u;
    for (r = 0; r < 5; r++) {
        g_SaveData.party.formation = (u8)r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == GAME_NONE);
        assert(s_rng_calls == 0);
        g_Battle.target_selector = 0;
        Battle_ChooseEnemyAction(0);
        assert(g_Battle.target_selector == GAME_NONE);
        assert(g_Battle.action_type == BATTLE_ACTION_NONE);
        assert(g_BattleEnemyBattlers[0].turn.command.type == BATTLE_COMMAND_EXAMINE);
    }

    g_Battle.party_count = 3;
    s_blocked_mask = 0x7u;
    for (r = 0; r < 8; r++) {
        g_SaveData.party.formation = (u8)r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == GAME_NONE);
        assert(s_rng_calls == 0);
        g_Battle.target_selector = 0;
        Battle_ChooseEnemyAction(0);
        assert(g_Battle.target_selector == GAME_NONE);
        assert(g_Battle.action_type == BATTLE_ACTION_NONE);
        assert(g_BattleEnemyBattlers[0].turn.command.type == BATTLE_COMMAND_EXAMINE);
    }

    g_Battle.party_count = 2;
    g_SaveData.party.formation = 3;
    s_blocked_mask = 0x0u;
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 0 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 1 && s_rng_calls == 1);

    s_blocked_mask = 0x1u;
    for (r = 0; r < 4; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == 1 && s_rng_calls == 1);
    }
    s_blocked_mask = 0x2u;
    for (r = 0; r < 4; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == 0 && s_rng_calls == 1);
    }

    g_Battle.party_count = 3;
    g_SaveData.party.formation = 6;
    s_blocked_mask = 0x2u;
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 0 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 2 && s_rng_calls == 1);

    g_Battle.party_count = 2;
    g_SaveData.party.formation = 0;
    s_blocked_mask = 0x0u;
    for (r = 0; r < 16; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == (r < 9 ? 0 : 1));
        assert(s_rng_calls == 1);
    }

    g_Battle.party_count = 3;
    g_SaveData.party.formation = 1;
    s_blocked_mask = 0x0u;
    for (r = 0; r < 16; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == (r < 10 ? 0 : (r < 13 ? 1 : 2)));
        assert(s_rng_calls == 1);
    }

    s_blocked_mask = 0x2u;
    for (r = 0; r < 13; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == (r < 10 ? 0 : 2));
        assert(s_rng_calls == 1);
    }
    return 0;
}
"""


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host GCC")
def test_battle_pick_formation_target_bounds(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    _run_c_probe(
        tmp_path,
        "formation-target",
        _FORMATION_TARGET_HARNESS,
        host_psyq_headers,
        extra_flags=["-fsanitize=bounds", "-fno-sanitize-recover=bounds"],
    )


_RANDOM_TARGET_OV15 = """\
#include <assert.h>
#include "overlays/battle/battle/15/battle_15.h"
static ScratchPad scratch;
#undef g_ScratchPad
#define g_ScratchPad scratch
#include "overlays/battle/battle/15/battle_actions.c"

static unsigned int s_blocked_mask;
static int s_rng_calls;
static int s_rng_value;

int rand(void) {
    s_rng_calls++;
    return s_rng_value;
}

u8 Battle_SlotIsBlocked(u32 slot) {
    return (u8)((s_blocked_mask & (1u << slot)) != 0u);
}

BattleState g_Battle;
GameState g_Game;
volatile Ability g_Abilities[ABILITY_COUNT];
u16 D_800B50EC[2][7];
Weapon g_Weapons[WEAPON_COUNT];
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
EnemyBattler* g_BattleCurrentEnemy;
BattleEffect g_BattleEffects[BATTLE_EFFECT_COUNT];
Offset2S8 g_BattlePanelOffsets[COMBATANT_COUNT][BATTLE_SCROLL_DIR_COUNT];

u32 Battle_AllocEffect(BattleEffectMode mode, u32 type) {
    assert(mode == BATTLE_EFFECT_MODE_BATTLER && type == 3);
    return 0;
}

static void check_side_hits(void) {
    PartyMember* member = &g_Game.members[0];
    EnemyBattler* enemy = &g_BattleEnemyBattlers[0];

    /* A side-wide opening attack has no previous single target. */
    g_Battle.active_battler = enemy->slot = BATTLE_PARTY_CHARACTERS_COUNT;
    g_Battle.target_selector = BATTLE_TARGET_PARTY_SIDE;
    g_Battle.target_record = &member->u.turn;
    g_Game.current = member;
    SELF_SET(member);
    enemy->hit_sound_id = 4;
    Battle_StartHitEffect();
    assert(g_BattleEffects[0].detail.sound == 4);

    /* A previous selection must not override this defender's guard. */
    g_Battle.active_battler = 0;
    g_Battle.target_selector = BATTLE_TARGET_ENEMY_SIDE;
    g_Battle.active_turn = &member->u.turn;
    g_Battle.target_record = &enemy->turn;
    g_BattleCurrentEnemy = enemy;
    SELF_SET(enemy);
    enemy->turn.damage_flags.value = BATTLER_DAMAGE_DEFENDING;
    Battle_StartHitEffect();
    assert(g_BattleEffects[0].detail.sound == 7);
}

u32 Battle_TargetNext(u32 slot) { return slot; }
void Battle_PickTopLevelEnemy(void) {}
u32 Item_GetFlags(u32 cat, u32 id) { (void)cat; (void)id; return 0; }
void SND_SEPlay(u16 id) { (void)id; }

int main(void) {
    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == GAME_NONE && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~(1u << 3);
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == GAME_NONE && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~((1u << 4) | (1u << 6));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == 4 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == 6 && s_rng_calls == 1);

    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 1 && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~(1u << 1);
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 1 && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~((1u << 0) | (1u << 2));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 0 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 2 && s_rng_calls == 1);

    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomLivingSlot() == GAME_NONE && s_rng_calls == 0);
    assert(Battle_PickRandomEnemySlot() == GAME_NONE && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~((1u << 1) | (1u << 5));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomLivingSlot() == 1 && s_rng_calls == 1);
    s_rng_calls = 0;
    assert(Battle_PickRandomEnemySlot() == 5 && s_rng_calls == 1);
    check_side_hits();
    return 0;
}
"""

_RANDOM_TARGET_OV03 = """\
#include <assert.h>
#include "overlays/battle/battle/03/battle_commands.c"

static unsigned int s_blocked_mask;
static int s_rng_value;
static int s_effect_loads;
static int s_cancel_calls;
static u8 s_last_cancelled;

int rand(void) { return s_rng_value; }
u8 Battle_SlotIsBlocked(u32 slot) { return (u8)((s_blocked_mask & (1u << slot)) != 0u); }

BattleState g_Battle;
GameState g_Game;
EnemyBattler g_BattleEnemyBattlers[8];
volatile Ability g_Abilities[ABILITY_COUNT];
volatile u8 g_BattleRecallAbilities[32];
volatile u8 g_BattleMagicShuffleAbilities[32];
BattleAction s_action;
Offset2S8 g_BattlePanelOffsets[COMBATANT_COUNT][4];

void Battle_SetSlotPending(u32 slot) { g_Battle.pending_slot_flags |= (u16)(1u << slot); }
void Battle_ClearSlotPending(u32 slot) { g_Battle.pending_slot_flags &= (u16)~(1u << slot); }
void Battle_CancelTurn(u8 slot) { s_cancel_calls++; s_last_cancelled = slot; }
void Battle_LoadSelectionEffect(s32 id) { (void)id; s_effect_loads++; }

int main(void) {
    g_BattleActiveActor = &g_Game.members[0];
    g_Battle.action = &s_action;
    g_Battle.active_battler = 0;
    g_Battle.pending_slot_flags = 0;
    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.phase.mode = BATTLE_MODE_TURNS;
    g_Battle.phase.step = 1;
    g_Battle.phase.sub_step = 1;
    g_Battle.ui_step = 1;
    g_BattleRecallAbilities[0] = 5;
    g_Abilities[5].targeting_flags = ABILITY_TARGET_FLAG_SELECT | ABILITY_TARGET_FLAG_OPPONENT;
    s_blocked_mask = 0x7FFu;
    s_rng_value = 0;
    s_effect_loads = 0;
    s_cancel_calls = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == GAME_NONE);
    assert(s_effect_loads == 0 && s_cancel_calls == 1 && s_last_cancelled == 0);
    assert(g_Battle.pending_slot_flags == 0);
    assert(g_BattleActiveActor->header.mode == 2 && g_BattleActiveActor->header.step == 0);
    assert(g_Battle.phase.mode == BATTLE_MODE_TURNS && g_Battle.phase.step == 0 &&
           g_Battle.phase.sub_step == 0 && g_Battle.ui_step == 0);
    Battle_TurnAbilityLoad();
    assert(s_effect_loads == 0 && s_cancel_calls == 1 && g_Battle.ui_step == 0);

    g_BattleActiveActor = (PartyMember*)&g_BattleEnemyBattlers[0];
    g_Battle.active_battler = 3;
    g_Battle.pending_slot_flags = 0;
    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.phase.step = 1;
    g_Battle.phase.sub_step = 1;
    g_Battle.ui_step = 1;
    s_effect_loads = 0;
    s_cancel_calls = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == GAME_NONE);
    assert(s_effect_loads == 0 && s_cancel_calls == 1 && s_last_cancelled == 3);
    assert(g_Battle.pending_slot_flags == 0);
    assert(g_BattleActiveActor->header.mode == 1 && g_BattleActiveActor->header.step == 0);
    assert(g_Battle.phase.step == 0 && g_Battle.phase.sub_step == 0 && g_Battle.ui_step == 0);

    g_BattleActiveActor = &g_Game.members[0];
    g_Battle.active_battler = 0;
    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.ui_step = 1;
    g_Abilities[5].targeting_flags = ABILITY_TARGET_FLAG_ALL | ABILITY_TARGET_FLAG_OPPONENT;
    s_effect_loads = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == 0x40u);
    assert(s_effect_loads == 1 && g_Battle.ui_step == 2);

    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.ui_step = 1;
    g_Abilities[5].targeting_flags = ABILITY_TARGET_FLAG_ALL | ABILITY_TARGET_FLAG_BOTH_SIDES;
    s_effect_loads = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == 0xC0u);
    assert(s_effect_loads == 1 && g_Battle.ui_step == 2);
    return 0;
}
"""


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host GCC")
def test_battle_random_and_side_targets(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    hit_src = ["src/overlays/battle/battle/15/battle_hit_results.c"]
    flags = ["-fsanitize=bounds", "-fno-sanitize-recover=bounds"]
    _run_c_probe(
        tmp_path,
        "overlay15",
        _RANDOM_TARGET_OV15,
        host_psyq_headers,
        sources=hit_src,
        extra_flags=flags,
    )
    _run_c_probe(
        tmp_path,
        "overlay03",
        _RANDOM_TARGET_OV03,
        host_psyq_headers,
        sources=hit_src,
        extra_flags=flags,
    )


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host GCC")
def test_whelp_knockout_without_human_form(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    _run_c_probe(
        tmp_path,
        "whelp",
        """\
#include <assert.h>
#include "overlays/boss/boss001/13/boss001_13.c"

BattleState g_Battle;
GameState g_Game;
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];

int main(void) {
    g_Game.members[0].chr.hp = 1;
    Boss_RunBattleEvent(BOSS_EVENT_BATTLE_RESET);
    Boss_RunBattleEvent(BOSS_EVENT_TICK);
    assert(g_Game.members[0].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM);
    g_Game.members[0].chr.hp = 0;
    Boss_RunBattleEvent(BOSS_EVENT_TICK);
    assert(!(g_Game.members[0].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM));
    return 0;
}
""",
        host_psyq_headers,
    )


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host GCC")
def test_frost_breath_slots_and_battle_rng(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    _run_c_probe(
        tmp_path,
        "frost-breath",
        """\
#include <assert.h>
#include "overlays/bmagic/magic123/03/magic123_03.h"

#undef g_ScratchPad
static ScratchPad g_ScratchPad;
#include "overlays/bmagic/magic123/03/frost_breath.c"

BattleState g_Battle;
PartyMember* g_BattleEffectBattler;
static int calls, reserved;
void Battle_CenterCamera(void) {
    int i;
    for (i = 0; i < reserved; ++i) {
        BMAGIC_EFFECT_SLOTS[i].header.flags = BMAGIC_EFFECT_IN_USE;
    }
}
void Battle_ProjectRange(void) {}
void Battle_SetDragonBreathOffset(void) {}
void Battle_ApplyDamageFlags(u8 mask, u16 flags) {}
void SND_SEQueueSelection(s32 id) {}
s32 ratan2(s32 y, s32 x) { return 0; }
int rand(void) { ++calls; return 13; }

int main(void) {
    PartyMember mote = {0};
    int x;

    SELF_SET(&mote);
    g_BattleEffectBattler = &mote;
    for (reserved = 0; reserved <= BMAGIC_EFFECT_COUNT; reserved += BMAGIC_EFFECT_COUNT / 2) {
        BMagic_FrostBreathStart();
        assert(mote.param.timer == BMAGIC_EFFECT_COUNT - reserved);
    }

    for (x = -32; x <= SCREEN_WIDTH + 32; ++x) {
        int jitter;
        mote.screen_x.signed_value = x;
        calls = 0;
        jitter = BMagic_FrostBreathRingJitter(&mote);
        assert(jitter >= 0 && jitter <= 7);
        if (x > 0 && x < SCREEN_WIDTH) {
            assert(calls == 1 && jitter == 5);
        } else {
            assert(calls == 0);
        }
    }
    return 0;
}
""",
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=all"],
    )


_ROLLBACK_PROBE = r"""
#include "engine/slus/slus.h"

#undef g_ScratchPad
static ScratchPad g_ScratchPad;
SaveData g_SaveData;

#include "engine/party/item/item_add.c"
#include "engine/party/item/item_remove.c"
#include "engine/party/item/item_vital.c"

u8 Battle_RestoreItem(u32 counter_index, u32 packed_value);

static u8 ids[INV_SLOTS_PER_CATEGORY];
static u8 counts[INV_SLOTS_PER_CATEGORY];
u8* g_ItemCategoryIds[] = {[ITEM_CATEGORY_ARMOR] = ids};
u8* g_ItemCategoryCounts[] = {[ITEM_CATEGORY_ARMOR] = counts};

int main(void) {
    u32 robe = (ITEM_CATEGORY_ARMOR << 8) | ARMOR_ROBE_OF_WIND;

    if (Battle_RestoreItem(3, robe) || ids[3] != ARMOR_ROBE_OF_WIND || counts[3] != 1) return 1;
    if (Battle_RestoreItem(3, robe) || counts[3] != 2) return 2;
    counts[3] = ITEM_STACK_MAX;
    if (!Battle_RestoreItem(3, robe) || counts[3] != ITEM_STACK_MAX) return 3;
    ids[3] = counts[3] = 0;

    if (!Item_Add(ITEM_CATEGORY_ARMOR, ARMOR_ROBE_OF_WIND, 1, 0)) return 4;
    if (!Item_Remove(ITEM_CATEGORY_ARMOR, ARMOR_ROBE_OF_WIND, 1, 0)) return 5;
    if (!Item_Add(ITEM_CATEGORY_ARMOR, ARMOR_CLOTHING, 1, 0)) return 6;
    if (ids[0] != ARMOR_CLOTHING || counts[0] != 1) return 7;
    if (Battle_RestoreItem(0, robe)) return 8;
    if (!EXPECT_FIX) {
        if (ids[0] != ARMOR_ROBE_OF_WIND || counts[0] != 2 || counts[1]) return 9;
        return 0;
    }
    if (ids[0] != ARMOR_CLOTHING || counts[0] != 1) return 10;
    if (ids[1] != ARMOR_ROBE_OF_WIND || counts[1] != 1) return 11;

    counts[0] = ITEM_STACK_MAX;
    if (Battle_RestoreItem(0, robe) || counts[1] != 2 || counts[2]) return 12;
    if (ids[0] != ARMOR_CLOTHING || counts[0] != ITEM_STACK_MAX) return 13;
    counts[1] = ITEM_STACK_MAX;
    if (!Battle_RestoreItem(0, robe) || counts[1] != ITEM_STACK_MAX || counts[2]) return 14;
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not _has_tool("gcc"),
    reason="requires GCC and ELF section GC",
)
@pytest.mark.parametrize("enabled", [False, True])
def test_battle_item_rollback(
    tmp_path: Path, host_psyq_headers: Path, enabled: bool
) -> None:
    hook = ["-DHOOK_FIX(id)=1"] if enabled else []
    _run_c_probe(
        tmp_path,
        "rollback",
        _ROLLBACK_PROBE,
        host_psyq_headers,
        sources=["src/overlays/battle/battle/03/battle_result.c"],
        extra_flags=["-Werror", *hook, f"-DEXPECT_FIX={int(enabled)}"],
        std="gnu90",
        stdin=True,
    )


_SELECTION_PROBE = """\
#include "game.h"
#undef g_ScratchPad
static ScratchPad g_ScratchPad;
#include "overlays/battle/battle/15/battle_action_effect.c"

GameState g_Game;
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
PartyMember* g_BattleEffectBattler;
static u8 s_prim_buf[4096];
u8* g_GfxPrimCursor = s_prim_buf;
void Effect_Reset(void) {}
void SetDrawMode(DR_MODE* p, int a, int b, int c, RECT* r) {}
void SetPolyFT4(POLY_FT4* p) {}
void SetTile1(TILE_1* p) {}
int32_t RotTransPers(SVECTOR* v0, int32_t* sxy, int32_t* p, int32_t* flag) { return 0; }
int GetGraphType(void) { return 0; }
u16 GetClut(int x, int y) { return 0; }
void Battle_CommandGridIconStart(void) {}
void Battle_EndEffect_800ADF9C(void) {}
u16 GetTPage(int a, int b, int c, int d) { return 0; }
void GFX_AddPrim(u32 layer, u32 size) {}

static int check(Callback run, int x) {
    PartyMember work = {0};
    SELF_SET(&work);
    work.arg.count = 1;
    run();
    if (work.header.mode != 1 || work.pos.x.fixed != x) return 1;
    work.arg.count = 11;
    run();
    if (work.header.mode != 2) return 2;
    work.arg.count = 15;
    run();
    if (work.header.mode != 3) return 3;
    work.arg.count = 27;
    g_BattleEffectBattler->param.timer = 1;
    run();
    return g_BattleEffectBattler->param.timer != 0 ? 4 : 0;
}

int main(void) {
    PartyMember source = {0};
    g_BattleEffectBattler = &source;
    source.pos.x.fixed = 123;
    g_Game.members[0].pos.x.fixed = 456;
    return check(Battle_UpdateStatPopup, 123) | (check(Battle_UpdateSlotStatPopup, 456) << 4);
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not _has_tool("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_selection_effect_modes(tmp_path: Path, host_psyq_headers: Path) -> None:
    _run_c_probe(
        tmp_path,
        "selection",
        _SELECTION_PROBE,
        host_psyq_headers,
        sources=[_BATTLE15 / "battle_effect_dispatch.c"],
        extra_flags=["-Werror"],
        std="gnu90",
        stdin=True,
    )


_STAT_PROBE = """\
#include "overlays/battle/battle/15/battle_15.h"

GameState g_Game;
BattleState g_Battle;
SaveData g_SaveData;
Stats g_BattleCalcStats[2];
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
const u8 g_CharSlot[12];

u8 Battle_SlotIsBlocked(u32 slot) { return slot == 1; }
s16 Battle_CalcDamage(u8 slot, u8 target, u16 element) {
    return g_BattleCalcStats[1].power;
}

int main(void) {
    BattleTurn turn = {0};
    Stats* stats = &g_Game.members[0].chr.base;
    Stats* target = &g_BattleCalcStats[1];
    stats->power = 100;
    stats->defense = 96;
    g_SaveData.party.formation = PARTY_FORMATION_ATTACK;
    Battle_ApplyFormationStats();
    if (stats->power != 150 || stats->defense != 72) return 1;

    g_Battle.party_count = 2;
    stats->agility = 120;
    g_SaveData.party.formation = PARTY_FORMATION_DEFENSE;
    Battle_ApplyFormationStats();
    if (stats->agility != 90) return 2;
    g_SaveData.party.formation = PARTY_FORMATION_CHAIN;
    Battle_ApplyFormationStats();
    if (stats->defense != 36) return 3;

    stats->intelligence = 64;
    g_Game.members[1].chr.base.intelligence = 80;
    g_Game.members[2].chr.base.intelligence = 88;
    g_SaveData.party.formation = PARTY_FORMATION_MAGIC;
    Battle_ApplyFormationStats();
    if (stats->intelligence != 48 || g_Game.members[1].chr.base.intelligence != 60 ||
        g_Game.members[2].chr.base.intelligence != 132) return 4;

    g_Battle.target_record = &turn;
    g_SaveData.characters[0].base.power = 12;
    target->power = 99;
    target->defense = 40;
    target->agility = 18;
    Battle_CastCharge();
    if (turn.hp_change != 52 || target->accuracy != 39) return 5;
    target->agility = 180;
    Battle_CastFlyingKick();
    if (turn.hp_change != 192 || target->accuracy != 100) return 6;
    if (target->defense != 40 || target->agility != 180) return 7;

    Char_AddStat(&stats->power, 0x8001);
    if (stats->power != 0) return 8;
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not _has_tool("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_native_stat_calls(tmp_path: Path, host_psyq_headers: Path) -> None:
    _run_c_probe(
        tmp_path,
        "stats",
        _STAT_PROBE,
        host_psyq_headers,
        sources=[
            _BATTLE15 / "battle_hit_results.c",
            _BATTLE15 / "battle_item_effects.c",
            "src/engine/party/character/char_modifiers.c",
        ],
        extra_flags=["-Werror"],
        std="gnu90",
        stdin=True,
    )


_ITEM_VITAL_PROBE = r"""
#include "engine/slus/slus.h"

#undef g_ScratchPad
static ScratchPad g_ScratchPad;
SaveData g_SaveData;

#include "engine/party/item/item_add.c"
#include "engine/party/item/item_count.c"
#include "engine/party/item/item_remove.c"
#include "engine/party/item/item_vital.c"

u8* g_ItemCategoryIds[ITEM_CATEGORY_COUNT] = {
    g_SaveData.inventory_ids[0],
    g_SaveData.inventory_ids[1],
    g_SaveData.inventory_ids[2],
    g_SaveData.inventory_ids[3],
    g_SaveData.vital_item_ids,
};
u8* g_ItemCategoryCounts[ITEM_CATEGORY_COUNT] = {
    g_SaveData.inventory_counts[0],
    g_SaveData.inventory_counts[1],
    g_SaveData.inventory_counts[2],
    g_SaveData.inventory_counts[3],
    NULL,
};

int main(void) {
    u32 i;

    g_SaveData.ability_stock[0] = 0xAA;
    g_SaveData.ability_stock[1] = 0xBB;
    g_SaveData.ability_stock[2] = 0xCC;
    g_SaveData.ability_stock[3] = 0xDD;

    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0) != 0) return 1;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_NOTHING, 0) != 0) return 2;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1) != 0) return 3;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0) != 0) return 4;

    if (!Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0)) return 5;
    if (g_ScratchPad.cells.bytes[0] != 1) return 6;
    if (!Item_VitalHas(VITAL_ITEM_WALLET)) return 7;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0) != 1) return 8;
    if (Item_CountHeld(ITEM_CATEGORY_VITAL) != 1) return 9;

    if (!Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0)) return 10;
    if (g_ScratchPad.cells.bytes[0] != 0) return 11;
    if (Item_CountHeld(ITEM_CATEGORY_VITAL) != 1) return 12;

    if (Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_NOTHING, 1, 0)) return 13;
    if (Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_FLIER, 0, 0)) return 14;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_NOTHING, 1, 0) != 0) return 15;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0, 0) != 0) return 16;

    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0) != 1) return 17;
    if (Item_VitalHas(VITAL_ITEM_WALLET)) return 18;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0) != 0) return 19;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0) != 0) return 20;

    for (i = 0; i < INV_VITAL_ITEM_SLOTS; i++) {
        if (!Item_Add(ITEM_CATEGORY_VITAL, (u8)(i + 1), 1, 0)) return 21;
    }
    if (Item_Add(ITEM_CATEGORY_VITAL, (u8)(INV_VITAL_ITEM_SLOTS + 1), 1, 0)) return 22;
    if (g_SaveData.ability_stock[0] != 0xAA || g_SaveData.ability_stock[1] != 0xBB ||
        g_SaveData.ability_stock[2] != 0xCC || g_SaveData.ability_stock[3] != 0xDD) {
        return 23;
    }

    g_ItemCategoryCounts[ITEM_CATEGORY_ACCESSORY] = NULL;
    if (Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_TITAN_BELT, 1, 0)) return 24;
    if (Item_Remove(ITEM_CATEGORY_ACCESSORY, ACCESSORY_TITAN_BELT, 1, 0) != 0) return 25;
    if (Item_Count(ITEM_CATEGORY_ACCESSORY, ACCESSORY_TITAN_BELT, 0) != 0) return 26;

    if (!Item_Add(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 3, 0)) return 27;
    if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 0) != 3) return 28;
    if (!Item_Add(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 2, 0)) return 29;
    if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 0) != 5) return 30;
    if (Item_Remove(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 5, 0) != 1) return 31;
    if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 0) != 0) return 32;

    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not _has_tool("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_item_vital_null_counts_never_crashes(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    _run_c_probe(
        tmp_path,
        "item_vital",
        _ITEM_VITAL_PROBE,
        host_psyq_headers,
        extra_flags=["-Werror"],
        std="gnu90",
        stdin=True,
    )


_SAVE_HEADER_PROBE = r"""
#include <string.h>
#include "overlays/menu/start/09/start_09.h"

static SaveHeader header;
#undef g_SaveHeader
#define g_SaveHeader header

TimIcon asset_save_icons[SAVE_ICON_COUNT];

#include "overlays/menu/start/09/save_card.c"

int main(void) {
    char title[SAVE_TITLE_SIZE + 1];
    unsigned i;

    memset(title, 'A', SAVE_TITLE_SIZE);
    title[SAVE_TITLE_SIZE - 1] = 'Z';
    title[SAVE_TITLE_SIZE] = 0;
    memset(&header, 0x55, sizeof(header));
    SAVE_BuildFileHeader(1, 0x13, title);
    if (sizeof(header.title) != 64 || memcmp(header.title, title, 64)) return 1;
    for (i = 0; i < SAVE_RESERVE_SIZE; ++i) {
        if (header.reserve[i] != 0) return 2;
    }

    SAVE_BuildFileHeader(1, 0x13, "Ryu");
    if (memcmp(header.title, "Ryu", 3)) return 3;
    for (i = 3; i < SAVE_TITLE_SIZE; ++i) {
        if (header.title[i] != 0) return 4;
    }
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not _has_tool("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_native_save_header(tmp_path: Path, host_psyq_headers: Path) -> None:
    sdk = tmp_path / "psyq"
    shutil.copytree(host_psyq_headers, sdk)
    for name in ("memory.h", "string.h", "strings.h"):
        (sdk / name).unlink()
    _run_c_probe(
        tmp_path,
        "save-header",
        _SAVE_HEADER_PROBE,
        sdk,
        extra_flags=["-O2", "-D_FORTIFY_SOURCE=2", "-Werror"],
        std="gnu90",
        stdin=True,
    )


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host gcc")
def test_each_absolute_macro_goes_through_the_hook(tmp_path: Path) -> None:
    unit = tmp_path / "seam.c"
    unit.write_text(
        '#include "platform/mem.h"\n#include "platform/psx/hw.h"\n'
        "u32 mem(void) { return MEM(u32, 0x800E4000u); }\n"
        "u8* ptr(void) { return MEM_PTR(u8, 0x800E4000u); }\n"
        "u8* kernel(void) { return KERNEL_RAM(0u); }\n"
        "u32 sp(void) { return SP_REF(u32, 0x20u) + *SP_PTR(u32, 0x24u); }\n"
        "u32 hw(void) { return HW_REF(u32, 0x1F801070u); }\n"
    )
    out = subprocess.run(
        [*_MEM_FLAGS, "-DPSX_ADDR(a)=(test_translate(a))", "-E", "-P", str(unit)],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    body = {
        m.group(1): m.group(2)
        for m in re.finditer(
            r"\b(\w+)\(\w*(?:\s*\*?\s*\w+)?\)\s*\{(.*?)\}",
            out[out.index("u32 mem") :],
            re.S,
        )
    }
    for name in ("mem", "ptr", "kernel", "sp", "hw"):
        assert "test_translate(" in body[name], name
    assert not _LITERAL_CAST.search(out)


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host gcc")
def test_native_panel_depth_uses_the_row_even_with_psx_stride(tmp_path: Path) -> None:
    unit = tmp_path / "panel.c"
    unit.write_text(
        '#include "engine/slus/slus.h"\n'
        "s32 read_depth(s32 i) { return PanelSort_GetDepth(i); }\n"
        "void write_depth(s32 i, s32 depth) { PanelSort_SetDepth(i, depth); }\n"
    )
    assembly = subprocess.run(
        [*_MEM_FLAGS, "-S", str(unit), "-o", "-"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    assert "g_PanelSortItems" in assembly
    assert "g_PanelSortDepths" not in assembly


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_native_call_types(host_psyq_headers: Path) -> None:
    flags = [
        str(host_psyq_headers) if f == str(HOST_PSYQ_DIR) else f for f in FLAGS_C64
    ]
    sources = [
        "src/engine/actor/task/actor_screen_sprite.c",
        "src/engine/actor/task/actor_turn_random.c",
        "src/engine/area/map/area_scroll_route.c",
        "src/engine/state/mode/game_action_requests.c",
        "src/engine/ui/message/ui_message_rows.c",
        "src/overlays/area/area052/13/area052_13.c",
        "src/overlays/area/area067/14/area067_14.c",
        "src/overlays/area/area086/13/area086_13.c",
        "src/overlays/area/area108/14/area108_14.c",
        "src/overlays/area/area148/13/area148_13.c",
        "src/overlays/area/area150/13/area150_13.c",
        "src/overlays/area/area170/13/area170_13.c",
        "src/overlays/area/area172/13/area172_13.c",
        "src/overlays/area/area193/13/area193_13.c",
        "src/overlays/battle/battle/15/battle_action_effect.c",
        "src/overlays/boss/boss028/16/boss028_16.c",
        "src/overlays/menu/start/08/menu_start.c",
        "src/overlays/scenario/scena08/00/scene_frame.c",
    ]
    result = subprocess.run(
        [*flags, "-Wcast-function-type", "-Werror", *sources],
        cwd=ROOT,
        text=True,
        capture_output=True,
        check=False,
    )
    assert result.returncode == 0, result.stderr

    if _has_tool("clang"):
        strict_sources = [
            "src/engine/actor/ops/script_ops_flow.c",
            "src/engine/area/action/area_action_run.c",
            "src/engine/state/mode/game_fade.c",
            "src/overlays/area/area095/13/area095_13.c",
            "src/overlays/area/area096/13/area096_13.c",
            "src/overlays/area/area104/14/area_load.c",
            "src/overlays/area/area121/14/area_load.c",
            "src/overlays/bmagic/magic116/03/utmost_attack.c",
            "src/overlays/bmagic/magic150/03/eye_beam.c",
            "src/overlays/scenario/scena00/00/scenario_triggers.c",
            "src/overlays/scenario/scena01/00/scene_frame.c",
            "src/overlays/scenario/scena02/00/scene_frame.c",
            "src/overlays/scenario/scena03/00/scene_frame_handlers.c",
            "src/overlays/scenario/scena04/00/scene_frame.c",
            "src/overlays/scenario/scena05/00/contest_outer.c",
            "src/overlays/scenario/scena06/00/rhapala_dock.c",
            "src/overlays/scenario/scena07/00/scene_frame.c",
            "src/overlays/scenario/scena09/00/scene_frame.c",
            "src/overlays/scenario/scena10/00/scena10_00.c",
            "src/overlays/scenario/scena11/00/scene_frame.c",
            "src/overlays/scenario/scena12/00/scene_actor_mode_handlers.c",
            "src/overlays/scenario/scena13/00/scene_frame.c",
            "src/overlays/scenario/scena14/00/scene_frame.c",
            "src/overlays/scenario/scena15/00/scene_frame_handlers.c",
            "src/overlays/scenario/scena16/00/scene_setup.c",
            "src/overlays/scenario/scena17/00/overlay_data_2.c",
            "src/overlays/scenario/scena18/00/scena18_00.c",
            "src/overlays/scenario/scena19/00/scena19_00.c",
        ]
        clang_base = [
            "clang",
            "-fsyntax-only",
            "-std=gnu90",
            "-DTARGET_PSX=0",
            "-DLANGUAGE_C",
            "-D_LANGUAGE_C",
            "-funsigned-char",
            "-Isrc",
            "-Iinclude",
            "-isystem",
            str(host_psyq_headers),
            "-Wcast-function-type",
            "-Wcast-function-type-strict",
        ]
        for src in strict_sources:
            unit_dir = str((ROOT / src).parent)
            res = subprocess.run(
                [*clang_base, f"-I{unit_dir}", src],
                cwd=ROOT,
                text=True,
                capture_output=True,
                check=False,
            )
            assert res.returncode == 0, f"{src}:\n{res.stderr}"
            bad = [
                line
                for line in res.stderr.splitlines()
                if "cast-function-type" in line
                and "include/area/map.h:" not in line
                and "to 's8 (*)(void)'" not in line
                and "from 's32 (*)(void)' (aka 'int (*)(void)') to 'void (*)(void)'"
                not in line
                and "FallingSpark *" not in line
                and not (
                    "scena07/00/scene_frame.c:" in line
                    and "from 'void (*)(Actor *)'" in line
                )
            ]
            assert not bad, f"{src}:\n" + "\n".join(bad)


def test_direct_address_calls_match_target_wasm_abi() -> None:
    """Every direct cross-overlay func_XXXXXXXX call must match its target overlay's wasm32 ABI."""
    from harness import cparse

    def _abi(ty: str) -> str:
        t = " ".join(ty.replace("const", "").replace("volatile", "").split())
        if not t or t == "void":
            return "void"
        if "*" in t:
            return "i32"
        if t in ("u64", "s64"):
            return "i64"
        return "i32"

    def _wsig(ret: str, params: list[str]) -> tuple[str, tuple[str, ...]]:
        return (_abi(ret), tuple(_abi(p) for p in params if p and p != "void"))

    sym_by_addr: dict[str, list[tuple[str, str]]] = {}
    for toml_path in sorted((ROOT / "config/symbols").glob("*.toml")):
        img = toml_path.stem.replace("+", "/")
        txt = toml_path.read_text(errors="replace")
        for m in re.finditer(
            r'^(\w+)\s*=\s*\{[^}]*addr\s*=\s*0x([0-9A-Fa-f]+)[^}]*type\s*=\s*"func"',
            txt,
            re.M,
        ):
            sym_by_addr.setdefault(m.group(2).upper(), []).append((img, m.group(1)))

    def _img_src_dir(img: str) -> Path | None:
        parts = img.split("/")
        if img in ("emi/etc/game/00", "exe/slus_004_22"):
            return ROOT / "src/engine"
        if len(parts) == 4 and parts[0] == "emi":
            cat, name, seg = parts[1], parts[2], parts[3]
            if cat.startswith("world"):
                return ROOT / "src/overlays/area" / name / seg
            if cat == "etc":
                for sub in ("menu", "commu"):
                    cand = ROOT / "src/overlays" / sub / name / seg
                    if cand.is_dir():
                        return cand
                return ROOT / "src/overlays" / name / seg
            return ROOT / "src/overlays" / cat / name / seg
        return None

    tree_cache: dict[str, cparse.Tree] = {}

    def _target_sig(img: str, sym: str) -> tuple[str, list[str]] | None:
        d = _img_src_dir(img)
        if d is None or not d.is_dir():
            return None
        key = str(d)
        if key not in tree_cache:
            texts = {str(p): p.read_text(errors="replace") for p in d.rglob("*.c")}
            for f in list(texts):
                for inc in re.findall(r'#include\s+"([^"]+\.inc\.c)"', texts[f]):
                    for base in (Path(f).parent, ROOT / "src", ROOT / "include"):
                        c = base / inc
                        if c.is_file():
                            texts[str(c)] = c.read_text(errors="replace")
                            break
            tree_cache[key] = cparse.Tree(texts)
        defs = [x for x in tree_cache[key].decls.get(sym, ()) if x.kind == "def"]
        if not defs:
            return None
        return (defs[0].ret, [t for t, _ in defs[0].params])

    map_h = (ROOT / "include/area/map.h").read_text()
    area_ids = {k: int(v) for k, v in re.findall(r"(AREA_ID_\w+)\s*=\s*(\d+)", map_h)}
    game_h = (ROOT / "src/engine/game/00/game_00.h").read_text()
    game_decls: dict[str, tuple[str, list[str]]] = {}
    for m in re.finditer(
        r"^\s*([A-Za-z_][\w\s*]*?)\b(func_[0-9A-F]{8})\s*\(([^;]*)\)\s*;", game_h, re.M
    ):
        ret = " ".join(m.group(1).split())
        rp = m.group(3).strip()
        ps = [] if rp in ("", "void") else [p.strip() for p in rp.split(",")]
        pt = [
            " ".join(p.split()[:-1])
            if len(p.split()) > 1 and not p.split()[-1].endswith("*")
            else p
            for p in ps
        ]
        game_decls[m.group(2)] = (ret, pt)

    failures: list[str] = []

    for rel in (
        "src/engine/area/map/area_run_cell_hook.c",
        "src/engine/state/scene/scene_return_point.c",
        "src/engine/actor/task/actor_toss.c",
    ):
        cur_areas: list[tuple[str, int]] = []
        for line in (ROOT / rel).read_text().splitlines():
            cm = re.search(r"case\s+(AREA_ID_\w+|0x[0-9A-Fa-f]+|\d+)\s*:", line)
            if cm:
                tok = cm.group(1)
                aid = area_ids[tok] if tok.startswith("AREA_ID_") else int(tok, 0)
                cur_areas.append((tok, aid))
                continue
            em = re.search(r"area_id\)\s*==\s*(AREA_ID_\w+)", line)
            if em:
                cur_areas = [(em.group(1), area_ids[em.group(1)])]
                continue
            fm = re.search(r"\b(func_([0-9A-F]{8}))\s*\(", line)
            if fm and cur_areas:
                fn, addr = fm.group(1), fm.group(2)
                decl = game_decls.get(fn)
                assert decl is not None, f"{rel}: missing game_00.h decl for {fn}"
                cws = _wsig(*decl)
                for tok, aid in cur_areas:
                    for img, sym in sym_by_addr.get(addr, ()):
                        if f"/area{aid:03d}/" not in img:
                            continue
                        tsig = _target_sig(img, sym)
                        if tsig is not None and _wsig(*tsig) != cws:
                            failures.append(
                                f"{rel} ({tok}): {fn} {decl} != {img}:{sym} {tsig}"
                            )
                cur_areas = []

    fixed_checks = [
        ("src/engine/game/00/game_00.h", "func_801D0C18", "emi/etc/sisyou/00"),
        (
            "src/overlays/bmagic/magic116/03/magic116_03.h",
            "func_801AFE18",
            "emi/etc/game/00",
        ),
        (
            "src/overlays/bmagic/magic150/03/magic150_03.h",
            "func_801AFE18",
            "emi/etc/game/00",
        ),
        ("src/shared/etc.h", "func_801D0D80", "emi/etc/shisu/00"),
        ("src/engine/game/00/game_00.h", "func_801D7AD0", "emi/etc/bate/00"),
        ("src/engine/game/00/game_00.h", "func_801D5634", "emi/etc/bate/00"),
        ("src/engine/game/00/game_00.h", "func_801D50E8", "emi/etc/bate/00"),
    ]
    for hdr, fn, target_img in fixed_checks:
        addr = fn[5:]
        m = re.search(
            rf"^\s*([A-Za-z_][\w\s*]*?)\b{fn}\s*\(([^;]*)\)\s*;",
            (ROOT / hdr).read_text(),
            re.M,
        )
        assert m is not None, f"{hdr}: missing decl for {fn}"
        ret = " ".join(m.group(1).split())
        rp = m.group(2).strip()
        ps = [] if rp in ("", "void") else [p.strip() for p in rp.split(",")]
        pt = [
            " ".join(p.split()[:-1])
            if len(p.split()) > 1 and not p.split()[-1].endswith("*")
            else p
            for p in ps
        ]
        cws = _wsig(ret, pt)
        for img, sym in sym_by_addr.get(addr, ()):
            if img != target_img:
                continue
            tsig = _target_sig(img, sym)
            if tsig is not None and _wsig(*tsig) != cws:
                failures.append(f"{hdr}: {fn} {ret}({pt}) != {img}:{sym} {tsig}")

    assert not failures, "\n".join(failures)


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_only_native_builds_can_select_an_sdk_header(tmp_path: Path) -> None:
    (tmp_path / "selected.h").write_text(
        '#include "platform/native/sdk.h"\nextern u8 selected_status;\n'
    )
    flags = [f"-I{tmp_path}", '-DPLATFORM_SDK_HEADER="selected.h"']
    code = (
        '#include "platform/platform.h"\nu8 status(void) { return selected_status; }\n'
    )
    native = _compile_syntax("gcc", "c11", code, extra=flags, tmp_path=tmp_path)
    assert native.returncode == 0, native.stderr
    exact = _compile_syntax(
        "gcc", "c11", code, extra=[*flags, "-DMATCHING=1"], tmp_path=tmp_path
    )
    assert exact.returncode != 0
    assert "cannot replace the PS1 SDK" in exact.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_c11_stdbool_before_types(tmp_path: Path) -> None:
    code = """
    #include <stdbool.h>
    #include "types.h"
    _Static_assert(sizeof(bool) == sizeof(_Bool), "bool width matches _Bool");
    bool check(void) { return true && !false; }
    """
    proc = _compile_syntax("gcc", "c11", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_c11_stdbool_after_types_keeps_bool_size(tmp_path: Path) -> None:
    code = """
    #include "types.h"
    enum { BOOL_SIZE_BEFORE = sizeof(bool) };
    #include <stdbool.h>
    enum { BOOL_SIZE_AFTER = sizeof(bool) };
    _Static_assert(BOOL_SIZE_BEFORE == BOOL_SIZE_AFTER, "sizeof(bool) must not flip mid-TU");
    """
    proc = _compile_syntax("gcc", "c11", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_c23_types(tmp_path: Path) -> None:
    probe = _compile_syntax("gcc", "c23", "int x;\n", tmp_path=tmp_path)
    if probe.returncode != 0:
        pytest.skip("host gcc does not support -std=c23")
    code = """
    #include "types.h"
    static_assert(sizeof(s32) == 4);
    static_assert(sizeof(uptr) == sizeof(void*));
    bool check(void) { return true && !false; }
    """
    proc = _compile_syntax("gcc", "c23", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("g++"), reason="g++ not installed")
def test_cpp20_types(tmp_path: Path) -> None:
    code = """
    #include "types.h"
    static_assert(sizeof(s32) == 4);
    static_assert(sizeof(uptr) == sizeof(void*));
    bool check() { return true && !false; }
    """
    proc = _compile_syntax("g++", "c++20", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_decomp_types_header_with_common_h(tmp_path: Path) -> None:
    override = tmp_path / "custom_types.h"
    override.write_text(
        """
        #include <stdint.h>
        #define CUSTOM_TYPES_USED 1
        typedef int8_t s8;
        typedef int16_t s16;
        typedef int32_t s32;
        typedef int64_t s64;
        typedef uint8_t u8;
        typedef uint16_t u16;
        typedef uint32_t u32;
        typedef uint64_t u64;
        typedef intptr_t sptr;
        typedef uintptr_t uptr;
        """,
        encoding="utf-8",
    )
    code = """
    #include "common.h"
    #ifndef CUSTOM_TYPES_USED
    #error "DECOMP_TYPES_HEADER was not included by common.h -> types.h"
    #endif
    _Static_assert(sizeof(s32) == 4, "s32 width");
    """
    proc = _compile_syntax(
        "gcc",
        "c11",
        code,
        extra=[f"-I{tmp_path}", '-DDECOMP_TYPES_HEADER="custom_types.h"'],
        tmp_path=tmp_path,
    )
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_decomp_custom_types_and_assert_overrides(tmp_path: Path) -> None:
    prelude = tmp_path / "prelude.h"
    prelude.write_text(
        """
        #include <stdint.h>
        #define DECOMP_CUSTOM_TYPES 1
        #define ASSERT_SIZE(t, n) typedef char custom_size_##t[1]
        #define ASSERT_OFFSET(t, m, n) typedef char custom_off_##t##_##m[1]
        typedef int8_t s8;
        typedef int16_t s16;
        typedef int32_t s32;
        typedef int64_t s64;
        typedef uint8_t u8;
        typedef uint16_t u16;
        typedef uint32_t u32;
        typedef uint64_t u64;
        typedef intptr_t sptr;
        typedef uintptr_t uptr;
        """,
        encoding="utf-8",
    )
    code = """
    #include "types.h"
    typedef struct { s32 a; } Sample;
    ASSERT_SIZE(Sample, 999);
    ASSERT_OFFSET(Sample, a, 999);
    """
    proc = _compile_syntax(
        "gcc", "c11", code, extra=["-include", str(prelude)], tmp_path=tmp_path
    )
    assert proc.returncode == 0, proc.stderr

    bad_prelude = tmp_path / "bad_prelude.h"
    bad_prelude.write_text(
        prelude.read_text(encoding="utf-8").replace(
            "typedef int32_t s32;", "typedef int16_t s32;"
        ),
        encoding="utf-8",
    )
    bad = _compile_syntax(
        "gcc",
        "c11",
        '#include "types.h"\n',
        extra=["-include", str(bad_prelude)],
        tmp_path=tmp_path,
    )
    assert bad.returncode != 0


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_platform_config_decouples_target_psx_and_matching(tmp_path: Path) -> None:
    code = """
    #include "platform/config.h"
    #include "platform/attributes.h"
    #include "platform/assert.h"
    DECOMP_STATIC_ASSERT(psx_on, TARGET_PSX == 1);
    DECOMP_STATIC_ASSERT(matching_off, MATCHING == 0);
    DECOMP_STATIC_ASSERT(use_asm_off, USE_ASM == 0);
    #ifndef AVOID_UB
    #error "AVOID_UB must default on for nonmatching PS1 builds"
    #endif
    ALIGN(4) static int aligned_word UNUSED;
    NOINLINE static int noinline_fn(void) { return 0; }
    """
    proc = _compile_syntax(
        "gcc",
        "c11",
        code,
        extra=["-UTARGET_PSX", "-DTARGET_PSX=1", "-DNON_MATCHING=1"],
        tmp_path=tmp_path,
    )
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("clang"), reason="clang not installed")
@pytest.mark.parametrize("target", ["x86_64-linux-gnu", "powerpc64-linux-gnu"])
def test_scalar_parts_follow_byte_order_and_keep_storage_offsets(target: str) -> None:
    code = """
    #include "common/util.h"
    int check(void) {
        u32 value = 0x11223344;
        u64 wide = 0x1122334455667788ULL;
        struct { u16 first, second; } row = { 1, 2 };
        if (LOBU(value) != 0x44 || LOHU(value) != 0x3344 || HIH(value) != 0x1122)
            return 0;
        LOBU(value) = 0x55;
        if (value != 0x11223355 || LOWU(wide) != 0x55667788)
            return 0;
        LOHU(value) = 0x5566;
        HIH(value) = 0x3344;
        LOWU(wide) = 0x22334455;
        LOHU(row) = 3;
        return value == 0x33445566 && wide == 0x1122334422334455ULL
            && row.first == 3 && HIH(row) == 2;
    }
    """
    ir = subprocess.run(
        [
            "clang",
            f"--target={target}",
            "-std=gnu90",
            "-ffreestanding",
            f"-I{INCLUDE}",
            "-isystem",
            str(INCLUDE / "platform/psx/psyq"),
            "-O2",
            "-S",
            "-emit-llvm",
            "-xc",
            "-",
            "-o",
            "-",
        ],
        input=code,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    assert "ret i32 1" in ir, ir


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_bit_array_uses_unsigned_masks_and_keeps_partial_words(tmp_path: Path) -> None:
    code = """
    #include "common/util.h"
    _Static_assert(BIT_ARRAY_WORDS(32) == 1, "full word");
    _Static_assert(BIT_ARRAY_WORDS(33) == 2, "partial word");
    _Static_assert(BIT_ARRAY_MASK(31) == 0x80000000u, "high bit");
    _Static_assert(BIT_ARRAY_MASK(32) == 1u, "next word");
    """
    proc = _compile_syntax(
        "gcc", "c11", code, extra=["-Werror=shift-overflow=2"], tmp_path=tmp_path
    )
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="no host GCC")
def test_le_seams_handle_unaligned_and_bounds(
    tmp_path: Path, host_psyq_headers: Path
) -> None:
    source = """\
#include <assert.h>
#include "common/util.h"
#include "platform/port.h"

int main(void) {
    u8 raw[16];
    u8 table[16];
    u8* p;
    s32 min_s32;
    u32 shift;
    int i;

    for (i = 0; i < 16; i++) {
        raw[i] = 0;
        table[i] = 0;
    }
    p = raw + 1;
    Port_WriteLE16(p, 0xFEDC);
    assert(raw[1] == 0xDC && raw[2] == 0xFE);
    assert(Port_ReadLE16(p) == 0xFEDC);
    assert(Port_ReadS16(p) == (s16)0xFEDC);
    Port_WriteLE32(p + 2, -0x1234567);
    assert(Port_ReadLE32(p + 2) == (u32)-0x1234567);
    assert(Port_ReadS32(p + 2) == -0x1234567);

    Port_WriteLE16(table + 8, 0xBEEF);
    assert(Port_ReadIndexedU16(table, 3u, 2u, 4u) == 0xBEEF);
    assert(Port_ReadIndexedU16(table, 3u, 3u, 4u) == 0u);
    assert(Port_ReadIndexedU16(NULL, 3u, 0u, 4u) == 0u);

    assert(ReadU8(table + 8, 2u, 0u, 0xAAu) == 0xEFu);
    assert(ReadU8(table + 8, 2u, 2u, 0xAAu) == 0xAAu);
    assert(ReadU8(NULL, 2u, 0u, 0x55u) == 0x55u);

    min_s32 = (s32)0x80000000u;
    shift = 31u;
    assert(BIT(shift) == min_s32);
    shift = 35u;
    assert(BIT(shift) == 8);
    assert(Shl32(-5, 3u) == -40);
    assert(Shl32(-1, 31u) == min_s32);
    return 0;
}
"""
    _run_c_probe(
        tmp_path,
        "le-seams-bounds",
        source,
        host_psyq_headers,
        extra_flags=["-fsanitize=undefined", "-fno-sanitize-recover=undefined"],
    )


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_host_text_format_accepts_standard_c_variadic_calls(tmp_path: Path) -> None:
    code = """
    #include "platform/runtime.h"
    void format(unsigned char *buffer, const unsigned char *fmt) {
        TEXT_FormatLiteral(buffer, fmt);
        TEXT_Format(buffer, fmt, 1);
        TEXT_Format(buffer, fmt, 1, 2);
    }
    """
    proc = _compile_syntax(
        "gcc", "c11", code, extra=["-pedantic-errors"], tmp_path=tmp_path
    )
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("clang"), reason="clang not installed")
@pytest.mark.parametrize("target", ["mipsel-linux-gnu", "mips64el-linux-gnu"])
def test_mips_hosts_use_native_widths(target: str, tmp_path: Path) -> None:
    code = """
    #include "platform/types.h"
    _Static_assert(!PSX_ABI, "MIPS host must use the native ABI");
    _Static_assert(sizeof(s32) == 4, "fixed-width word");
    _Static_assert(sizeof(uptr) == sizeof(void *), "host pointer");
    """
    proc = _compile_syntax(
        "clang",
        "c11",
        code,
        extra=[f"--target={target}", "-ffreestanding", "-nostdlibinc"],
        tmp_path=tmp_path,
    )
    assert proc.returncode == 0, proc.stderr


def test_magic_callback_offsets() -> None:
    root = ROOT / "src/overlays/bmagic"
    failures = []
    for overlay in sorted(root.glob("magic*/*")):
        raw = "\n".join(path.read_text() for path in overlay.glob("*.[ch]"))
        for shared in re.findall(
            r'#include "overlays/bmagic/shared/(.*?\.inc\.c)"', raw
        ):
            raw += "\n" + (root / "shared" / shared).read_text()
        masked = mask(raw)
        source = strip_comments(raw)
        constants = dict(re.findall(r"#\s*define\s+(\w+)\s+(\d+)\b", masked))
        bounds = dict(re.findall(r"\bCallback\s+(\w+)\[(\w+)\]", source))
        for name, offset in re.findall(r"\b(\w+Handlers)\s*\+\s*(\d+)", source):
            bound = bounds.get(name, "")
            size = constants.get(bound, bound)
            if not size.isdecimal() or int(offset) >= int(size):
                failures.append(f"{overlay.parent.name}: {name}[{bound}] + {offset}")
    assert not failures, "\n".join(failures)


def test_callback_tables_target_functions() -> None:
    data_symbols = set()
    for path in (ROOT / "config/symbols").glob("*.toml"):
        for section in tomllib.loads(path.read_text()).values():
            if not isinstance(section, dict):
                continue
            for name, row in section.items():
                if isinstance(row, dict) and row.get("type") != "func":
                    data_symbols.add(name)

    failures = []
    arrays = re.compile(
        r"\bCallback\s+(\w+)\s*\[[^\]]*\]\s*(?:ALIGNED\([^)]*\)\s*)?=\s*\{(.*?)\}\s*;",
        re.S,
    )
    for path in sorted((ROOT / "src").rglob("*.c")):
        source = strip_comments(path.read_text())
        for match in arrays.finditer(source):
            name, body = match.groups()
            for target in re.findall(r"\b[A-Za-z_]\w*\b", body):
                if target in data_symbols:
                    failures.append(
                        f"{path.relative_to(ROOT)}: {name} references data symbol {target}"
                    )
    assert not failures, "\n".join(failures)


def _sdk_text_section(path: Path, symbol: str) -> bytes:
    data = path.read_bytes()
    [(offset, length, section)] = [
        (offset, size, header)
        for name, offset, size, info, _, header in objdiff_config._elf_symbols(
            data, path
        )
        if name == symbol.encode() and info == 0x12
    ]
    start, size = section[4:6]
    assert section[2] & 4 and offset == 0
    assert length in (0, size)
    return data[start : start + size]


def _sdk_relocations(path: Path) -> list[str]:
    result = subprocess.run(
        [ROOT / "bin/internal/binutils/objdump", "-r", "-j", ".text", path],
        check=True,
        capture_output=True,
        text=True,
    )
    return sorted(line for line in result.stdout.splitlines() if "R_MIPS_" in line)


@pytest.mark.slow
@pytest.mark.skipif(
    not Path(cc.GCC).is_file() or not Path(cc.MASPSX).is_file(),
    reason="the PSX toolchain is not installed",
)
def test_spu_get_key_status(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    [row] = [
        r
        for r in objdiff_config._library_rows(ROOT)
        if r["symbol"] == "SpuGetKeyStatus"
    ]
    assert row["id"] == "exe/slus_004_22@0x801682E0"
    member = ROOT / row["object"]
    if not member.is_file():
        pytest.skip("local PsyQ 3.7 LIBSPU is unavailable")
    assert (
        hashlib.sha256(member.read_bytes()).hexdigest()
        == "a53ca02f0cfba0909388bfb7761ef2d562e8484a91c178356f3c22846edf54e4"
    )
    source = ROOT / "src/engine/sdk/SpuGetKeyStatus.c"
    output = tmp_path / "s_gks.o"
    monkeypatch.chdir(ROOT)
    monkeypatch.setenv("BOF3_CC_CACHE", "0")
    flags = [
        "-DTARGET_PSX=1",
        "-Isrc",
        "-Iinclude",
        "-isystem",
        "include/platform/psx/psyq",
        "-G0",
        "-funsigned-char",
        "-msoft-float",
        "-gcoff",
        "-O2",
        "-Wa,--aspsx-version=2.56",
        "-Wa,--expand-div",
        "-Wa,-G0,-EL,-mips1",
    ]
    assert cc.main([*flags, "-c", str(source), "-o", str(output)]) == 0
    assert len(_sdk_text_section(output, row["symbol"])) == row["size"] == 148
    assert len(_sdk_relocations(member)) == 7
    assert _sdk_text_section(member, row["symbol"]) == _sdk_text_section(
        output, row["symbol"]
    )
    assert _sdk_relocations(member) == _sdk_relocations(output)
