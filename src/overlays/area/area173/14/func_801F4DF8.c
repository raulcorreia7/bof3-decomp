#include "area173_14.h"

MATCH s32 func_801F4DF8(s32 entry_x, s32 entry_y) {
    if ((g_GameCellType == 1 && entry_y == TO_COORD(70) && FIX_INT(entry_x) >= 17 && FIX_INT(entry_x) <= 19) ||
        (g_GameCellType == 2 && entry_y == TO_COORD(96) && FIX_INT(entry_x) >= 48 && FIX_INT(entry_x) <= 50)) {
        Scene_StartEvent(0x26, 0);
        return 1;
    }
    return 0;
}
