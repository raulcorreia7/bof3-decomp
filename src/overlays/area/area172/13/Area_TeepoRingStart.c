#include "area172_13.h"

/* func_801F3034 */
MATCH void Area_TeepoRingStart(void) {
    Actor* work;

    work           = SELF(Actor);
    work->timer    = 8;
    work->screen_x = 0;
    SELF(Actor)->header.mode++;
}
