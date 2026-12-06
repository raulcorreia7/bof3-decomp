/* plp056: spawn actor. */
#include "plp056_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF12C */
MATCH void PlChar_UpdateMomoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharMomoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
