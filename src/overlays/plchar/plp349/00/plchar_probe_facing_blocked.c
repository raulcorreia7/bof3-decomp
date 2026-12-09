/* plp349: probe facing blocked. */
#include "plp349_00.h"

#include "overlays/plchar/shared/PlChar_CheckFacingBlocked.inc.c"
PLCHAR_DEFINE_CHECK_FACING_BLOCKED(func_801CF184);

/* func_801CF328 */
MATCH void PlChar_UpdateReiRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharReiRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
