#include "area117_13.h"

/* func_801F34C8 */
MATCH void Area_FactoryEntrancePanelShown(void) {
    u8* flags;

    flags = D_80144ED0;
    if (!SYS_TestFlag(flags, D_801F463C[SELF(Actor)->param.unk_0B])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(SELF(Actor)->param.unk_0B + SYS_TestFlag(flags, D_801F4640[SELF(Actor)->param.unk_0B]) * 4 + 1, 0x40);
    Area_FactoryEntranceDrawPanelLine();
}
