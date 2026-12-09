/* plp026: plchar turn script. */
#include "plp026_00.h"
#include "menu/save_data.h"

/* func_801CE404 */
MATCH void PlChar_UpdateRyuRouteMode(void) {
    CALL_GUEST(g_PlCharRyuRouteModeStepHandlers[SELF(Actor)->header.step])();
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_RyuTurnScript.inc.c"

/* func_801CE72C */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingInteract.inc.c"
