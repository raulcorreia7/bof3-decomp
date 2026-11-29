#include "area168_13.h"

/* func_801F3FBC */
MATCH void Area_MainHallPanelWaitClear(void) {
    bool found;
    s32  i;

    found = false;
    for (i = 0; i < 3; i++) {
        if (g_Game.members[i].header.flags == 0) {
            continue;
        }
        if (abs(g_Game.members[i].pos.y.fixed - ((s32)COORD_INT(SELF(Actor)->pos.y) << 16)) > TO_COORD_HALF(2)) {
            continue;
        }
        if (abs(g_Game.members[i].pos.x.fixed - ((s32)COORD_INT(SELF(Actor)->pos.x) << 16)) <= TO_COORD(2) ||
            abs(g_Game.members[i].pos.x.fixed - (((s32)COORD_INT(SELF(Actor)->pos.x) + 1) << 16)) <= TO_COORD(2)) {
            found = true;
        }
    }
    if (!found) {
        SELF(Actor)->header.step += 1;
    }
    func_801F4158_area168(0, 0);
    func_801F4158_area168(1, 3);
}
