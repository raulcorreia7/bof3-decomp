#include "area168_13.h"

/* func_801F2CE0 */
MATCH void Area_MainHallBeamDraw(void) {
    Actor* actor;
    u8     i;
    s32    z;

    SELF(Actor)->unk_06 = 0;
    actor               = SELF(Actor);
    actor->unk_18       = TO_COORD(16);
    actor->vel.x        = TO_COORD(16);
    actor->pos.z.fixed  = 0;
    for (i = 0; i < 3; i++) {
        Actor* work   = SELF(Actor);
        work->vel.y   = D_801F4B44[i].from;
        work->unk_1C  = D_801F4B44[i].to;
        z             = TO_COORD(COORD_INT(work->pos.z) + 128);
        work->gravity = z;
        work->vel.z   = z;
        Area_MainHallDrawBeamSegment(&work->vel.x, &work->unk_18);
    }
    if (SYS_TestFlag(g_SceneEventFlags, 145) != 0) {
        SELF(Actor)->header.mode = 2;
    }
}
