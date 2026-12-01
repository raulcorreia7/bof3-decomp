/* plp349: run step script. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CF534 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void func_801CF544(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void func_801CF554(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF564 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801CF5A8 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}

Callback g_PlCharTeepoRouteModeHandlers[3] = {PlChar_StartTurnTeepo, PlChar_RunStepScriptTeepo, func_801B2D54};

Callback g_PlCharPersonalActionModeHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubModeHandlers[5] = {func_801CE698, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubModeHandlers[3]     = {func_801CEF54, PlChar_UpdateLinkedFacing, PlChar_ClearPanelModeIfUnused};

Callback g_PlCharReiRouteModeHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, func_801B2D54};

Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunTeepoRouteMode, PlChar_RunReiRouteMode, func_801CF544};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunPersonalActionMode, PlChar_ClearFieldMode, func_801CF554};
