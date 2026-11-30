/* plp478: plchar turn script. */
#include "plp478_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CE404 */
MATCH void PlChar_RunReiRouteMode(void) {
    g_PlCharReiRouteModeRoutines[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
