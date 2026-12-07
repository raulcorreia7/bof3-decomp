/* plp27a: spawn actor. */
#include "plp27a_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"
#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF858 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH static void func_801CF868(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF878 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterRouteMode.h"

/* func_801CF8BC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterMode.h"

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptGarr, Actor_EndRoute};

Callback D_801CF90C[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateGarrRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_ClearFieldMode};
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_UpdateGarrFieldTaskMode, PlChar_RunWalkInteractMode, func_801CF868};
