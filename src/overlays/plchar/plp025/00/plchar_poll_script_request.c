/* plp025: poll script request. */
#include "plp025_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.h"

/* func_801CFB30 */
MATCH void PlChar_RunLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotModeHandlers, 2, g_Self);
}

/* func_801CFB74 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

/* func_801CFF20 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801CFF64 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}

Callback g_PlCharRyuRouteModeStepHandlers[3] = {func_801CE448, func_801CE628, func_801B2D54};

Callback g_PlCharWalkInteractModeHandlers[3] = {func_801CE770, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, func_801B2D54};

Callback g_PlCharGarrFieldTaskModeHandlers[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

Callback g_PlCharMomoRouteModeHandlers[3] = {PlChar_StartTurnMomo, PlChar_AdvanceFacingTurn, func_801B2D54};

Callback g_PlCharLinkSlotModeHandlers[3]  = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
Callback g_PlCharRouteModeHandlers[3]     = {PlChar_RunRyuRouteMode, PlChar_RunGarrRouteMode, PlChar_RunMomoRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunWalkInteractMode, PlChar_RunGarrFieldTaskMode, PlChar_RunLinkSlotMode};
