/* plp457: poll script request. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptMomo.inc.c"

/* func_801CE82C */
MATCH void PlChar_UpdateLinkSlotMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharLinkSlotStepHandlers, step, g_Self);
}

/* func_801CE870 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_LinkSlotRequests.inc.c"

/* func_801CEC1C */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartNearestFacingTurn.inc.c"
