/* plp267: walk step. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.h"

/* func_801CFED8 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractModeHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.h"
