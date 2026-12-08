/* plp478: spawned actor turn. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CF488 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CF4CC */
MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801CF650 */
/* func_801CF694 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF694 */

/* D_801CF6D8 */
Callback g_PlCharReiRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CF6E4 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

/* D_801CF6F0 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

/* D_801CF6FC */
Callback g_PlCharNinaAdultRouteStepHandlers[3] = {PlChar_StartTurnNinaAdult, PlChar_RunStepScriptNinaAdult,
                                                  Actor_EndRoute};

/* D_801CF708 */
Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
/* D_801CF710 */
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_UpdateReiRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                    PlChar_UpdateNinaAdultRouteMode};
/* D_801CF71C */
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_ClearFieldMode, PlChar_RunWalkInteractMode,
                                                    PlChar_RunSpawnedActorTurnMode};
