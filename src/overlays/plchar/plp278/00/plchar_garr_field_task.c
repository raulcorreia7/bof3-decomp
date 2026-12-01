/* plp278: garr field task. */
#include "plp278_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptGarr.h"

MATCH void PlChar_RunGarrFieldTaskMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrFieldTaskModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

MATCH void PlChar_RunGarrFieldTask(void) {
    PLCHAR_RUN_GARR_FIELD_TASK(func_801CEAE0);
}

#include "overlays/plchar/shared/PlChar_TickPauseTimer.h"

#include "overlays/plchar/shared/PlChar_FindGarrActorSlot.h"

#include "overlays/plchar/shared/PlChar_FollowerInReach.h"

#include "overlays/plchar/shared/PlChar_CheckFacingFollower.h"

MATCH void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.h"
