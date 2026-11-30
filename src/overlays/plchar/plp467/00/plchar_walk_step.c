/* plp467: walk step. */
#include "plp467_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.h"

/* func_801CF8FC */
MATCH void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeStepRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
