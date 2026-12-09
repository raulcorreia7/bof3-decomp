/* plp578: plchar turn script. */
#include "plp578_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateMomoRouteMode(void) {
    CALL_GUEST(g_PlCharMomoRouteStepHandlers[SELF(Actor)->header.step])();
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.inc.c"
