/* plp034: run step script. */
#include "plp034_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801D025C */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801D026C */
/* func_801D02B0 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D02B0 */

Callback g_PlCharRyuRouteModeStepHandlers[3] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharTeepoRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptTeepo, Actor_EndRoute};

Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubStepHandlers[5] = {func_801CF3C0, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {func_801CFC7C, PlChar_UpdateLinkedFacing, PlChar_ClearPanelModeIfUnused};

Callback g_PlCharReiRouteStepHandlers[3] = {PlChar_StartTurnRei, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharRouteModeHandlers[3]     = {PlChar_UpdateRyuRouteMode, PlChar_UpdateTeepoRouteMode, PlChar_UpdateReiRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunWalkInteractMode, PlChar_RunPersonalActionMode, PlChar_ClearFieldMode};
