/* plp578: spawned actor turn. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CF868 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

/* func_801CF8AC */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.inc.c"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801CFA30 */
/* func_801CFA74 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFA74 */

/* D_801CFAB8 */
GuestCallback g_PlCharMomoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnMomo),
                                                  GUEST_CELL(PlChar_RunStepScriptMomo), GUEST_CELL(Actor_EndRoute)};

/* D_801CFAC4 */
GuestCallback g_PlCharLinkSlotStepHandlers[3] = {GUEST_CELL(PlChar_StartFreeFacing), GUEST_CELL(PlChar_ClaimLinkSlot),
                                                 GUEST_CELL(PlChar_PollScriptRequest)};

/* D_801CFAD0 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartFacingTurn),
                                                      GUEST_CELL(PlChar_RunStepScript), GUEST_CELL(Actor_EndRoute)};

/* D_801CFADC */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};

/* D_801CFAE8 */
GuestCallback g_PlCharNinaAdultRouteStepHandlers[3] = {
    GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScriptNinaAdult), GUEST_CELL(Actor_EndRoute)};

/* D_801CFAF4 */
GuestCallback g_PlCharSpawnedActorTurnStepHandlers[2] = {GUEST_CELL(PlChar_StartSpawnedActorTurn),
                                                         GUEST_CELL(PlChar_ClearModeIfSlotFree)};
/* D_801CFAFC */
GuestCallback g_PlCharRouteModeHandlers[3]            = {GUEST_CELL(PlChar_UpdateMomoRouteMode),
                                                         GUEST_CELL(PlChar_UpdateRyuAdultRouteMode),
                                                         GUEST_CELL(PlChar_UpdateNinaAdultRouteMode)};
/* D_801CFB08 */
GuestCallback g_PlCharCharacterModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateLinkSlotMode),
                                                         GUEST_CELL(PlChar_RunWalkInteractMode),
                                                         GUEST_CELL(PlChar_RunSpawnedActorTurnMode)};
