/* plp478: plchar turn script. */
#include "plp478_00.h"

/* func_801CE404 */
MATCH static void PlChar_RunReiRouteMode(void) {
    g_PlCharReiRouteModeRoutines[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
