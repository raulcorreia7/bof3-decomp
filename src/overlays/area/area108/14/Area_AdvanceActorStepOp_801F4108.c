#include "area108_14.h"

/* func_801F4108 */
MATCH s32 Area_AdvanceActorStepOp_801F4108(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->header.step++;
}
