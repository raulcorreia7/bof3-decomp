#include "engine/game/00/game_00.h"

/* D_80195ED4 */
AreaActionStepHandlers g_AreaActionStepHandlers = {
    GUEST_CELL(AreaAction_RollStep), GUEST_CELL(AreaAction_ShowSmallZenny), GUEST_CELL(AreaAction_ShowLargeZenny),
    GUEST_CELL(AreaAction_End),      GUEST_CELL(AreaAction_WaitMessage),
};

/* D_80195EE8 */
static u8 s_gap_80195EE8[4] = {0};
