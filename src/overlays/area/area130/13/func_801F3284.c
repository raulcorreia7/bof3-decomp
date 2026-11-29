#include "area130_13.h"

MATCH void func_801F3284(void) {
    u16* cell;
    u8   timer;

    cell = &D_801469EA;
    *cell += 0xF00;
    SELF(Actor)->vel.x += 15;
    SELF(Actor)->vel.y += 10;
    func_801F3400(SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->vel.x, SELF(Actor)->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode++;
    }
}
