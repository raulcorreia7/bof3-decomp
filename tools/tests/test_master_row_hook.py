"""A host's master table row replaces one master's modifier list without writing the retail table."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HOOK = r"""
const void* Probe_Row(int id, const void* row, int index);
#define HOOK_ROW(id, row, index) ((uptr)Probe_Row((id), (const void*)(row), (index)))
"""

PROBE = r"""
#include "src/engine/party/character/char_apply_master.c"

u8* g_CharMasterModifiers[MASTER_COUNT];
SaveData g_SaveData;
u8 g_CharStatBonuses[CHAR_INDEX_COUNT * 5];

static const u8 s_Replacement[] = {RES_INDEX_FIRE, 2, MASTER_MOD_END};
static int s_Override;

const void* Probe_Row(int id, const void* row, int index) {
    if (id == HOOK_ROW_MASTER_MODIFIERS && index == 5 && s_Override) return s_Replacement;
    return row;
}

int main(void) {
    Character character = {0};

    character.master_id = 5;
    character.stats.resistances[RES_INDEX_FIRE] = 3;
    Char_ApplyMaster(&character);
    if (character.stats.resistances[RES_INDEX_FIRE] != 3) return 1;
    s_Override = 1;
    Char_ApplyMaster(&character);
    if (character.stats.resistances[RES_INDEX_FIRE] != 5) return 2;
    if (g_CharMasterModifiers[5] != 0) return 3;
    character.master_id = GAME_NONE;
    character.stats.resistances[RES_INDEX_FIRE] = 3;
    Char_ApplyMaster(&character);
    if (character.stats.resistances[RES_INDEX_FIRE] != 3) return 4;
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_master_row_replaces_one_master(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    hook = tmp_path / "hook.h"
    hook.write_text(HOOK)
    binary = tmp_path / "master_row"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Isrc -Iinclude -I."
    )
    subprocess.run(
        [
            "gcc",
            *flags.split(),
            "-include",
            hook,
            "-isystem",
            sdk,
            "src/engine/party/character/char_ability_add.c",
            "-o",
            binary,
            "-xc",
            "-",
        ],
        input=PROBE,
        cwd=ROOT,
        text=True,
        check=True,
    )
    subprocess.run([binary], check=True)
