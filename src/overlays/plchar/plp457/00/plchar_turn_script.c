/* plp457: plchar turn script. */
#include "plp457_00.h"

/* func_801CE404 */
MATCH static void PlChar_RunReiRouteMode(void) {
    D_801CF900[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
