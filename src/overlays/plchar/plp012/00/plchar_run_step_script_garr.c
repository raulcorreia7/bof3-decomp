/* plp012: plchar run step script garr. */
#include "plp012_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptGarr.inc.c"

/* func_801CF70C */
MATCH void PlChar_UpdateGarrFieldTaskMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharGarrFieldTaskStepHandlers, step, g_Self);
}

/* func_801CF750 */
static s8  PlChar_FindGarrActorSlot(void);
static s32 PlChar_FollowerInReach(u8 index);
static s32 PlChar_CheckFacingFollower(u8 index);

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

/* func_801CF750 */
MATCH void PlChar_RunGarrFieldTask(void) {
    PLCHAR_RUN_GARR_FIELD_TASK(PlChar_CheckFacingFollower);
}

/* func_801CF938 */
/* func_801CF9A8 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_TickPauseTimer.inc.c"

/* func_801CF9A8 */

/* func_801CFB0C */
#include "overlays/plchar/shared/PlChar_FollowerInReach.h"

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_CheckFacingFollower.inc.c"

/* func_801CFCF8 */
/* func_801CFD3C */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFD3C */

/* D_801CFD80 */
GuestCallback g_PlCharRyuRouteModeStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnRyu),
                                                     GUEST_CELL(PlChar_RunStepScriptRyu), GUEST_CELL(Actor_EndRoute)};

/* D_801CFD8C */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingInteract), GUEST_CELL(PlChar_RunFacingInteract), GUEST_CELL(PlChar_AdvanceScript)};

/* D_801CFD98 */
GuestCallback g_PlCharNinaRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                  GUEST_CELL(Actor_EndRoute)};

/* D_801CFDA4 */
GuestCallback g_PlCharSpawnedActorTurnStepHandlers[2] = {GUEST_CELL(PlChar_StartSpawnedActorTurn),
                                                         GUEST_CELL(PlChar_ClearModeIfSlotFree)};

/* D_801CFDAC */
GuestCallback g_PlCharGarrRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnGarr),
                                                  GUEST_CELL(PlChar_RunStepScriptGarr), GUEST_CELL(Actor_EndRoute)};

/* D_801CFDB8 */
GuestCallback g_PlCharGarrFieldTaskStepHandlers[2] = {GUEST_CELL(PlChar_RunGarrFieldTask),
                                                      GUEST_CELL(PlChar_TickPauseTimer)};
/* D_801CFDC0 */
GuestCallback g_PlCharRouteModeHandlers[3]         = {GUEST_CELL(PlChar_UpdateRyuRouteMode),
                                                      GUEST_CELL(PlChar_UpdateNinaRouteMode),
                                                      GUEST_CELL(PlChar_UpdateGarrRouteMode)};
/* D_801CFDCC */
GuestCallback g_PlCharCharacterModeHandlers[3]     = {GUEST_CELL(PlChar_RunWalkInteractMode),
                                                      GUEST_CELL(PlChar_RunSpawnedActorTurnMode),
                                                      GUEST_CELL(PlChar_UpdateGarrFieldTaskMode)};
