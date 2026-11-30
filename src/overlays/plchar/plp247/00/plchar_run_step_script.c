/* plp247: plchar run step script. */
#include "plp247_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH static void func_801CEE08(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CEE18 */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.h"
