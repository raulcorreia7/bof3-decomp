#include "area198_13.h"

/* func_801F2CB8 */
MATCH void Area_MyriaFightFadeIn(void) {
    SELF(Actor)->timer += 1;
    func_801F2D28(SELF(Actor)->timer);
    if (SELF(Actor)->timer >= 128) {
        Actor_Clear();
    }
}
