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

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr, Actor_EndRoute};

Callback g_PlCharGarrFieldTaskStepHandlers[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaAdultRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptNinaAdult, Actor_EndRoute};

Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};
Callback g_PlCharRouteModeHandlers[3]            = {PlChar_UpdateGarrRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_RunNinaAdultRouteMode};
Callback g_PlCharCharacterModeHandlers[3]        = {PlChar_UpdateGarrFieldTaskMode, PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode};
