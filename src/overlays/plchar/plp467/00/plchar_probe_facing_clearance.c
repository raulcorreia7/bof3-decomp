/* plp467: probe facing clearance. */
#include "plp467_00.h"

/* func_801CF564 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801CF6C8 */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.inc.c"
