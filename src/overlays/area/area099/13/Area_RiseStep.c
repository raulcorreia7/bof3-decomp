#include "area099_13.h"

/* func_801F2DEC */
MATCH void Area_RiseStep(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->unk_0A != 0) {
        work->pos.y.fixed -= D_801F4990[work->unk_0A & 0xF] << 11;
        work->unk_0A--;
        g_CurrentActor->unk_7E -= 2;
    } else {
        work->unk_04 = 0;
    }
}
