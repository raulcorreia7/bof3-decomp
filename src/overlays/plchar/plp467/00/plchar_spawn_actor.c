/* plp467: plchar spawn actor. */
#include "plp467_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0324 */
/* func_801D0368 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0368 */

/* D_801D03AC */
Callback g_PlCharReiRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801D03B8 */
Callback g_PlCharPecoRouteStepHandlers[3]      = {PlChar_StartTurnPeco, PlChar_RunStepScriptPeco, PlChar_RunAnimation};
/* D_801D03C4 */
Callback g_PlCharPersonalActionStepHandlers[2] = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
/* D_801D03CC */
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction,
                                                     PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
                                                     PlChar_ClearSlotRefIfUnused};
/* D_801D03E0 */
Callback g_PlCharFacingTurnSubStepHandlers[3] = {func_801CF180, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

/* D_801D03EC */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

/* D_801D03F8 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
/* D_801D0404 */
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateReiRouteMode, PlChar_UpdatePecoRouteMode,
                                                PlChar_UpdateRyuAdultRouteMode};
/* D_801D0410 */
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_ClearFieldMode, PlChar_RunPersonalActionMode,
                                                PlChar_RunWalkInteractMode};
