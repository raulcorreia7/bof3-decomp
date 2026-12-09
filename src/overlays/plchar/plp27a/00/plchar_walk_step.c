/* plp27a: walk step. */
#include "plp27a_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CEE30 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"
