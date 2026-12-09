/* plp247: plchar run step script. */
#include "plp247_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CEE08 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CEE18 */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.inc.c"
