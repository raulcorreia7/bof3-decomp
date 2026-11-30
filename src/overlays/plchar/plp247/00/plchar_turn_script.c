/* plp247: plchar turn script. */
#include "plp247_00.h"

/* func_801CE404 */
MATCH static void PlChar_RunGarrRouteMode(void) {
    g_PlCharGarrRouteModeRoutines[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.h"
