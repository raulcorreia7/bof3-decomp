/* plp457: one object of the overlay link; its role is not known yet. */
#include "plp457_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScriptMomo.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

MATCH void func_801CE82C(void) {
    SYS_DISPATCH_TASK(D_801CF918, 2, g_Self);
}

MATCH void func_801CE870(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

MATCH void func_801CEC1C(void) {
    SYS_DISPATCH_TASK(D_801CF924, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartNearestFacingTurn.h"
