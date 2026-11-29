/* plp27a: one object of the overlay link; its role is not known yet. */
#include "plp27a_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"
#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingCell.h"

MATCH void func_801CF858(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void func_801CF868(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void func_801CF878(void) {
    D_801CF92C[SELF(Actor)->unk_2C]();
}

MATCH void func_801CF8BC(void) {
    D_801CF938[SELF(Actor)->unk_2C]();
}
