#include "area077_14.h"

/* func_801F40D4 */
MATCH void Area_LighthouseCrackle(void) {
    if (SELF(Actor)->vel.x % 30 == 0) {
        SND_SEPlay(0x20B);
    }
    if (SELF(Actor)->vel.x % 30 < 15) {
        Area_LighthouseDrawSpark();
    }
    if (--SELF(Actor)->vel.x == 0) {
        func_80196070();
    }
}
