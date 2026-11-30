/* plp267: plchar run step script. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CEE08 */
MATCH void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CEE28 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeStepRoutines, 2, g_Self);
}

/* func_801CEE6C */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeRoutines, 3, g_Self);
}

MATCH void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801CF99C, PlChar_ProbeFacingClearance);
}

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
