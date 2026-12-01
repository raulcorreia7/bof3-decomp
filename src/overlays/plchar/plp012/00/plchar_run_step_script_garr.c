/* plp012: plchar run step script garr. */
#include "plp012_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptGarr.h"

/* func_801CF70C */
MATCH static void PlChar_RunGarrFieldTaskMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrFieldTaskModeHandlers, 2, g_Self);
}

/* func_801CF750 */
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

MATCH static void PlChar_RunGarrFieldTask(void) {
    PLCHAR_RUN_GARR_FIELD_TASK(func_801CFBDC);
}

/* func_801CF938 */
#include "overlays/plchar/shared/PlChar_TickPauseTimer.h"

/* func_801CF9A8 */
#include "overlays/plchar/shared/PlChar_FindGarrActorSlot.h"

/* func_801CFB0C */
#include "overlays/plchar/shared/PlChar_FollowerInReach.h"

#include "overlays/plchar/shared/PlChar_CheckFacingFollower.h"

/* func_801CFCF8 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801CFD3C */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
