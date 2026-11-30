/* plp567: probe facing clearance. */
#include "plp567_00.h"
#include "engine/game/00/game_00.h"

/* func_801CF944 */
#include "overlays/plchar/shared/PlChar_ProbeFacingClearance.h"

/* func_801CFAA8 */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartNearestFacingTurn.h"
