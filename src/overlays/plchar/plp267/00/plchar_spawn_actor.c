/* plp267: plchar spawn actor. */
#include "plp267_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0900 */
/* func_801D0944 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0944 */

/* D_801D0988 */
Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr, Actor_EndRoute};

/* D_801D0994 */
Callback g_PlCharGarrFieldTaskStepHandlers[2]     = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};
/* D_801D099C */
Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurn, PlChar_RunStepScript, PlChar_RunAnimation};
/* D_801D09A8 */
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
/* D_801D09B0 */
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction,
                                                     PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
                                                     PlChar_ClearSlotRefIfUnused};
/* D_801D09C4 */
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor,
                                                     PlChar_ClearModeIfUnused};

/* D_801D09D0 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScriptRyuAdult,
                                                 Actor_EndRoute};

/* D_801D09DC */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
/* D_801D09E8 */
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateGarrRouteMode, PlChar_UpdatePecoRouteMode,
                                                PlChar_UpdateRyuAdultRouteMode};
/* D_801D09F4 */
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_UpdateGarrFieldTaskMode, PlChar_RunPersonalActionMode,
                                                PlChar_RunWalkInteractMode};
