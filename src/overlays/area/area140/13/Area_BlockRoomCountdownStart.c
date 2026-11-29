#include "area140_13.h"

/* func_801F46E4 */
MATCH void Area_BlockRoomCountdownStart(void) {
    SELF(Actor)->timer       = 210;
    SELF(Actor)->header.mode = 1;
}
