/* plp267: probe facing clearance. */
#include "plp267_00.h"

/* func_801CFB40 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801CFCA4 */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartNearestFacingTurn.inc.c"
