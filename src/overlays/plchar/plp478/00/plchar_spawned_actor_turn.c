/* plp478: spawned actor turn. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.h"

/* func_801CF488 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CF4CC */
MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.h"

/* func_801CF650 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801CF694 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}

Callback g_PlCharReiRouteModeHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, func_801B2D54};

Callback g_PlCharRyuAdultRouteModeHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult, func_801B2D54};

Callback g_PlCharWalkInteractModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaAdultRouteModeHandlers[3] = {PlChar_StartTurnNinaAdult, PlChar_RunStepScriptNinaAdult, func_801B2D54};

Callback g_PlCharSpawnedActorTurnModeHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_RunReiRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_RunNinaAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_ClearFieldMode, PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode};
