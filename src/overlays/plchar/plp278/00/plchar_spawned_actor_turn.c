/* plp278: spawned actor turn. */
#include "plp278_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CFA64 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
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
GuestCallback g_PlCharGarrRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnGarr),
                                                  GUEST_CELL(PlChar_RunStepScriptGarr), GUEST_CELL(Actor_EndRoute)};

/* D_801CFCC0 */
GuestCallback g_PlCharGarrFieldTaskStepHandlers[2] = {GUEST_CELL(PlChar_RunGarrFieldTask),
                                                      GUEST_CELL(PlChar_TickPauseTimer)};

/* D_801CFCC8 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartFacingTurn),
                                                      GUEST_CELL(PlChar_RunStepScript), GUEST_CELL(Actor_EndRoute)};

/* D_801CFCD4 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};

/* D_801CFCE0 */
GuestCallback g_PlCharNinaAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScriptNinaAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801CFCEC */
GuestCallback g_PlCharSpawnedActorTurnStepHandlers[2] = {GUEST_CELL(PlChar_StartSpawnedActorTurn),
                                                         GUEST_CELL(PlChar_ClearModeIfSlotFree)};
/* D_801CFCF4 */
GuestCallback g_PlCharRouteModeHandlers[3]            = {GUEST_CELL(PlChar_UpdateGarrRouteMode),
                                                         GUEST_CELL(PlChar_UpdateRyuAdultRouteMode),
                                                         GUEST_CELL(PlChar_UpdateNinaAdultRouteMode)};
/* D_801CFD00 */
GuestCallback g_PlCharCharacterModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateGarrFieldTaskMode),
                                                         GUEST_CELL(PlChar_RunWalkInteractMode),
                                                         GUEST_CELL(PlChar_RunSpawnedActorTurnMode)};
