#include "engine/game/00/game_00.h"

char g_AreaActionFindFormat[4] = "%d";

StepHandlers5 g_AreaActionAltStepHandlers = {
    AreaAction_RollAltStep, AreaAction_FindSmall, AreaAction_FindLarge, AreaAction_End, AreaAction_WaitMessage,
};
