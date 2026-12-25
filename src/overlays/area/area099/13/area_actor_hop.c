/* area099: a second object, set off by its own .rodata. */
#define FAKE_DECL_SELF_VOLATILE
#include "area099_13.h"
#include "platform/seams.h"

/* func_801F2E9C */
MATCH void Area_HopStart(void) {
    Actor* work;

    SELF(Actor)->timer       = 0;
    SELF(Actor)->param.value = 3;
    SELF(Actor)->counter     = Seam_SafeDiv(16, g_RouteSpeedScale[3]);
    work                     = SELF(Actor);
    work->vel.x              = Seam_SafeDiv(0x20000, work->counter * 4);
    work->vel.y              = Seam_SafeDiv(-0x18000, work->counter * 4);
    work->vel.z              = 0x4200;
    SELF(Actor)->counter     = 0xE;
    SELF(Actor)->vars[1]     = 1;
    g_Game.current->u.field.slide_counter -= 2;
}
