/* plp056: probe facing clearance. */
#include "plp056_00.h"
#include "engine/game/00/game_00.h"

/* func_801D066C */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.h"

/* func_801D07D0 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801D0814 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}

Callback g_PlCharRyuRouteModeStepHandlers[3] = {func_801CE448, func_801CE628, func_801B2D54};

Callback g_PlCharWalkInteractModeHandlers[3] = {func_801CE770, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharMomoRouteModeHandlers[3] = {PlChar_StartTurn, PlChar_AdvanceFacingTurn, func_801B2D54};

Callback g_PlCharLinkSlotModeHandlers[3]          = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
Callback g_PlCharPecoRouteModeHandlers[3]         = {PlChar_StartTurnPeco, PlChar_RunStepScript, PlChar_RunAnimation};
Callback g_PlCharPersonalActionModeHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubModeHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubModeHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};
Callback g_PlCharRouteModeHandlers[3]             = {PlChar_RunRyuRouteMode, PlChar_RunMomoRouteMode, PlChar_RunPecoRouteMode};
Callback g_PlCharCharacterModeHandlers[3]         = {PlChar_RunWalkInteractMode, PlChar_RunLinkSlotMode, PlChar_RunPersonalActionMode};
