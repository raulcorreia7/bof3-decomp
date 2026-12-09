/* plp478: spawned actor turn. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CF488 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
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
GuestCallback g_PlCharReiRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                 GUEST_CELL(Actor_EndRoute)};

/* D_801CF6E4 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingTurn), GUEST_CELL(PlChar_RunStepScriptRyuAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801CF6F0 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};

/* D_801CF6FC */
GuestCallback g_PlCharNinaAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartTurnNinaAdult), GUEST_CELL(PlChar_RunStepScriptNinaAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801CF708 */
GuestCallback g_PlCharSpawnedActorTurnStepHandlers[2] = {GUEST_CELL(PlChar_StartSpawnedActorTurn),
                                                         GUEST_CELL(PlChar_ClearModeIfSlotFree)};
/* D_801CF710 */
GuestCallback g_PlCharRouteModeHandlers[3]            = {GUEST_CELL(PlChar_UpdateReiRouteMode),
                                                         GUEST_CELL(PlChar_UpdateRyuAdultRouteMode),
                                                         GUEST_CELL(PlChar_UpdateNinaAdultRouteMode)};
/* D_801CF71C */
GuestCallback g_PlCharCharacterModeHandlers[3]        = {GUEST_CELL(PlChar_ClearFieldMode),
                                                         GUEST_CELL(PlChar_RunWalkInteractMode),
                                                         GUEST_CELL(PlChar_RunSpawnedActorTurnMode)};
