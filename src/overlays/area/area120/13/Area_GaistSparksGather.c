#include "area120_13.h"

/* func_801F2CB4 */
MATCH void Area_GaistSparksGather(void) {
    s16 timer;

    Area_GaistAddSpark();
    Area_GaistAddSpark();
    Area_GaistAddSpark();
    Area_GaistAddSpark();
    Area_GaistRunSparks();
    timer               = SELF(Actor)->unk_32 - 1;
    SELF(Actor)->unk_32 = timer;
    if (timer == 0) {
        SELF(Actor)->unk_06 = 1;
        SELF(Actor)->unk_32 = 0x3C;
        SELF(Actor)->header.mode++;
    }
}
