/* plp27a: spawn actor. */
#include "plp27a_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF858 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH static void func_801CF868(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF878 */
/* func_801CF8BC */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF8BC */

/* D_801CF900 */
GuestCallback g_PlCharGarrRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartTurn), GUEST_CELL(PlChar_RunStepScriptGarr),
                                                  GUEST_CELL(Actor_EndRoute)};

GuestCallback D_801CF90C[2] = {GUEST_CELL(PlChar_RunGarrFieldTask), GUEST_CELL(PlChar_TickPauseTimer)};

/* D_801CF914 */
GuestCallback g_PlCharRyuAdultRouteStepHandlers[3] = {GUEST_CELL(PlChar_StartFacingTurn),
                                                      GUEST_CELL(PlChar_RunStepScript), GUEST_CELL(Actor_EndRoute)};

/* D_801CF920 */
GuestCallback g_PlCharWalkInteractStepHandlers[3] = {GUEST_CELL(PlChar_WalkStep), GUEST_CELL(PlChar_RunFacingInteract),
                                                     GUEST_CELL(PlChar_AdvanceScript)};
/* D_801CF92C */
GuestCallback g_PlCharRouteModeHandlers[3]        = {GUEST_CELL(PlChar_UpdateGarrRouteMode),
                                                     GUEST_CELL(PlChar_UpdateRyuAdultRouteMode),
                                                     GUEST_CELL(PlChar_ClearFieldMode)};
/* D_801CF938 */
GuestCallback g_PlCharCharacterModeHandlers[3]    = {GUEST_CELL(PlChar_UpdateGarrFieldTaskMode),
                                                     GUEST_CELL(PlChar_RunWalkInteractMode), GUEST_CELL(func_801CF868)};
