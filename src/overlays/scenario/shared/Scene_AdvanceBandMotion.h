#ifndef SCENARIO_SCENE_ADVANCE_BAND_MOTION_H
#define SCENARIO_SCENE_ADVANCE_BAND_MOTION_H

/* Runs one frame of the scene band. A statement macro: the declarations must start the function body. */
/* func_801F8BC4 (scena15), func_801F8F4C (scena15) */
#define SCENE_ADVANCE_BAND_MOTION(ADD, PROJECT)       \
    MATRIX matrix;                                    \
    Actor* work;                                      \
    Actor* actor;                                     \
    u8     timer;                                     \
                                                      \
    work        = g_Self;                             \
    work->vel.x = work->vel.x ADD work->long_work[0]; \
    work->vel.y = work->vel.y ADD work->long_work[1]; \
    work->vel.z = work->vel.z ADD work->gravity;      \
                                                      \
    Camera_SetMatrix(&matrix);                        \
                                                      \
    actor = g_Self;                                   \
    PROJECT(&actor->pos.x, &actor->vel);              \
                                                      \
    timer              = SELF(Actor)->timer - 1;      \
    SELF(Actor)->timer = timer;                       \
    if (timer == 0) {                                 \
        SELF(Actor)->header.mode++;                   \
    }

#endif
