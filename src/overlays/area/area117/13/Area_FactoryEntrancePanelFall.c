#include "area117_13.h"

/* func_801F3590 */
MATCH void Area_FactoryEntrancePanelFall(void) {
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(0, 0x40);
    Area_FactoryEntranceDrawPanel(SELF(Actor)->param.unk_0B + SYS_TestFlag(D_80144ED0, D_801F4640[SELF(Actor)->param.unk_0B]) * 4 + 1, SELF(Actor)->timer << 3);
    Area_FactoryEntranceDrawPanelLine();
}
