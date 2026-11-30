/* plp457: poll script request. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptMomo.h"

/* func_801CE82C */
MATCH static void PlChar_RunLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotModeHandlers, 2, g_Self);
}

/* func_801CE870 */
MATCH static void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

/* func_801CEC1C */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartNearestFacingTurn.h"
