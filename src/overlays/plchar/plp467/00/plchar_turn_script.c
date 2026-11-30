/* plp467: plchar turn script. */
#include "plp467_00.h"
#include "engine/game/00/game_00.h"

/* func_801CE404 */
MATCH static void PlChar_RunReiRouteMode(void) {
    g_PlCharReiRouteModeHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
