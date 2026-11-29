#include "engine/slus/slus.h"

#define AREA_SCENE_TIMER_EXPIRED Area_SceneReset

/* Tick the scene timer and run Area_SceneReset when it expires, else the motion update. */
MATCH void Area_SceneStepTimer(void) {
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
