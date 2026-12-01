/* plp678: spawned actor turn. */
#include "plp678_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.h"

/* func_801D0314 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnModeHandlers, 2, g_Self);
}

/* func_801D0358 */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.h"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.h"

/* func_801D04DC */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801D0520 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}

Callback g_PlCharPecoRouteModeHandlers[3]         = {PlChar_StartTurn, PlChar_RunStepScript, PlChar_RunAnimation};
Callback g_PlCharPersonalActionModeHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
Callback g_PlCharPersonalActionSubModeHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript, PlChar_ClearSlotRefIfUnused};
Callback g_PlCharFacingTurnSubModeHandlers[3]     = {func_801CEF64, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

Callback g_PlCharRyuAdultRouteModeHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult, func_801B2D54};

Callback g_PlCharWalkInteractModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaAdultRouteModeHandlers[3] = {PlChar_StartTurnNinaAdult, PlChar_RunStepScriptNinaAdult, func_801B2D54};

Callback g_PlCharSpawnedActorTurnModeHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_RunPecoRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_RunNinaAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_RunPersonalActionMode, PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode};
