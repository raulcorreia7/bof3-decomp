/* plp467: plchar turn script. */
#include "plp467_00.h"
#include "engine/game/00/game_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateReiRouteMode(void) {
    g_PlCharReiRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
