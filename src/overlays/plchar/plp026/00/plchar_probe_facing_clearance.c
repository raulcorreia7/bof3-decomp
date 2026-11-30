/* plp026: probe facing clearance. */
#include "plp026_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801D0868 */
#include "overlays/plchar/shared/PlChar_ProbeFacingClearance.h"

/* func_801D09CC */
MATCH void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeRoutines[SELF(Actor)->unk_2C]();
}

/* func_801D0A10 */
MATCH void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeRoutines[SELF(Actor)->unk_2C]();
}
