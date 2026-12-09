/* plp015: plchar advance facing turn. */
#include "plp015_00.h"

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.inc.c"

/* func_801CF70C */
MATCH void PlChar_UpdateLinkSlotMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharLinkSlotStepHandlers, step, g_Self);
}

/* func_801CF750 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_LinkSlotRequests.inc.c"

/* func_801CFAFC */
/* func_801CFB40 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFB40 */

/* D_801CFB84 */
GuestCallback g_PlCharRyuRouteModeStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnRyu),
                                                     GUEST_CELL(PlChar_RunStepScriptRyu), GUEST_CELL(Actor_EndRoute)};

/* D_801CFB90 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingInteract), GUEST_CELL(PlChar_RunFacingInteract), GUEST_CELL(PlChar_AdvanceScript)};

/* D_801CFB9C */
GuestCallback g_PlCharNinaRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                  GUEST_CELL(Actor_EndRoute)};

/* D_801CFBA8 */
GuestCallback g_PlCharSpawnedActorTurnStepHandlers[2] = {GUEST_CELL(PlChar_StartSpawnedActorTurn),
                                                         GUEST_CELL(PlChar_ClearModeIfSlotFree)};

/* D_801CFBB0 */
GuestCallback g_PlCharMomoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnMomo),
                                                  GUEST_CELL(PlChar_AdvanceFacingTurn), GUEST_CELL(Actor_EndRoute)};

/* D_801CFBBC */
GuestCallback g_PlCharLinkSlotStepHandlers[3]  = {GUEST_CELL(PlChar_StartFreeFacing), GUEST_CELL(PlChar_ClaimLinkSlot),
                                                  GUEST_CELL(PlChar_PollScriptRequest)};
/* D_801CFBC8 */
GuestCallback g_PlCharRouteModeHandlers[3]     = {GUEST_CELL(PlChar_UpdateRyuRouteMode),
                                                  GUEST_CELL(PlChar_UpdateNinaRouteMode),
                                                  GUEST_CELL(PlChar_UpdateMomoRouteMode)};
/* D_801CFBD4 */
GuestCallback g_PlCharCharacterModeHandlers[3] = {GUEST_CELL(PlChar_RunWalkInteractMode),
                                                  GUEST_CELL(PlChar_RunSpawnedActorTurnMode),
                                                  GUEST_CELL(PlChar_UpdateLinkSlotMode)};
