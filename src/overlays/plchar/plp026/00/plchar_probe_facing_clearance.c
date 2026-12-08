/* plp026: probe facing clearance. */
#include "plp026_00.h"

/* func_801D0868 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801D09CC */
/* func_801D0A10 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0A10 */

/* D_801D0A54 */
Callback g_PlCharRyuRouteModeStepHandlers[3] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu, Actor_EndRoute};

/* D_801D0A60 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_StartFacingInteract, PlChar_RunFacingInteract,
                                                PlChar_AdvanceScript};

/* D_801D0A6C */
Callback g_PlCharGarrRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptGarr, Actor_EndRoute};

/* D_801D0A78 */
Callback g_PlCharGarrFieldTaskStepHandlers[2]     = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};
/* D_801D0A80 */
Callback g_PlCharPecoRouteStepHandlers[3]         = {PlChar_StartTurnPeco, PlChar_RunStepScript, PlChar_RunAnimation};
/* D_801D0A8C */
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
/* D_801D0A94 */
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction,
                                                     PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
                                                     PlChar_ClearSlotRefIfUnused};
/* D_801D0AA8 */
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor,
                                                     PlChar_ClearModeIfUnused};
/* D_801D0AB4 */
Callback g_PlCharRouteModeHandlers[3]             = {PlChar_UpdateRyuRouteMode, PlChar_UpdateGarrRouteMode,
                                                     PlChar_UpdatePecoRouteMode};
/* D_801D0AC0 */
Callback g_PlCharCharacterModeHandlers[3]         = {PlChar_RunWalkInteractMode, PlChar_UpdateGarrFieldTaskMode,
                                                     PlChar_RunPersonalActionMode};
