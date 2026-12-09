/* plp578: walk step. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CEC34 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"
