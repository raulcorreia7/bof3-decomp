/* area099: a second object, set off by its own .rodata. */
#define FAKE_DECL_SELF_VOLATILE
#include "area099_13.h"

/* func_801F2E9C */
MATCH static void Area_HopStart(void) {
    Actor* work;

    SELF(Actor)->timer        = 0;
    SELF(Actor)->param.unk_0B = 3;
    SELF(Actor)->unk_0A       = 16 / g_RouteSpeedScale[3];
    work                      = SELF(Actor);
    work->vel.x               = 0x20000 / (work->unk_0A * 4);
    work->vel.y               = -0x18000 / (work->unk_0A * 4);
    work->vel.z               = 0x4200;
    SELF(Actor)->unk_0A       = 0xE;
    SELF(Actor)->work[1]      = 1;
    g_Game.current->u.field.unk_122 -= 2;
}
