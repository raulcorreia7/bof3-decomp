#include "area173_14.h"

/* func_801F3570 */
MATCH void Area_MyriaStationDoorHold(void) {
    s16* slot;

    slot       = &D_1F800038;
    *slot      = -0x40;
    D_1F80003A = 0;
    Area_MyriaStationDoorDrawPart(0);
    *slot = 64;
    Area_MyriaStationDoorDrawPart(1);
    *slot = 0;
    Area_MyriaStationDoorDrawPart(2);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 31) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->timer = 8;
        SELF(Actor)->header.step++;
    }
}
