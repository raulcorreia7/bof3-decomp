/* plp349: run step script. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void func_801CF534(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void func_801CF544(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void func_801CF554(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF564 */
MATCH void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeRoutines[SELF(Actor)->unk_2C]();
}

/* func_801CF5A8 */
MATCH void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeRoutines[SELF(Actor)->unk_2C]();
}
