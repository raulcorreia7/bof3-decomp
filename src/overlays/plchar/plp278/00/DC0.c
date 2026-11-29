/* plp278: one object of the overlay link; its role is not known yet. */
#include "plp278_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

MATCH void func_801CF1C0(void) {
    CHAR_RUN_FACING_PROBE()
}

#include "overlays/plchar/shared/PlChar_AdvanceScript.h"
