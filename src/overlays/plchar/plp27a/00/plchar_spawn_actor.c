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
Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptGarr, Actor_EndRoute};

Callback D_801CF90C[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

/* D_801CF914 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CF920 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
/* D_801CF92C */
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateGarrRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                PlChar_ClearFieldMode};
/* D_801CF938 */
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_UpdateGarrFieldTaskMode, PlChar_RunWalkInteractMode, func_801CF868};
