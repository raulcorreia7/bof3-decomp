/* plp349: run personal action. */
#include "plp349_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptTeepo.inc.c"

/* func_801CE610 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CE654 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

MATCH void func_801CE698(void) {
    PLCHAR_START_PERSONAL_SWING(func_801CF184);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"
