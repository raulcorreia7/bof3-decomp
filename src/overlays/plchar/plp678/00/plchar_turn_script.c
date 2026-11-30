/* plp678: plchar turn script. */
#include "plp678_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CE404 */
MATCH void PlChar_RunPecoRouteMode(void) {
    g_PlCharPecoRouteModeRoutines[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
