#include "engine/slus/slus.h"

/* Walks two rotated rows of the cell grid. */
/* func_80152FB0 */
MATCH void Area_CellLoadRowsNext(void) {
    s32 row;
    s32 col;
    s32 grid_row;
    s32 rotated_column;

    for (row = 0; row < 2; row++) {
        grid_row       = (g_AreaGridRowCursor == AREA_CELL_GRID_ROWS - 1) ? 0 : g_AreaGridRowCursor + 1;
        rotated_column = g_AreaGridColCursor;
        for (col = 0; col < AREA_CELL_GRID_COLS; col++) {
            rotated_column = (rotated_column == AREA_CELL_GRID_COLS - 1) ? 0 : rotated_column + 1;
            Area_CellReleasePrims(&g_AreaCells[grid_row][rotated_column]);
            Area_CellGet(row + AREA_CELL_GRID_ROWS, col, &g_AreaCells[grid_row][rotated_column]);
        }
        g_AreaGridRowCursor = grid_row;
    }
    g_AreaTileOriginX++;
    g_AreaTileOriginY++;
}
