/* area018: one source file; the bytes show no boundary inside this image. */
#include "area018_13.h"

/* func_801F2C04 */
MATCH static s32 Area_SetEncounterRateByScenario(void) {
    if (g_ScenarioState.scenario_id == 8) {
        g_EncounterZones[g_GameAreaId][0].rate = 0;
    } else {
        g_EncounterZones[g_GameAreaId][0].rate = 2;
    }
}

/* func_801F2C68 */
MATCH static void Area_SkipScriptUnlessGarr(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_GARR) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 9);
    }
}

#include "overlays/area/shared/Area_ClearCellCodesColumns31And32.inc.c"
