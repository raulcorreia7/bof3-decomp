#include "area008_13.h"

/* func_801F42D4 */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 state;

    state              = g_UIMessageChoice;
    g_UIMessageRequest = g_AreaAnswerScriptMessages[state];
    switch (state) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0;
            break;
        default:
            return;
    }
}

/* func_801F4334 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(51, 21, 0);
    Area_CellSetCode(51, 22, 0);
    Area_CellSetCode(50, 22, 0x51);
}

/* func_801F437C */
MATCH static void Area_ShowMasterTestFailed(void) {
    TEXT_Format(g_TextVariables[0], D_801F2C14, g_ScriptVars[3] & 0x7F);
    MESSAGE_START_WAIT(MSG_AREA008_MASTER_TEST_FAILED);
}

/* func_801F43C8 */
MATCH static void Area_ShowMasterTestPassed(void) {
    TEXT_Format(g_TextVariables[0], D_801F2C14, g_ScriptVars[3] & 0x7F);
    MESSAGE_START_WAIT(MSG_AREA008_MASTER_TEST_PASSED);
    SND_BGMPlay(0xA, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
}

/* Retail passes no mode argument (the etc/game/00 revision ignores it), so the
 * callee is declared arg-less. */

/* Entry table at 0x80143FC8 with its byte-field views: flag at `+0x00`, type at
 * `+0x05`, derived byte at `+0x0B`, stride 0x74. */

/* Scratchpad byte cell that holds the staged slot index; the shipped code takes
 * its symbol address. */

/* Work-record pointer cell immediately before the record array g_Actors:
 * its byte distance past the array base, divided by the record stride, is the
 * slot index of the record it selects, which this function files at the
 * entry's `+0x0B` byte. */

MATCH static void func_801F4424(void) {
    u8 actor_slot;

    actor_slot                  = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = actor_slot;
    if (actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[actor_slot].header.flags          = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x54;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].link = ((s32)(-(((s32)g_CurrentActor - (s32)g_Actors) * 0xD79435E5)) >> 3);
}

MATCH static void Area_AddCameraOffsetX20(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX + 0x14;
}

MATCH static void Area_SubCameraOffsetX20(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX - 0x14;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ResetCameraOffsetX.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* func_801F45E4 */
MATCH static void Area_Actor6StepRight(void) {
    s32* counter;

    counter = &g_Actors[6].pos.x.fixed;
    *counter += 0x800;
}

/* func_801F4600 */
MATCH static void Area_Actor6StepLeft(void) {
    s32* counter;

    counter = &g_Actors[6].pos.x.fixed;
    *counter -= 0x800;
}

#include "overlays/area/shared/Area_ClearCellCodes.inc.c"
