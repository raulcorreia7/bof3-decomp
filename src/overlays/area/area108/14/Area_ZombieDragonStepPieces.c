#include "area108_14.h"

/* func_801F34B8 */
MATCH void Area_ZombieDragonStepPieces(void) {
    u8*            dst;
    AreaTransform* state;
    u16*           base;
    u16            phase;
    u16            step;
    u16            speed;
    u16            t0;
    u16            t1;
    u16            t2;
    s32            count;
    u8*            src;
    /* FAKE: volatile fixes the load order; the last store goes through base. */
    volatile u16*  work;

    src   = g_PartyActors[1].script;
    dst   = AREA108_VERTEX_DST;
    state = AREA108_STATE_BASE;
    count = 0;
    work  = AREA108_STATE_OFFSET;
    for (;; work += 12) {
        phase         = work[4];
        step          = work[2];
        work[4]       = phase + 1;
        state->base_x = state->base_x + step;
        t0            = work[-1];
        speed         = work[3];
        t1            = work[0];
        t2            = work[4];
        work[-1]      = t0 + speed;
        base          = (u16*)work;
        *base         = t1 + t2;
        Area_ZombieDragonTurnPiece(dst, src, state);
        dst += 0x28;
        src += 0x28;
        state++;
        count += 1;
        if ((count & BYTE_MASK) >= 0x37u) {
            break;
        }
    }
}
