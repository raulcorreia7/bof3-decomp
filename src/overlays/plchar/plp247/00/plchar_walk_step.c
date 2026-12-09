/* plp247: walk step. */
#include "plp247_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.inc.c"

/* func_801CF04C */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"
