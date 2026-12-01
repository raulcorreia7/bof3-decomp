#include "engine/slus/slus.h"

/* Walks the grid twice. */
/* func_80152E94 */
MATCH void Area_CellLoadRowsPrev(void) {
    s32       i;
    s32       rotated_column;
    s32       col;
    s32       base;
    AreaCell* cell;

    for (i = 0; i < 2; i++) {
        rotated_column = g_AreaGridColCursor;
        for (col = 0; col < AREA_CELL_GRID_COLS; col++) {
            rotated_column = (rotated_column == AREA_CELL_GRID_COLS - 1) ? 0 : rotated_column + 1;
            cell           = &g_AreaCells[g_AreaGridRowCursor][rotated_column];
            Area_CellReleasePrims(cell);
            if (i == 0) {
                base = -2;
            } else {
                base = -3;
            }
            Area_CellGet(base, col, cell);
        }
        g_AreaGridRowCursor = (g_AreaGridRowCursor != 0) ? g_AreaGridRowCursor - 1 : AREA_CELL_GRID_ROWS - 1;
    }
    g_AreaTileOriginX--;
    g_AreaTileOriginY--;
}
