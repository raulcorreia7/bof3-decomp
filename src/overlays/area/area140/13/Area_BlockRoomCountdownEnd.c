#include "area140_13.h"

/* func_801F476C */
MATCH void Area_BlockRoomCountdownEnd(void) {
    u8* work;

    work = SELF(u8);
    SYS_ClearFlag(g_SceneEventFlags, work[0xB]);
    work = SELF(u8);
    Area_CellSetPalette(FIELD(s16, work, 0x36), FIELD(s16, work, 0x3A));
    Actor_Clear();
}
