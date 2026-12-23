#include "engine/slus/slus.h"

/* Reads the byte at g_AreaCellCodes + g_AreaMapBundle.width * y + x. */
/* func_80166CB0 */
MATCH s32 Area_CellGetCode(s32 x, s32 y) {
    return Seam_ReadMapCellCode(g_AreaMap.cell_codes, (s16)x, (s16)y, g_AreaMapBundle.width, g_AreaMapBundle.height);
}
