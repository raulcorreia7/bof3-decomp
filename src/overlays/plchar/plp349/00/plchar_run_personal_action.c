/* plp349: run personal action. */
#include "plp349_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptTeepo.inc.c"

/* func_801CE610 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CE654 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

MATCH void func_801CE698(void) {
#define PLCHAR_ACTION_CHECK_FN func_801CF184
#include "overlays/plchar/shared/PlChar_StartPersonalActionBody.inc.c"
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"
