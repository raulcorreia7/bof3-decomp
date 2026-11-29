#include "engine/game/00/game_00.h"

/* func_801AD69C */
MATCH void AreaAction_None_801AD69C(void) {
    Actor* work;

    work = (Actor*)GAME_WORK_AREA_PTR;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}
