#include "area077_14.h"

/* func_801F3D24 */
MATCH void Area_LighthouseTrailFollow(void) {
    Actor* task;

    PushMatrix();
    task = SELF(Actor);
    if (task->vel.x == 0xA5) {
        D_800E5502 = 1;
    }
    if (task->vel.x >= 0x5B) {
        task->pos.x.fixed = D_80146954.x.fixed;
        task->pos.y.fixed = D_80146954.y.fixed;
        task->pos.z.fixed = D_80146954.z.fixed;
    }
    Area_LighthouseTrailPush();
    Area_LighthouseDrawTrail();
    Area_LighthouseDrawFan(MEM_PTR(s32, AREA_WORK), 128, 128, 0);
    PopMatrix();
    if (--SELF(Actor)->vel.x == 0) {
        func_80196070();
    }
}
