#include "area172_13.h"

/* func_801F33F0 */
MATCH void Area_TeepoBurstStart(void) {
    Actor* work;
    Actor* actor;

    work        = SELF(Actor);
    work->timer = 32;
    actor       = SELF(Actor);
    work->vel.x = 0;
    actor->header.mode++;
    g_AreaDrawFlags = 0;
}
