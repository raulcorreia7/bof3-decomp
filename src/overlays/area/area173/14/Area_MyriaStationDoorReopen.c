#include "area173_14.h"

/* func_801F37EC */
MATCH void Area_MyriaStationDoorReopen(void) {
    s16* slot;

    if (g_AreaSceneMode == 2) {
        SYS_ClearFlag(g_SceneEventFlags, 129);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        slot       = &D_1F800038;
        *slot      = -0x180;
        D_1F80003A = 0;
        Area_MyriaStationDoorDrawPart(0);
        *slot = 384;
        Area_MyriaStationDoorDrawPart(1);
        *slot      = 0;
        D_1F80003A = 0x180;
        Area_MyriaStationDoorDrawPart(2);
        SELF(Actor)->timer = 96;
        SELF(Actor)->header.step++;
    }
}
