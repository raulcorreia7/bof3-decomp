#include "engine/game/00/game_00.h"

/* func_801ACEBC */
MATCH void AreaAction_RunSteps(void) {
    Actor*                 work;
    AreaActionStepRoutines table;

    work  = SELF(Actor);
    table = g_AreaActionStepRoutines;
    table.steps[work->unk_04]();
}
