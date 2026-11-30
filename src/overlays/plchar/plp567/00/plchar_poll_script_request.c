/* plp567: poll script request. */
#include "plp567_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScriptMomo.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CE610 */
MATCH void PlChar_RunLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotModeStepRoutines, 2, g_Self);
}

/* func_801CE654 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

/* func_801CEA00 */
MATCH void PlChar_RunPecoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPecoRouteModeStepRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnPeco.h"
