/* The alternate action steps and rolls. */
#include "engine/game/00/game_00.h"

/* func_801AD69C */
MATCH void AreaAction_None_801AD69C(void) {
    Actor* work;

    work = (Actor*)GAME_WORK_AREA_PTR;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}

/* func_801AD6BC */
MATCH void AreaAction_RunFadeSteps(void) {
    Actor*        self;
    StepHandlers6 table;

    self  = SELF(Actor);
    table = g_AreaActionFadeStepHandlers;
    table.steps[self->work[1]]();
}
