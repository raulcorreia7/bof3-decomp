/* plp478: run step script. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CE610 */
MATCH static void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CE620 */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.h"
