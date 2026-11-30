/* plp578: poll script request. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptMomo.h"

/* func_801CE610 */
MATCH static void PlChar_RunLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotModeRoutines, 2, g_Self);
}

/* func_801CE654 */
MATCH static void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

/* func_801CEA00 */
MATCH static void PlChar_RunRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.h"
