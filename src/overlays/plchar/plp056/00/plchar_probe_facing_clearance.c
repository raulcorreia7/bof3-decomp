/* plp056: probe facing clearance. */
#include "plp056_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801D066C */
#include "overlays/plchar/shared/PlChar_ProbeFacingClearance.h"

/* func_801D07D0 */
MATCH void PlChar_RunCharacterRouteMode(void) {
    D_801D08BC[SELF(Actor)->unk_2C]();
}

/* func_801D0814 */
MATCH void PlChar_RunCharacterMode(void) {
    D_801D08C8[SELF(Actor)->unk_2C]();
}
