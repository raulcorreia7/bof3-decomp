/* plp025: garr field task. */
#include "plp025_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/Char_RunFacingProbe.h"

MATCH void PlChar_RunStepScript(void) {
    CHAR_RUN_STEP_SCRIPT(CHARACTER_FACING_AWAY, CHARACTER_FACING_BACK);
}

/* func_801CF338 */
MATCH void PlChar_RunGarrFieldTaskMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrFieldTaskModeStepRoutines, 2, g_Self);
}

/* func_801CF37C */
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

MATCH void PlChar_RunGarrFieldTask(void) {
    PLCHAR_RUN_GARR_FIELD_TASK(func_801CF808);
}

#include "overlays/plchar/shared/PlChar_TickPauseTimer.h"

/* func_801CF5D4 */
#include "overlays/plchar/shared/PlChar_FindGarrActorSlot.h"

/* func_801CF738 */
#include "overlays/plchar/shared/PlChar_FollowerInReach.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingFollower.h"

/* func_801CF924 */
MATCH void PlChar_RunMomoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharMomoRouteModeStepRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.h"
