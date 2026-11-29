#include "engine/slus/slus.h"

/* Tick the scene timer and run Area_SceneReset when it expires, else the motion update. */
MATCH void Area_SceneStepTimer(void) {
    Actor* work;
    u8     timer;

    work  = SELF(Actor);
    timer = work->timer;
    if (timer == 0) {
        Area_SceneReset();
        return;
    }
    work->timer = timer - 1;
    Actor_MovementUpdate();
}
