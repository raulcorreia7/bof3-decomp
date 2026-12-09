/* plp034: run step script. */
#include "plp034_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801D025C */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801D026C */
/* func_801D02B0 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D02B0 */

/* D_801D02F4 */
GuestCallback g_PlCharRyuRouteModeStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnRyu),
                                                     GUEST_CELL(PlChar_RunStepScriptRyu), GUEST_CELL(Actor_EndRoute)};

/* D_801D0300 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {
    GUEST_CELL(PlChar_StartFacingInteract), GUEST_CELL(PlChar_RunFacingInteract), GUEST_CELL(PlChar_AdvanceScript)};

/* D_801D030C */
GuestCallback g_PlCharTeepoRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScriptTeepo),
                                                   GUEST_CELL(Actor_EndRoute)};

/* D_801D0318 */
GuestCallback g_PlCharPersonalActionStepHandlers[2]    = {GUEST_CELL(PlChar_RunPersonalActionSubMode),
                                                          GUEST_CELL(PlChar_RunFacingTurnSubMode)};
/* D_801D0320 */
GuestCallback g_PlCharPersonalActionSubStepHandlers[5] = {
    GUEST_CELL(func_801CF3C0), GUEST_CELL(PlChar_RunPersonalAction), GUEST_CELL(PlChar_AdvancePaletteScript),
    GUEST_CELL(PlChar_StartFacingScript), GUEST_CELL(PlChar_ClearSlotRefIfUnused)};
/* D_801D0334 */
GuestCallback g_PlCharFacingTurnSubStepHandlers[3] = {GUEST_CELL(func_801CFC7C), GUEST_CELL(PlChar_UpdateLinkedFacing),
                                                      GUEST_CELL(PlChar_ClearPanelModeIfUnused)};

/* D_801D0340 */
GuestCallback g_PlCharReiRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurnRei), GUEST_CELL(PlChar_RunStepScript),
                                                 GUEST_CELL(Actor_EndRoute)};

/* D_801D034C */
GuestCallback g_PlCharRouteModeHandlers[3]     = {GUEST_CELL(PlChar_UpdateRyuRouteMode),
                                                  GUEST_CELL(PlChar_UpdateTeepoRouteMode),
                                                  GUEST_CELL(PlChar_UpdateReiRouteMode)};
/* D_801D0358 */
GuestCallback g_PlCharCharacterModeHandlers[3] = {GUEST_CELL(PlChar_RunWalkInteractMode),
                                                  GUEST_CELL(PlChar_RunPersonalActionMode),
                                                  GUEST_CELL(PlChar_ClearFieldMode)};
