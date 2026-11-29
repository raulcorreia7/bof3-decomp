#include "area175_13.h"

/* func_801F3FDC */
MATCH void Area_PinActorToScrollX(void) {
    if (g_AreaScrollTargetX <= TO_COORD(46)) {
        SELF(Actor)->pos.x.fixed = g_AreaScrollTargetX;
    }
}
