/* plp467: run step script. */
#include "plp467_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CE610 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CE620 */
MATCH void PlChar_UpdatePecoRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharPecoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnPeco.inc.c"
