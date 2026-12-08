/* plp278: spawned actor turn. */
#include "plp278_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CFA64 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CFAA8 */
MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801CFC2C */
/* func_801CFC70 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFC70 */

/* D_801CFCB4 */
Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr, Actor_EndRoute};

/* D_801CFCC0 */
Callback g_PlCharGarrFieldTaskStepHandlers[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

/* D_801CFCC8 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CFCD4 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

/* D_801CFCE0 */
Callback g_PlCharNinaAdultRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptNinaAdult, Actor_EndRoute};

/* D_801CFCEC */
Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
/* D_801CFCF4 */
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_UpdateGarrRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                    PlChar_UpdateNinaAdultRouteMode};
/* D_801CFD00 */
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_UpdateGarrFieldTaskMode, PlChar_RunWalkInteractMode,
                                                    PlChar_RunSpawnedActorTurnMode};
