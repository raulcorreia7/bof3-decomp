#include "game_00.h"

char D_80195F0C[4] = "%d";

AreaActionAltStepRoutines g_AreaActionAltStepRoutines = {
    AreaAction_RollAltStep,
    AreaAction_FindSmall,
    AreaAction_FindLarge,
    AreaAction_End,
    AreaAction_WaitMessage,
};
