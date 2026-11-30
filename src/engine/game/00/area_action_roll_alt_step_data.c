#include "engine/game/00/game_00.h"

char D_80195F0C[4] = "%d";

StepHandlers5 g_AreaActionAltStepHandlers = {
    AreaAction_RollAltStep, AreaAction_FindSmall, AreaAction_FindLarge, AreaAction_End, AreaAction_WaitMessage,
};
