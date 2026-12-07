/* plp349: run step script. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CF534 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH static void func_801CF544(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH static void func_801CF554(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF564 */
/* func_801CF5A8 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF5A8 */

Callback g_PlCharTeepoRouteStepHandlers[3] = {PlChar_StartTurnTeepo, PlChar_RunStepScriptTeepo, Actor_EndRoute};

Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubStepHandlers[5] = {func_801CE698, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {func_801CEF54, PlChar_UpdateLinkedFacing, PlChar_ClearPanelModeIfUnused};

Callback g_PlCharReiRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharRouteModeHandlers[3]     = {PlChar_UpdateTeepoRouteMode, PlChar_UpdateReiRouteMode, func_801CF544};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunPersonalActionMode, PlChar_ClearFieldMode, func_801CF554};
