#include "area118_13.h"

/* func_801F2E64 */
MATCH void Area_FactoryPulseStart(void) {
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = 1;
    D_801F59EC               = 0xF;
    D_801F59E8               = 0;
}
