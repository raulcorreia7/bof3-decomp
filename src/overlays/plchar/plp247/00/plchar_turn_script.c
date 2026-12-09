/* plp247: plchar turn script. */
#include "plp247_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateGarrRouteMode(void) {
    CALL_GUEST(g_PlCharGarrRouteStepHandlers[SELF(Actor)->header.step])();
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.inc.c"
