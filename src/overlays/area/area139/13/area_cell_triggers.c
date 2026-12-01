/* area139: code that recurs in other area overlays. */
#include "area139_13.h"

/* func_801F42F4 */
MATCH s32 Area_SetFlagForMomoLeader(void) {
    u8* work;

    work = g_CurrentActor;
    work[0x74] &= 0xFE;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        SYS_SetFlag(g_SceneEventFlags, 77);
        Area_CellSetPalette(4, 13);
        SELF(Actor)->header.flags = 0;
    }
}

/* Sets the flag bit of the trigger record that matches the two cell coordinates and queues its cue. */
/* func_801F4364 */
MATCH s32 Area_FactoryOutsideCellHook(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i = 0;
    x &= BYTE_MASK;
    y &= BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i < 2; i++, off += 4) {
        if (x == D_801F45E4[off] && y == D_801F45E4[off + 1] && (D_801F45E4[off + 2] & 0xF) == *mode) {
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    SYS_ToggleFlag(g_SceneEventFlags, D_801F45E4[i * 4 + 3]);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    return 1;
}
