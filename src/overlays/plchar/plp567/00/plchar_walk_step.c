/* plp567: walk step. */
#include "plp567_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.inc.c"

/* func_801CFCDC */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"
