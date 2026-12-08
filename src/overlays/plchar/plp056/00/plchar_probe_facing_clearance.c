/* plp056: probe facing clearance. */
#include "plp056_00.h"

/* func_801D066C */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801D07D0 */
/* func_801D0814 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0814 */

/* D_801D0858 */
Callback g_PlCharRyuRouteModeStepHandlers[3] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu, Actor_EndRoute};

/* D_801D0864 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_StartFacingInteract, PlChar_RunFacingInteract,
                                                PlChar_AdvanceScript};

/* D_801D0870 */
Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_AdvanceFacingTurn, Actor_EndRoute};

/* D_801D087C */
Callback g_PlCharLinkSlotStepHandlers[3]  = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
/* D_801D0888 */
Callback g_PlCharPecoRouteStepHandlers[3] = {PlChar_StartTurnPeco, PlChar_RunStepScript, PlChar_RunAnimation};
/* D_801D0894 */
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
/* D_801D089C */
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction,
                                                     PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
                                                     PlChar_ClearSlotRefIfUnused};
/* D_801D08B0 */
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor,
                                                     PlChar_ClearModeIfUnused};
/* D_801D08BC */
Callback g_PlCharRouteModeHandlers[3]             = {PlChar_UpdateRyuRouteMode, PlChar_UpdateMomoRouteMode,
                                                     PlChar_UpdatePecoRouteMode};
/* D_801D08C8 */
Callback g_PlCharCharacterModeHandlers[3]         = {PlChar_RunWalkInteractMode, PlChar_UpdateLinkSlotMode,
                                                     PlChar_RunPersonalActionMode};
