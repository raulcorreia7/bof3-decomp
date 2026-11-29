/* area127: one source file; the bytes show no boundary inside this image. */
#include "area127_13.h"

/* area127's code in link order: one translation unit for the whole .text run. */

MATCH s32 func_801F2C04(void) {
    u8* work;

    work = g_CurrentActor;
    work[0x74] &= 0xFE;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        SYS_SetFlag(g_SceneEventFlags, 50);
        Area_CellSetPalette(78, 51);
        SELF(Actor)->header.flags = 0;
    }
}
