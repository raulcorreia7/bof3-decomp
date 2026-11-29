#include "engine/game/00/game_00.h"

/* func_8019D9C0 */
/* Starts the eight dust puffs at the actor with random velocities. */
MATCH void Actor_ShatterStartDust(void) {
    Actor* work;
    s32*   dst;
    s32    count;
    s32*   dst2;

    dst        = MEM_PTR(s32, 0x800E4D44u);
    count      = 0;
    dst2       = MEM_PTR(s32, 0x800E4D5Cu);
    D_800E4D40 = 0x40;
    D_800E4D42 = 0;
loop:
    work        = SELF(Actor);
    *dst        = work->pos.x.fixed;
    *(dst2 - 5) = work->pos.y.fixed;
    /* The third coord word follows y.fixed with no named field. */
    *(dst2 - 4) = ((s32*)&work->pos.x.fixed)[2];
    count += 1;
    *(dst2 - 2) = RANDOM_MASK(0xFF) - 0x80;
    *(dst2 - 1) = RANDOM_MASK(0xFF) - 0x80;
    *dst2       = RANDOM_MASK(0x7F);
    VectorNormal((VECTOR*)(dst + 4), (VECTOR*)(dst + 4));
    *dst2 = *dst2 << 9;
    dst += 8;
    dst2 += 8;
    if (((count & BYTE_MASK)) < 8U) {
        goto loop;
    }
}
