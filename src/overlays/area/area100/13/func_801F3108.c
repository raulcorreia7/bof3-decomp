#include "area100_13.h"

MATCH void func_801F3108(void) {
    Actor*  actor = SELF(Actor);
    Vec3S32 pos;

    actor->gravity += 0x100000;
    actor->vel.z += actor->gravity;
    pos.x = actor->pos.x.fixed;
    pos.y = actor->pos.y.fixed;
    pos.z = actor->pos.z.fixed;
    func_801F31E8(&pos, actor->vel.z);
    if (SELF(Actor)->vel.z > 0x07FFFFFF) {
        SELF(Actor)->header.mode++;
    }
}
