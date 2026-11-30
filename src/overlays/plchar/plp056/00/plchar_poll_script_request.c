/* plp056: poll script request. */
#include "plp056_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/Char_RunFacingProbe.h"

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CF338 */
MATCH void PlChar_RunLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotModeStepRoutines, 2, g_Self);
}

/* func_801CF37C */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

/* func_801CF728 */
MATCH void PlChar_RunPecoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPecoRouteModeStepRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnPeco.h"
