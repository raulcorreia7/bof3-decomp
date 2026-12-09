#include "engine/game/00/game_00.h"

/* D_80195F0C */
char g_AreaActionFindFormat[4] = "%d";

/* D_80195F10 */
AreaActionStepHandlers g_AreaActionAltStepHandlers = {
    GUEST_CELL(AreaAction_RollAltStep), GUEST_CELL(AreaAction_ShowSmallZenny), GUEST_CELL(AreaAction_ShowLargeZenny),
    GUEST_CELL(AreaAction_End),         GUEST_CELL(AreaAction_WaitMessage),
};
