/* plp457: walk step. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.inc.c"

/* func_801CEE50 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"
