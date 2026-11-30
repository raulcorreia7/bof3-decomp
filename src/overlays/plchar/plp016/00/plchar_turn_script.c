/* plp016: plchar turn script. */
#include "plp016_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CE404 */
MATCH void PlChar_RunRyuRouteMode(void) {
    g_PlCharRyuRouteModeStepRoutines[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/func_801CE448.h"

#include "overlays/plchar/shared/func_801CE628.h"

/* func_801CE72C */
MATCH void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/func_801CE770.h"
