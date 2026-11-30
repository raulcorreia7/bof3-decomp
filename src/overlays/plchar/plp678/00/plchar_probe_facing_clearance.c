/* plp678: probe facing clearance. */
#include "plp678_00.h"
#include "engine/game/00/game_00.h"

/* func_801CF348 */
#include "overlays/plchar/shared/PlChar_ProbeFacingClearance.h"

/* func_801CF4AC */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.h"
