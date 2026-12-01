/* plp025: garr field task. */
#include "plp025_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

MATCH void PlChar_RunStepScript(void) {
    CHAR_RUN_STEP_SCRIPT(CHARACTER_FACING_AWAY, CHARACTER_FACING_BACK);
}

MATCH void PlChar_RunGarrFieldTaskMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrFieldTaskModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

MATCH void PlChar_RunGarrFieldTask(void) {
    PLCHAR_RUN_GARR_FIELD_TASK(func_801CF808);
}

#include "overlays/plchar/shared/PlChar_TickPauseTimer.h"

#include "overlays/plchar/shared/PlChar_FindGarrActorSlot.h"

#include "overlays/plchar/shared/PlChar_FollowerInReach.h"

#include "overlays/plchar/shared/PlChar_CheckFacingFollower.h"

MATCH void PlChar_RunMomoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharMomoRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.h"
