/* plp478: walk step. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.inc.c"

/* func_801CE854 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"
