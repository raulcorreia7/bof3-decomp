#include "area188_13.h"

/* func_801F3304 */
MATCH void Area_BlackShipLaunchStart(void) {
    Actor*    work;
    WorldPos* pos;
    s32       z;

    work           = SELF(Actor);
    pos            = &g_Game.members[0].pos;
    work->angle.x  = pos->x.fixed;
    work->angle.y  = pos->y.fixed;
    z              = pos->z.fixed + 0x800000;
    work->timer    = 8;
    work->screen_x = 0;
    work->angle.z  = z;
    SELF(Actor)->header.mode++;
}
