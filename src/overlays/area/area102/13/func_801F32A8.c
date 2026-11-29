#include "area102_13.h"

MATCH void func_801F32A8(void) {
    Actor* gate;
    Actor* level;
    Actor* from;
    Actor* position;
    Actor* state;
    u8     countdown;
    s32    distance;
    s16    offset_distance;

    level                      = SELF(Actor);
    countdown                  = D_801F395C[(COORD_INT(level->pos.x) & 1) | ((COORD_INT(level->pos.y) & 1) << 1)];
    level->unk_0A              = countdown;
    level->timer               = countdown;
    from                       = SELF(Actor);
    distance                   = Area_HeightSample(from->pos.x.fixed, from->pos.y.fixed);
    position                   = SELF(Actor);
    COORD_INT(position->pos.z) = distance;
    offset_distance            = Area_HeightSample(position->pos.x.fixed + 0x8000, position->pos.y.fixed - 0x8000);
    gate                       = SELF(Actor);
    if (COORD_INT(gate->pos.z) < offset_distance) {
        gate->vel.x = 0;
        gate->vel.y = 1;
    } else {
        gate->vel.x = 1;
        gate->vel.y = 0;
    }
    state = SELF(Actor);
    state->header.step++;
}
