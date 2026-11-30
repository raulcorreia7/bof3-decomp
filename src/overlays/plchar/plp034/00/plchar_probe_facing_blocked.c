/* plp034: probe facing blocked. */
#include "plp034_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/Char_ProbeFacingBlocked.h"
CHAR_DEFINE_PROBE_FACING_BLOCKED(func_801CFEAC);

/* func_801D0050 */
MATCH static void PlChar_RunReiRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharReiRouteModeHandlers, 2, g_Self);
}

MATCH static void PlChar_StartTurnRei(void) {
    CHAR_START_TURN(CHARACTER_FACING_BACK, CHARACTER_FACING_AWAY);
}
