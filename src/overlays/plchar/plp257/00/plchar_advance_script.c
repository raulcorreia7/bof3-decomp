/* plp257: advance script. */
#include "plp257_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

/* func_801CF7BC */
MATCH void PlChar_RunFacingProbe(void) {
    CHAR_RUN_FACING_PROBE()
}

#include "overlays/plchar/shared/PlChar_AdvanceScript.h"
