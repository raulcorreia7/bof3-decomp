/* plp578: plchar turn script. */
#include "plp578_00.h"

/* func_801CE404 */
MATCH static void PlChar_RunMomoRouteMode(void) {
    g_PlCharMomoRouteModeHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.h"
