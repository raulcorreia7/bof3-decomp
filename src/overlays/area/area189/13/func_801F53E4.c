#include "area189_13.h"

MATCH void func_801F53E4(void) {
    Actor* work;

    g_Game.current->u.field.mode.unsigned_value = 1;
    work                                        = SELF(Actor);
    if (work->timer == 0) {
        Area_DesertMapStepArrive();
    } else {
        work->timer = work->timer - 1;
        Area_DesertMapStepMove();
    }
}
