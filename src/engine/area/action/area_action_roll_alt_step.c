#include "engine/game/00/game_00.h"
#include "engine/area/action/AreaAction_Roll.inc.c"

/* D_80195F0C */
char g_AreaActionFindFormat[AREA_ACTION_FIND_FORMAT_SIZE] = "%d";

/* D_80195F10 */
AreaActionStepHandlers g_AreaActionAltStepHandlers = {
    AreaAction_RollAltStep, AreaAction_ShowSmallZenny, AreaAction_ShowLargeZenny,
    AreaAction_End,         AreaAction_WaitMessage,
};

/* func_801AD4DC */
MATCH void AreaAction_RollAltStep(void) {
    AreaAction_Roll(5);
}

/* The alternate action steps and rolls. */

/* func_801AD69C */
MATCH void AreaAction_ClearPending(void) {
    Actor* work;

    work = (Actor*)GAME_WORK_AREA_PTR;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}

/* func_801AD6BC */
MATCH void AreaAction_UpdateFadeSteps(void) {
    Actor*                     actor;
    AreaActionFadeStepHandlers table;

    actor = SELF(Actor);
    table = g_AreaActionFadeStepHandlers;
    SYS_DISPATCH_BYTE(table.steps, actor->vars[1]);
}
