/* plp467: plchar turn script. */
#include "plp467_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateReiRouteMode(void) {
    CALL_GUEST(g_PlCharReiRouteStepHandlers[SELF(Actor)->header.step])();
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
