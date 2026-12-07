#include "engine/game/00/game_00.h"

/* D_80195ED4 */
AreaActionStepHandlers g_AreaActionStepHandlers = {
    AreaAction_RollStep, AreaAction_FindSmall, AreaAction_FindLarge, AreaAction_End, AreaAction_WaitMessage,
};

static u8 s_gap_80195EE8[4] = {0};
