/* plp678: probe facing clearance. */
#include "plp678_00.h"

/* func_801CF348 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801CF4AC */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.inc.c"
