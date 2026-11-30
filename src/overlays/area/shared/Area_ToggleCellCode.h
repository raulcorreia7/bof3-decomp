/* Flips one cell code between 0 and 0x10. */
/* func_801F35A4 (area095), func_801F3534 (area096) */
MATCH static void Area_ToggleCellCode(void) {
    if ((Area_CellGetCode(65, 57) & BYTE_MASK) == 0) {
        Area_CellSetCode(65, 57, 0x10);
    } else {
        Area_CellSetCode(65, 57, 0);
    }
}
