/* plp267: plchar turn script. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateGarrRouteMode(void) {
    g_PlCharGarrRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.inc.c"
