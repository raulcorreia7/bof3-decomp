#include "area173_14.h"

/* func_801F3424 */
MATCH void Area_MyriaStationDoorWait(void) {
    Actor* work;

    if (g_AreaSceneMode == 2) {
        SP_REF(s16, 0x38u) = 0;
        SP_REF(s16, 0x3Au) = 0;
        Area_MyriaStationDoorDrawPart(0);
        Area_MyriaStationDoorDrawPart(1);
        Area_MyriaStationDoorDrawPart(2);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        work = SELF(Actor);
        work->header.step++;
    }
}
