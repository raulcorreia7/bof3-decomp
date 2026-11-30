/* plp257: plchar turn script. */
#include "plp257_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CE404 */
MATCH void PlChar_RunGarrRouteMode(void) {
    g_PlCharGarrRouteModeRoutines[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.h"
