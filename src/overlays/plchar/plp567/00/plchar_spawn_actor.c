/* plp567: plchar spawn actor. */
#include "plp567_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0704 */
/* func_801D0748 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0748 */

/* D_801D078C */
Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScriptMomo, Actor_EndRoute};

/* D_801D0798 */
Callback g_PlCharLinkSlotStepHandlers[3]  = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
/* D_801D07A4 */
Callback g_PlCharPecoRouteStepHandlers[3] = {PlChar_StartTurnPeco, PlChar_RunStepScript, PlChar_RunAnimation};
/* D_801D07B0 */
Callback g_PlCharPersonalActionStepHandlers[2]    = {PlChar_RunPersonalActionSubMode, PlChar_RunFacingTurnSubMode};
/* D_801D07B8 */
Callback g_PlCharPersonalActionSubStepHandlers[5] = {PlChar_FaceFreeDirection, PlChar_RunPersonalAction,
                                                     PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
                                                     PlChar_ClearSlotRefIfUnused};
/* D_801D07CC */
Callback g_PlCharFacingTurnSubStepHandlers[3]     = {PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor,
                                                     PlChar_ClearModeIfUnused};

/* D_801D07D8 */
Callback g_PlCharRyuAdultRouteStepHandlers[3] = {PlChar_StartNearestFacingTurn, PlChar_RunStepScriptRyuAdult,
                                                 Actor_EndRoute};

/* D_801D07E4 */
Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_WalkStep, PlChar_RunFacingInteract, PlChar_AdvanceScript};
/* D_801D07F0 */
Callback g_PlCharRouteModeHandlers[3]        = {PlChar_UpdateMomoRouteMode, PlChar_UpdatePecoRouteMode,
                                                PlChar_UpdateRyuAdultRouteMode};
/* D_801D07FC */
Callback g_PlCharCharacterModeHandlers[3]    = {PlChar_UpdateLinkSlotMode, PlChar_RunPersonalActionMode,
                                                PlChar_RunWalkInteractMode};
