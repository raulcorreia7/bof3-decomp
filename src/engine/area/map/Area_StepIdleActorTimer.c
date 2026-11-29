#include "engine/game/00/game_00.h"

#define AREA_SCENE_TIMER_EXPIRED Area_UpdateIdleActor

/* func_801BC3B8 */
/* Tick the scene timer and run Area_UpdateIdleActor when it expires, else the motion update. */
MATCH void Area_StepIdleActorTimer(void) {
    Actor* work;
    u8     timer;

    work  = SELF(Actor);
    timer = work->timer;
    if (timer == 0) {
        AREA_SCENE_TIMER_EXPIRED();
        return;
    }
    work->timer = timer - 1;
    Actor_MovementUpdate();
}
