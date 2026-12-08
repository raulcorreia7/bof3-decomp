#include "engine/slus/slus.h"

/* Empties the two cell packet lists the buffer index selects in every grid row, then advances to the next row. */
/* func_80153CC4 */
MATCH void Area_CellResetPacketLists(void) {
    u8*  base;
    u32  level;
    s32  row;
    s32  row_offset;
    s32  column;
    u32  column_offset;
    uptr address;
    u32  slot;

    row        = 0;
    level      = g_GfxBufferIndex & BYTE_MASK;
    base       = (u8*)g_AreaCellPacketLists;
    row_offset = 0;
    do {
        column        = 0;
        column_offset = level;
        do {
            address = column_offset << (sizeof(AreaCellPacketList) == 16 ? 4 : 3);
            column++;
            slot                                                      = address + row_offset;
            address                                                   = address + (uptr)base;
            *(P_TAG**)((u8*)&g_AreaCellPacketLists[0][0].tail + slot) = (P_TAG*)(row_offset + address);
            *(P_TAG**)((u8*)&g_AreaCellPacketLists[0][0].head + slot) = NULL;
            column_offset += 2;
        } while (column < 2);
        row++;
        row_offset += sizeof(g_AreaCellPacketLists[0]);
    } while (row < AREA_CELL_GRID_ROWS);
}
