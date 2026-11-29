#include "area047_13.h"

MATCH void func_801F2C6C(void) {
    s32 remaining;

    remaining          = SELF(Actor)->vel.x - 1;
    SELF(Actor)->vel.x = remaining;
    if (remaining == 0) {
        SELF(Actor)->vel.x = 560;
        func_801F3298();
        SELF(Actor)->header.mode += 1;
    }
}
