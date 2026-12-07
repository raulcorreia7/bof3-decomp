/* plp012: plchar run step script garr. */
#include "plp012_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptGarr.inc.c"

/* func_801CF70C */
MATCH void PlChar_UpdateGarrFieldTaskMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrFieldTaskStepHandlers, step, g_Self);
}

/* func_801CF750 */
static s8  PlChar_FindGarrActorSlot(void);
static s32 PlChar_FollowerInReach(u8 index);

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

MATCH void PlChar_RunGarrFieldTask(void) {
    PLCHAR_RUN_GARR_FIELD_TASK(func_801CFBDC);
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

Callback g_PlCharRyuRouteModeStepHandlers[3] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr, Actor_EndRoute};

Callback g_PlCharGarrFieldTaskStepHandlers[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};
Callback g_PlCharRouteModeHandlers[3]         = {PlChar_UpdateRyuRouteMode, PlChar_UpdateNinaRouteMode, PlChar_UpdateGarrRouteMode};
Callback g_PlCharCharacterModeHandlers[3]     = {PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode, PlChar_UpdateGarrFieldTaskMode};
