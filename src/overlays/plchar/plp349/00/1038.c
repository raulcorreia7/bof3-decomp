/* plp349: one object of the overlay link; its role is not known yet. */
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

MATCH void func_801CF564(void) {
    D_801CF62C[SELF(Actor)->unk_2C]();
}

MATCH void func_801CF5A8(void) {
    D_801CF638[SELF(Actor)->unk_2C]();
}
