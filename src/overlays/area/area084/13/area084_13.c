/* area084: one source file; the bytes show no boundary inside this image. */
#include "area084_13.h"

/* area084's code in link order: one translation unit for the whole .text run. */

MATCH void func_801F2C04(void) {
    u8* work;

    work = g_CurrentActor;
    work[0x74] &= 0xFE;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        SYS_SetFlag(g_SceneEventFlags, 49);
        Area_CellSetPalette(9, 16);
        SELF(Actor)->header.flags = 0;
    }
}
