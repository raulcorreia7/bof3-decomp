#include "area098_13.h"

/* func_801F40D0 */
MATCH void Area_DeisSpawnRay(s32 unused) {
    AreaStreakSlot* slot;
    s32             speed;
    u16             angle;
    u8              i;
    u8              shade;

    slot = MEM_PTR(AreaStreakSlot, AREA_WORK);
    i    = 0;
    do {
        if (slot->active == 0) {
            slot->active     = 1;
            slot->type       = 0;
            slot->life       = 8;
            angle            = RANDOM_MASK(0xFFF);
            speed            = (RANDOM_MASK(0xFFF) << 5) + 0x10000;
            shade            = speed / 0x300;
            slot->tail_shade = shade;
            slot->head_shade = shade;
            slot->tail.vx    = SELF(Actor)->pos.x.fixed + FIXED_MUL(speed, rcos(angle));
            slot->head.vx    = slot->tail.vx;
            slot->tail.vy    = SELF(Actor)->pos.y.fixed + FIXED_MUL(speed, rsin(angle));
            slot->head.vy    = slot->tail.vy;
            slot->tail.vz    = SELF(Actor)->pos.z.fixed;
            slot->head.vz    = slot->tail.vz;
            slot->vel[0]     = (-rcos(angle)) << 1;
            slot->vel[1]     = (-rsin(angle)) << 1;
            slot->vel[2]     = 0;
            return;
        }
        i++;
        slot++;
    } while ((u8)i < 0x18);
}
