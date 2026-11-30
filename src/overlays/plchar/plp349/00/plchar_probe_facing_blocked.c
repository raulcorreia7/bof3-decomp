/* plp349: probe facing blocked. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/Char_ProbeFacingBlocked.h"
CHAR_DEFINE_PROBE_FACING_BLOCKED(func_801CF184);

/* func_801CF328 */
MATCH void PlChar_RunReiRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharReiRouteModeStepRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
