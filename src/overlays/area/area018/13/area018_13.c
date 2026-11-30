/* area018: one source file; the bytes show no boundary inside this image. */
#include "area018_13.h"

/* func_801F2C04 */
MATCH s32 Area_SetEncounterRateByScenario(void) {
    if (g_ScenarioState.scenario_id == 8) {
        g_EncounterZones[g_GameAreaId][0].rate = 0;
    } else {
        g_EncounterZones[g_GameAreaId][0].rate = 2;
    }
}

/* func_801F2C68 */
MATCH void Area_SkipScriptUnlessGarr(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_GARR) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 9);
    }
}

/* func_801F2CA8 */
MATCH void Area_ClearCellCodes(void) {
    Area_CellSetCode(31, 76, 0);
    Area_CellSetCode(32, 76, 0);
    Area_CellSetCode(31, 77, 0);
    Area_CellSetCode(32, 77, 0);
    Area_CellSetCode(31, 3, 0);
    Area_CellSetCode(32, 3, 0);
    Area_CellSetCode(31, 2, 0);
    Area_CellSetCode(32, 2, 0);
}
