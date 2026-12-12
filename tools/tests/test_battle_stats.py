"""Exercise the formation and spell callers against the native stat implementation."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

BATTLE = ROOT / "src/overlays/battle/battle/15"
PROBE = """\
#include "battle_15.h"

GameState g_Game;
BattleState g_Battle;
SaveData g_SaveData;
Stats g_BattleCalcStats[2];
EnemyBattler g_BattleEnemyBattlers[1];
const u8 g_CharSlot[12];
volatile u16 D_801EC310;
static BattleTurn turn;

u8 Battle_SlotIsBlocked(u32 slot) { return slot == 1; }
s16 Battle_CalcDamage(u8 slot, u8 target, u16 element) {
    return g_BattleCalcStats[1].power;
}

int main(void) {
    Stats* stats = &g_Game.members[0].chr.base;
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
    g_BattleCalcStats[1].power = 99;
    g_BattleCalcStats[1].defense = 40;
    g_BattleCalcStats[1].agility = 18;
    Battle_CastCharge();
    if (turn.hp_change != 52 || g_BattleCalcStats[1].accuracy != 39) return 5;
    /* The native overlay maps D_801EC310 to the second agility field. */
    g_BattleCalcStats[1].agility = 180;
    D_801EC310 = g_BattleCalcStats[1].agility;
    Battle_CastFlyingKick();
    if (turn.hp_change != 192 || g_BattleCalcStats[1].accuracy != 100) return 6;
    if (g_BattleCalcStats[1].defense != 40 || g_BattleCalcStats[1].agility != 180 ||
        D_801EC310 != 180) return 7;
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_native_stat_calls(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    probe = tmp_path / "stats.c"
    probe.write_text(PROBE)
    binary = tmp_path / "stats"
    subprocess.run(
        [
            "gcc",
            "-std=gnu90",
            "-DTARGET_PSX=0",
            "-DLANGUAGE_C",
            "-D_LANGUAGE_C",
            "-funsigned-char",
            "-ffunction-sections",
            "-fdata-sections",
            "-Wl,--gc-sections",
            "-Isrc",
            "-Iinclude",
            f"-I{BATTLE}",
            "-isystem",
            sdk,
            "-Werror",
            probe,
            BATTLE / "battle_party_rescale.c",
            BATTLE / "battle_spell_effects.c",
            "src/engine/party/character/char_stats_add.c",
            "-o",
            binary,
        ],
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
