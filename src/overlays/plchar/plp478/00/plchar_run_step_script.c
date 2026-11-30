/* plp478: run step script. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH static void func_801CE610(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CE620 */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.h"
