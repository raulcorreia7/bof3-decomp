#include "engine/game/00/game_00.h"

/* D_80195F44 */
AreaActionFadeStepHandlers g_AreaActionFadeStepHandlers = {
    GUEST_CELL(AreaAction_RollFade), GUEST_CELL(AreaAction_ShowFind),        GUEST_CELL(AreaAction_ShowFind),
    GUEST_CELL(AreaAction_ShowFind), GUEST_CELL(AreaAction_WaitMessageFade), GUEST_CELL(AreaAction_Fade),
};
