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

MATCH void func_801CF868(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF878 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801CF8BC */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}

Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptGarr, func_801B2D54};

Callback D_801CF90C[2] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

Callback g_PlCharRyuAdultRouteModeHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScript, func_801B2D54};

Callback g_PlCharWalkInteractModeHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_RunGarrRouteMode, PlChar_RunRyuAdultRouteMode, PlChar_ClearFieldMode};
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_RunGarrFieldTaskMode, PlChar_RunWalkInteractMode, func_801CF868};
