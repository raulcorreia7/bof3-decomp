#include "area171_13.h"

MATCH u8 func_801F3CF0(s32 x, s32 y) {
    s32 cx;
    s32 cy;

    if (g_GameCellType == 2) {
        if (SYS_TestFlag(g_SceneEventFlags, 115) == 0) {
            g_ScratchPad.cells.bytes[0] = 0;
            cx                          = FIX_INT(x);
            cy                          = FIX_INT(y);
            if ((Area_CellGetCode(cx, cy) & BYTE_MASK) == 0x89) {
                g_ScratchPad.cells.bytes[0] += 1;
            }
            if ((x & HALF_MASK) != 0) {
                if ((Area_CellGetCode((s16)(cx + 1), cy) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if ((y & HALF_MASK) != 0) {
                if ((Area_CellGetCode(FIX_INT(x), (s16)(FIX_INT(y) + 1)) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if ((x & HALF_MASK) != 0 && (y & HALF_MASK) != 0) {
                if ((Area_CellGetCode((s16)(FIX_INT(x) + 1), (s16)(FIX_INT(y) + 1)) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if (g_ScratchPad.cells.bytes[0] != 0) {
                Scene_StartEvent(0x30, 0x14);
            }
        }
    }
    return 0;
}
