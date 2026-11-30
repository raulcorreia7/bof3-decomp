/* plp015: plchar advance facing turn. */
#include "plp015_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CF70C */
MATCH void PlChar_RunLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotModeStepRoutines, 2, g_Self);
}

/* func_801CF750 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

/* func_801CFAFC */
MATCH void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeRoutines[SELF(Actor)->unk_2C]();
}

/* func_801CFB40 */
MATCH void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeRoutines[SELF(Actor)->unk_2C]();
}
