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
#define lseek card_lseek
#define read card_read
#define write card_write
#define close card_close
#include "overlays/menu/start/09/save_card.c"

static int failures, writes;

int card_lseek(int fd, int offset, int whence) { return 0; }
int card_read(int fd, void* buffer, int size) { return 0; }
int card_write(int fd, void* buffer, int size) {
    writes++;
    return failures-- > 0 ? -1 : size;
}
int card_close(int fd) { return 0; }
s32 TestEvent(s32 event) { return 1; }
s32 _card_info(s32 channel) { return 1; }

static int transfer(int mode, int fail) {
    failures = fail;
    writes = 0;
    return SAVE_TransferFile(1, mode, 0x80, 0);
}

int main(void) {
    if (transfer(2, 0) || fired[2] != 1) return 1;
    if (transfer(2, 3) || writes != 4 || fired[2] != 2) return 2;
    /* Retail returns 0 once the retries run out, so only the write itself shows the failure. */
    if (transfer(2, 1000) || writes != 60 || fired[2] != 2) return 3;
    return transfer(1, 0) || fired[2] != 2;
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
        "g_SaveLoadResetControls g_Game g_InputMasks g_MenuCampStep g_MenuStartTimer g_PadStates g_SaveData g_ScenarioState "
        "g_SceneFlags g_ScriptVars g_SysThreads",
    ),
    SAVE: (
        "",
        "g_SaveCardPort g_SaveCardStatus g_SysCardSoftwareIoEvent g_SysCardSoftwareTimeoutEvent "
        "g_SysCardSoftwareNewEvent g_SysCardSoftwareErrorEvent",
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
