/* plp034: run personal action. */
#include "plp034_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptTeepo.inc.c"

/* func_801CF338 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CF37C */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

MATCH void func_801CF3C0(void) {
#define PLCHAR_ACTION_CHECK_FN func_801CFEAC
#include "overlays/plchar/shared/PlChar_StartPersonalActionBody.inc.c"
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"
