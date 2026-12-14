"""Check when the menu open, game loaded and game saved hooks fire."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HOOK = r"""
static int fired[3];
#define HOOK_EVENT(id) (fired[(id) - HOOK_MENU_OPEN]++, 0)
"""

MENU = r"""
#include "engine/state/mode/game_update.c"

int main(void) {
    g_GameRequest = GAME_REQUEST_IDLE;
    Game_UpdateField();
    if (fired[0]) return 1;
    g_GameRequest = GAME_REQUEST_MENU;
    Game_UpdateField();
    return fired[0] != 1 || g_GameMode != GAME_MODE_MENU;
}
"""

LOAD = r"""
#include "overlays/menu/start/08/menu_load_game.c"

int main(void) {
    g_MenuStartTimer = 1;
    SAVE_RunLoadRestore();
    if (fired[1]) return 1;
    SAVE_RunLoadRestore();
    return fired[1] != 1;
}
"""

SAVE = r"""
#include "overlays/menu/shop/00/menu_inn_save.c"

static int writes;

s8 SAVE_AccessFile(u8 port, char* name, s32 mode, s32 size, s32 offset) {
    g_SaveCardStatus = CARD_EVENT_OK;
    return mode == 2 && !writes ? -1 : 0;
}

int main(void) {
    for (writes = 0; writes < 2; writes++) {
        Menu_SaveOverwriteSlot();
        Menu_SaveCreateSlot();
        if (fired[2] != 2 * writes) return writes + 1;
    }
    return 0;
}
"""

# The calls and globals each site touches and its probe does not check, stubbed without their types.
STUBS = {
    MENU: (
        "Area_RunFrame Area_WaitWindowEffect Game_ScenarioUpdate SND_SeqStop SND_StartDecrescendo UI_ModeSet",
        "g_BGMTracks g_Battle g_Game g_GameArea g_InoculationState g_MenuStep g_SaveData g_SysThreads",
    ),
    LOAD: (
        "EMI_ArchiveLoadFamily Menu_DrawClutStrip Menu_DrawHeaderBar Party_BattlersBuild Party_CountOrder "
        "SAVE_DrawSlots SYS_ThreadWait Scene_LoadOverlay UI_MessageGetText UI_TextDraw",
        "D_801ED18C g_Game g_InputMasks g_MenuCampStep g_MenuStartTimer g_PadStates g_SaveData g_ScenarioState "
        "g_SceneFlags g_ScriptVars g_SysThreads",
    ),
    SAVE: (
        "Menu_DrawHeaderBar Menu_SaveCopySlotRow SAVE_BuildSlotImage SAVE_DrawSlots SND_SEPlay UI_MessageGetText "
        "UI_TextDraw",
        "D_801D0C68 D_801E60EC D_801E60F0 D_801E60FC D_801E6108 D_801E610C g_ConfigSelect g_MenuStep "
        "g_SaveCardStatus g_SaveData g_SaveSlotCount g_SaveSlotFirst g_UITextFormatBuffer",
    ),
}


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
@pytest.mark.parametrize("probe", [MENU, LOAD, SAVE], ids=["menu", "load", "save"])
def test_menu_hook_sites(tmp_path: Path, probe: str) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "probe"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Isrc -Iinclude"
    )
    calls, data = STUBS[probe]
    stubs = tmp_path / "stubs.c"
    stubs.write_text(
        "".join(f"long {name}() {{ return 0; }}\n" for name in calls.split())
        + "".join(f"long {name}[0x4000];\n" for name in data.split())
        + ("int EMI_IsReady() { return 1; }\n" if probe == LOAD else "")
    )
    subprocess.run(
        [
            "gcc",
            *flags.split(),
            "-isystem",
            str(sdk),
            "-o",
            str(binary),
            str(stubs),
            "-xc",
            "-",
        ],
        input=HOOK + probe,
        text=True,
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
