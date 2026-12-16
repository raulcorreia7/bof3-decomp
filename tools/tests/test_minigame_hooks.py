"""Check what the minigame hooks report and change."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

# Native builds read the scratchpad and the text arena at their PS1 addresses; the probes back
# them with zeroed memory.
SCRATCH = r"""
extern __UINTPTR_TYPE__ TestAddress(unsigned long);
#define PSX_ADDR(address) TestAddress(address)
"""

SCRATCH_BODY = r"""
static u32 scratch[0x100], arena[0x4000];
uptr TestAddress(unsigned long address) {
    if (address - SCRATCH_PAD < sizeof(scratch)) return (uptr)scratch + (address - SCRATCH_PAD);
    return (uptr)arena;
}
"""

EVENTS = r"""
static int fired, arg0, arg1, arg2;
#define HOOK_EVENT(id, ...) Seen(__VA_ARGS__, 0, 0)
#define Seen(a, b, c, ...) (fired++, arg0 = (a), arg1 = (b), arg2 = (c), 0)
"""

WOODCHOP = r"""
#include "overlays/area/area008/13/area_camera.c"

int main(void) {
    g_ScriptVars[3] = 0x80 | 42;
    Area_ShowMasterTestPassed();
    if (fired != 1 || arg0 != 42 || arg1 != 1) return 1;
    Area_ShowMasterTestFailed();
    return fired != 2 || arg0 != 42 || arg1 != 0;
}
"""

DISH = r"""
#include "overlays/menu/shisu/00/shisu_screen.c"

int main(void) {
    g_ShisuIngredients.rounds = 0;
    Shisu_End();
    if (fired) return 1;
    g_ShisuIngredients.rounds = 1;
    Shisu_End();
    return fired != 1 || arg0 != g_ShisuDishScore || g_ScriptVars[3] != (g_ShisuDishScore >= 0x33 ? 2 : 1);
}
"""

CATCH = r"""
#include "overlays/area/area030/04/area030_04.c"

int main(void) {
    static FishingState state;

    SELF_SET(&state);
    g_SpawnedActors[4].header.mode = 4;
    g_FishingHookedFish = 2;
    g_Actors[2].vars[3] = 5;
    g_Actors[2].roll_90 = 30;
    g_SaveData.fish_best_catch[5] = 40;
    Fishing_CatchRecord();
    if (fired != 1 || arg0 != 5 || arg1 != 30 || arg2 != 0) return 1;
    g_Actors[2].roll_90 = 50;
    Fishing_CatchRecord();
    return fired != 2 || arg1 != 50 || arg2 != 1;
}
"""

TRADE = r"""
#include "overlays/area/area030/05/area030_05.c"

int main(void) {
    FISHING_SELECTED_TRADE.item_type = ITEM_CATEGORY_WEAPON;
    FISHING_SELECTED_TRADE.item_index = 9;
    s_ListItemId = 3;
    g_PadStates[0].pressed = 1;
    g_InputMasks[FISHING_INPUT_CAST] = 1;
    Fishing_ShopConfirm();
    return fired != 1 || arg0 != ITEM_CATEGORY_WEAPON || arg1 != 9 || arg2 != 3;
}
"""

FAIRY = r"""
#define HOOK_VALUE(id, type, area) ((area) == AREA_ID_FAIRY_VILLAGE_177 ? 5 : (type))
#include "overlays/commu/commu00/00/fairy_village.c"

int main(void) {
    g_FairyVisitedAreaId = AREA_ID_FAIRY_VILLAGE_DOLPHIN;
    g_GameAreaId = AREA_ID_FAIRY_VILLAGE_178;
    Fairy_AddRooms();
    return g_FairyVillageUpdateCount != 1 || g_FairyVillageUpdates[0].type != 5 || g_FairyVisitedAreaId != AREA_ID_FAIRY_VILLAGE_178;
}
"""

# The calls and globals each site touches and its probe does not check, stubbed without their types.
STUBS = {
    WOODCHOP: (
        "SND_BGMPlay UI_MessageStartArea",
        "g_AreaScoreFormat g_ScriptVars g_SysThreads g_TextVariables",
    ),
    DISH: (
        "Item_Remove UI_PanelResetTasks",
        "g_ShisuToppingRatioScore g_ShisuSeasoningRatioScore g_ShisuRoundScore g_ShisuBalanceScore g_SaveData g_ScenarioState g_ScriptVars g_ShisuDishScore "
        "g_ShisuIngredients g_SysThreads",
    ),
    CATCH: (
        "SND_SEPlay Script_AnimStepLoop",
        "g_Actors g_FishingHookedFish g_FishingNewRecord g_SaveData g_SpawnedActors",
    ),
    TRADE: (
        "Fishing_DrawSprite Fishing_DrawWindowFill Fishing_DrawWindowFrame Fishing_SetDrawMode Game_ReadCommand "
        "INPUT_GetRepeatedButtons Item_Add Item_Count Item_GetIcon Item_GetRecord Item_Remove SND_SEPlay "
        "UI_CursorDraw UI_IconDraw UI_TextDraw UI_TextDrawGlyphString UI_WindowDraw",
        "g_FishingShopStock g_FishingTrades g_GameArea g_InputMasks g_PadStates g_SaveData g_TextVariables "
        "g_UITextFormatBuffer",
    ),
    FAIRY: (
        "",
        "g_FairyVillage g_FairyVillageUpdateCount g_FairyVillageUpdates g_GameArea g_SaveData",
    ),
}


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
@pytest.mark.parametrize(
    "probe", list(STUBS), ids=["woodchop", "dish", "catch", "trade", "fairy"]
)
def test_minigame_hook_sites(tmp_path: Path, probe: str) -> None:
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
        input=SCRATCH + (EVENTS if probe != FAIRY else "") + probe + SCRATCH_BODY,
        text=True,
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
