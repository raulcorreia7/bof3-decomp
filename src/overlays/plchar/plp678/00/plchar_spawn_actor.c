/* plp678: plchar spawn actor. */
#include "plp678_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingCell.h"

/* func_801D0108 */
MATCH static void PlChar_RunNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteModeHandlers, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnNinaAdult.h"
