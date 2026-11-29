#include "engine/slus/slus.h"

/* Maps the screen cell (column, row) through the cell lookup and returns the pool record for the current display buffer (g_GfxBufferIndex). */
MATCH POLY_FT4* Area_CellFindQuad(s32 column, s32 row) {
    POLY_FT4* primitive;
    s32       index;

    index = Area_CellGetId(column, row);
    if (index == 0) {
        primitive = 0;
    } else {
        primitive = &g_AreaCellPrims[index][g_GfxBufferIndex];
    }
    return primitive;
}
