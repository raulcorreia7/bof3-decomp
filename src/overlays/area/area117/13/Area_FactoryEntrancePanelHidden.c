#include "area117_13.h"

/* func_801F364C */
MATCH void Area_FactoryEntrancePanelHidden(void) {
    if (SYS_TestFlag(D_80144ED0, D_801F463C[SELF(Actor)->param.unk_0B])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(0, 64);
}
