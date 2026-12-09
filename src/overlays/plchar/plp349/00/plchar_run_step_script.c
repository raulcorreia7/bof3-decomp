/* plp349: run step script. */
#include "plp349_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CF534 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH static void func_801CF544(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH static void func_801CF554(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF564 */
/* func_801CF5A8 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF5A8 */

/* D_801CF5EC */
GuestCallback g_PlCharTeepoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnTeepo),
                                                   GUEST_CELL(PlChar_RunStepScriptTeepo), GUEST_CELL(Actor_EndRoute)};

/* D_801CF5F8 */
GuestCallback g_PlCharPersonalActionStepHandlers[2]    = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                          GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801CF600 */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(func_801CE698), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801CF614 */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {GUEST_CELL(func_801CEF54), GUEST_CELL(PlChar_UpdateLinkedFacing),
                                                      GUEST_CELL(PlChar_ClearPanelModeIfUnused)};

/* D_801CF620 */
GuestCallback g_PlCharReiRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScript),
                                                 GUEST_CELL(Actor_EndRoute)};

/* D_801CF62C */
GuestCallback g_PlCharRouteModeHandlers[3]     = {GUEST_CELL(PlChar_UpdateTeepoRouteMode),
                                                  GUEST_CELL(PlChar_UpdateReiRouteMode), GUEST_CELL(func_801CF544)};
/* D_801CF638 */
GuestCallback g_PlCharCharacterModeHandlers[3] = {GUEST_CELL(PlChar_RunPersonalActionMode),
                                                  GUEST_CELL(PlChar_ClearFieldMode), GUEST_CELL(func_801CF554)};
