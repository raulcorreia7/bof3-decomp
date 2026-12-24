"""A host's EXP recipient filter changes the share divisor and the grant together."""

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
#include "src/overlays/battle/batl_end/00/battle_victory.c"

#undef g_ScratchPad

GameState g_Game;
SaveData g_SaveData;
BattleState g_Battle;
const u8 g_CharSlot[12] = {0, 1, 2};

u8 Battle_SlotIsBlocked(u32 slot) { (void)slot; return 0; }

int Probe_Hook(int id, int value, ...) {
    __builtin_va_list args;
    int asked;

    if (id != HOOK_EXP_RECIPIENT) return value;
    __builtin_va_start(args, value);
    asked = __builtin_va_arg(args, int);
    __builtin_va_end(args);
    return asked == 1 ? 0 : value;
}

int main(void) {
    int i;

    g_Battle.party_count = 3;
    for (i = 0; i < 3; i++) g_Game.members[i].chr.character_id = i;
    if (Battle_CountExpShareMembers() != 2) return 1;
    Battle_GivePartyExp(45);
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
    hook = tmp_path / "hook.h"
    hook.write_text(HOOK)
    binary = tmp_path / "exp_recipient"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,--allow-multiple-definition "
        "-Isrc -Iinclude -I."
    )
    subprocess.run(
        [
            "gcc",
            *flags.split(),
            "-include",
            hook,
            "-isystem",
            sdk,
            "-o",
            binary,
            "-xc",
            "-",
            "-x",
            "c",
            "src/overlays/battle/battle/03/battle_result.c",
        ],
        input=PROBE,
        cwd=ROOT,
        text=True,
        check=True,
    )
    subprocess.run([binary], check=True)
