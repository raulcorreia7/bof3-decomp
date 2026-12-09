#include "engine/game/00/game_00.h"

/* D_80195F0C */
char g_AreaActionFindFormat[4] = "%d";

/* D_80195F10 */
AreaActionStepHandlers g_AreaActionAltStepHandlers = {
    GUEST_FN(AreaAction_RollAltStep), GUEST_FN(AreaAction_ShowSmallZenny), GUEST_FN(AreaAction_ShowLargeZenny),
    GUEST_FN(AreaAction_End),         GUEST_FN(AreaAction_WaitMessage),
};
