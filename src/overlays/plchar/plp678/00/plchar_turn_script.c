/* plp678: plchar turn script. */
#include "plp678_00.h"
#include "engine/game/00/game_00.h"

/* func_801CE404 */
MATCH void PlChar_RunPecoRouteMode(void) {
    g_PlCharPecoRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
