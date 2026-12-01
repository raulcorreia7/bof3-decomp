/* plp034: run step script. */
#include "plp034_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801D025C */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801D026C */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801D02B0 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}

Callback g_PlCharRyuRouteModeStepHandlers[3] = {func_801CE448, func_801CE628, func_801B2D54};

Callback g_PlCharWalkInteractModeHandlers[3] = {func_801CE770, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharTeepoRouteModeHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptTeepo, func_801B2D54};

Callback g_PlCharPersonalActionModeHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubModeHandlers[5] = {func_801CF3C0, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubModeHandlers[3]     = {func_801CFC7C, PlChar_UpdateLinkedFacing, PlChar_ClearPanelModeIfUnused};

Callback g_PlCharReiRouteModeHandlers[3] = {PlChar_StartTurnRei, PlChar_RunStepScript, func_801B2D54};

Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunRyuRouteMode, PlChar_RunTeepoRouteMode, PlChar_RunReiRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunWalkInteractMode, PlChar_RunPersonalActionMode, PlChar_ClearFieldMode};
