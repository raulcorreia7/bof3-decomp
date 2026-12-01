/* plp278: plchar turn script. */
#include "plp278_00.h"

MATCH void PlChar_RunGarrRouteMode(void) {
    g_PlCharGarrRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.h"
