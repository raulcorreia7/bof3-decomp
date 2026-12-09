#include "engine/game/00/game_00.h"

/* D_80195ED4 */
AreaActionStepHandlers g_AreaActionStepHandlers = {
    GUEST_FN(AreaAction_RollStep), GUEST_FN(AreaAction_ShowSmallZenny), GUEST_FN(AreaAction_ShowLargeZenny),
    GUEST_FN(AreaAction_End),      GUEST_FN(AreaAction_WaitMessage),
};

/* D_80195EE8 */
static u8 s_gap_80195EE8[4] = {0};
