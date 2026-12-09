#include "engine/game/00/game_00.h"

/* D_80195F44 */
AreaActionFadeStepHandlers g_AreaActionFadeStepHandlers = {
    GUEST_FN(AreaAction_RollFade), GUEST_FN(AreaAction_ShowFind),        GUEST_FN(AreaAction_ShowFind),
    GUEST_FN(AreaAction_ShowFind), GUEST_FN(AreaAction_WaitMessageFade), GUEST_FN(AreaAction_Fade),
};
