#include "area103_13.h"

/* func_801F3860 */
MATCH void Area_ZubloRingFade(void) {
    if (--SELF(Actor)->timer == 0) {
        func_80196070();
    } else {
        /* FAKE: gravity is s32 but asm accesses offset 0x20 as u16; active_flags is u8 but asm accesses 0x24 as s32 */
        FIELD(u16, g_Self, 0x20) -= 0x200;
        FIELD(s32, g_Self, 0x24) -= 0x100000;
        Area_ZubloDrawRing();
    }
}
