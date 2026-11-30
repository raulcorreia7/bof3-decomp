/* plp349: probe facing blocked. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_ProbeFacingBlocked.h"
CHAR_DEFINE_PROBE_FACING_BLOCKED(func_801CF184);

/* func_801CF328 */
MATCH static void PlChar_RunReiRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharReiRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
