#include "area108_14.h"

/* func_801F403C */
MATCH void Area_AdvanceActorStepOp(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->header.step++;
}
