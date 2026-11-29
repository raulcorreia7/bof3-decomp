/* plp034: one object of the overlay link; its role is not known yet. */
#include "plp034_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void func_801D025C(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void func_801D026C(void) {
    D_801D034C[SELF(Actor)->unk_2C]();
}

MATCH void func_801D02B0(void) {
    D_801D0358[SELF(Actor)->unk_2C]();
}
