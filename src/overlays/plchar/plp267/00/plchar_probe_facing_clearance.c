/* plp267: probe facing clearance. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

/* func_801CFB40 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801CFCA4 */
MATCH void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartNearestFacingTurn.inc.c"
