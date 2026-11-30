/* plp267: probe facing clearance. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

/* func_801CFB40 */
#include "overlays/plchar/shared/PlChar_ProbeFacingClearance.h"

/* func_801CFCA4 */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartNearestFacingTurn.h"
