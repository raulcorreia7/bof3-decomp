"""A host's EXP recipient filter changes the share divisor and the grant together."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

PROBE = r"""
#include <stdarg.h>

static unsigned int Probe_Hook(int id, unsigned int value, ...);
#define HOOK_VALUE(id, ...) Probe_Hook(id, __VA_ARGS__)

#include "engine/slus/slus.h"

#undef g_ScratchPad
static ScratchPad g_ScratchPad;

#include "src/overlays/battle/batl_end/00/battle_victory.c"
#include "src/overlays/battle/battle/03/battle_party_stats.c"

GameState g_Game;
SaveData g_SaveData;
BattleState g_Battle;
u8 g_TextVariables[16][32];
const u8 g_CharSlot[12] = {0, 1, 2};
BattleEventSlot g_BattleEventSlots[8];
const u8 g_BattleRewardFormat[1];

u8 Battle_SlotIsBlocked(u8 slot) { return 0; }
void TEXT_Format(void* out, const void* format, ...) {}
const u8* UI_MessageGetText(s32 id) { return 0; }
void EMI_ArchiveLoadFamily(s32 index, s32 family) {}

static unsigned int Probe_Hook(int id, unsigned int value, ...) {
    va_list args;
    int battler;

    if (id == HOOK_LIMIT_EXP) return value;
    if (id != HOOK_EXP_RECIPIENT) return value;
    va_start(args, value);
    battler = va_arg(args, int);
    va_end(args);
    return battler == 1 ? 0 : value;
}

int main(void) {
    int i;

    g_Battle.party_count = 3;
    for (i = 0; i < 3; i++) g_Game.members[i].chr.character_id = i;
    g_Battle.outcome.reward_exp = 90;
    Battle_VictoryExpSplit();
    if (g_Battle.outcome.reward_exp != 45) return 1;
    Battle_GivePartyExp(g_Battle.outcome.reward_exp);
    if (g_SaveData.characters[0].exp != 45 || g_SaveData.characters[2].exp != 45) return 2;
    if (g_SaveData.characters[1].exp != 0) return 3;
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_exp_recipient_filter(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "exp_recipient"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Isrc -Iinclude -I."
    )
    subprocess.run(
        ["gcc", *flags.split(), "-isystem", sdk, "-o", binary, "-xc", "-"],
        input=PROBE,
        cwd=ROOT,
        text=True,
        check=True,
    )
    subprocess.run([binary], check=True)
