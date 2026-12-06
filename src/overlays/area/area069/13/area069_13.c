/* area069: one source file; the bytes show no boundary inside this image. */
#include "area069_13.h"

/* func_801F2C04 */
MATCH static s32 Area_UpdateGlideStep(void) {
    SYS_DISPATCH_BYTE(D_801F3DF0, SELF(Actor)->vars[1]);
}

MATCH void func_801F2C48(void) {
    SELF(Actor)->counter = 0x40;
    SELF(Actor)->vars[1] = 1;
    g_Game.current->u.field.unk_122 -= 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideActorStep.inc.c"

MATCH void func_801F2C88(void) {
    AREA_SLIDE_ACTOR_STEP(D_801F3DF0);
}
