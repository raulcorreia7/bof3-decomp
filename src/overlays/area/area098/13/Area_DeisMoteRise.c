#include "area098_13.h"

/* func_801F3EB0 */
MATCH void Area_DeisMoteRise(void) {
    u8* effect;
    s16 timer;

    SELF(Actor)->screen_y = SELF(Actor)->screen_y + 1;
    if ((SELF(Actor)->screen_x & 0x3) == 0) {
        effect = Area_FindFreeWorkRow();
        if (effect != NULL) {
            Area_DeisInitMote(effect);
        }
    }
    Area_DeisStepMotes();
    timer                 = SELF(Actor)->screen_x - 1;
    SELF(Actor)->screen_x = timer;
    if (timer == 0) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.mode++;
    }
}
