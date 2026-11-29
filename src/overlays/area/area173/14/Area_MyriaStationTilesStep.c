#include "area173_14.h"

/* func_801F2D28 */
MATCH void Area_MyriaStationTilesStep(void) {
    u8 mode;

    mode = SELF(Actor)->timer;
    Area_MyriaStationSetTileCodes(mode >> 3, (mode >> 2) & 0x1);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 208U) {
        SELF(Actor)->header.step += 1;
    }
}
