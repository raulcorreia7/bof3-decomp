#include "area119_13.h"

/* func_801F3AFC */
MATCH void Area_HugeSlugSpawnRun(void) {
    SYS_DISPATCH_BYTE(D_801F45C4 + 0x48, SELF(Actor)->header.step);
}
