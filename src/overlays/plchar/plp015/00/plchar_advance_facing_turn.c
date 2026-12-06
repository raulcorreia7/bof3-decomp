/* plp015: plchar advance facing turn. */
#include "plp015_00.h"

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.h"

/* func_801CF70C */
MATCH void PlChar_UpdateLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotStepHandlers, step, g_Self);
}

/* func_801CF750 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

#include "overlays/plchar/shared/PlChar_ClaimLinkSlot.h"

#include "overlays/plchar/shared/PlChar_PollScriptRequest.h"

/* func_801CFAFC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterRouteMode.h"

/* func_801CFB40 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterMode.h"

Callback g_PlCharRyuRouteModeStepHandlers[3] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu, Actor_EndRoute};

Callback g_PlCharWalkInteractStepHandlers[3] = {PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

Callback g_PlCharNinaRouteStepHandlers[3] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

Callback g_PlCharSpawnedActorTurnStepHandlers[2] = {PlChar_StartSpawnedActorTurn, PlChar_ClearModeIfSlotFree};

Callback g_PlCharMomoRouteStepHandlers[3] = {PlChar_StartTurnMomo, PlChar_AdvanceFacingTurn, Actor_EndRoute};

Callback g_PlCharLinkSlotStepHandlers[3]  = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot, PlChar_PollScriptRequest};
Callback g_PlCharRouteModeHandlers[3]     = {PlChar_UpdateRyuRouteMode, PlChar_UpdateNinaRouteMode, PlChar_UpdateMomoRouteMode};
Callback g_PlCharCharacterModeHandlers[3] = {PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode, PlChar_UpdateLinkSlotMode};
