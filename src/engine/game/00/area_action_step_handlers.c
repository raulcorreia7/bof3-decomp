#include "game_00.h"

StepHandlers5 g_AreaActionStepHandlers = {
    AreaAction_RollStep, AreaAction_FindSmall, AreaAction_FindLarge, AreaAction_End, AreaAction_WaitMessage,
};

static u8 s_gap_80195EE8[4] = {0};
