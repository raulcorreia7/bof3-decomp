/* plp27a: plchar. */
#include "plp27a_00.h"

MATCH void PlChar_RunGarrRouteMode(void) {
    D_801CF900[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
