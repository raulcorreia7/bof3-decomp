#include "area130_13.h"

/* func_801F3BFC */
MATCH void Area_ParchSpawnType5AtMember2(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    SELF_SET(&D_80146110);
    index     = D_80144F5C;
    y         = D_80146140;
    x         = D_8014613E;
    selection = D_801F3ED8[0x34u + index];
    result    = Actor_ClaimSlot(5, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work      = SELF(u8);
        work[0xB] = result;
    }
}
