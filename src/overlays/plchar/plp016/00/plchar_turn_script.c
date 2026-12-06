/* plp016: plchar turn script. */
#include "plp016_00.h"
#include "engine/game/00/game_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateRyuRouteMode(void) {
    g_PlCharRyuRouteModeStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnRyu.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyu.h"

/* func_801CE72C */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingInteract.h"
