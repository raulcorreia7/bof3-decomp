/* plp567: walk step. */
#include "plp567_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.h"

/* func_801CFCDC */
MATCH static void PlChar_RunWalkProbeMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkProbeModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
