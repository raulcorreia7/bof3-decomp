#include "area175_13.h"

/* func_801F3570 */
MATCH void Area_DolphinDiscStart(void) {
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode++;
    SND_SEPlay(526);
}
