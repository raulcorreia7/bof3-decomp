/* The message preset and text rows and the cursors. */
#include "engine/slus/slus.h"

/* The front-end state block shares its base with the cursor word at 0x00; retail addresses the row selector and count from there at +0x15/+0x16. */
typedef struct {
    u8 row;
    s8 count;
} PanelRowIndex;

/* Emits the D_801490C6+1 glyphs of the D_801490C5 row at the panel position. */
/* func_8015A098 */
MATCH void UI_MessageDrawPresetRows(void) {
    MenuPanelTask* panel;
    u8*            state;
    PanelRowIndex* rowp;
    u8*            cursor;
    s32            row;
    s32            table_offset;
    s32            i;

    state  = (u8*)&g_UIMessageState.cursor;
    cursor = *(u8**)state;
    i      = 0;
    if (g_UIMessageWindow.last_row >= 0) {
        rowp = (PanelRowIndex*)(state + 0x15);
        do {
            row          = rowp->row;
            table_offset = row * 6;
            panel        = g_UIPanelCurrent;
            cursor       = UI_TextDrawAt((*(u16*)((u8*)&D_8017F960 + table_offset) + (panel->pos.vx >> 4)) & HALF_MASK,
                                         (*(u16*)((u8*)&D_8017F962 + table_offset) + (panel->pos.vy >> 4) +
                                          *(s16*)((u8*)&D_8017F964 + table_offset) * i) &
                                             HALF_MASK,
                                         cursor);
            i++;
        } while (rowp->count >= i);
    }
}

/* Walks the D_801490CF table's D_801490C6+1 entries through UI_TextDrawAt. */
/* func_8015A170 */
MATCH void UI_MessageDrawTextRows(void) {
    u8* cursor;
    s32 i;

    cursor = g_UIMessageState.cursor;
    for (i = 0; i <= g_UIMessageWindow.last_row; i++) {
        cursor = UI_TextDrawAt(0x3A, D_801490CF[i], cursor);
    }
}

/* Places the front-end panel cursor through UI_CursorDraw at the panel record's tile column and tile row, the row adding the 6-byte row-table entry the panel index byte D_801490C5 selects and that entry's scale halfword times g_UIMessageChoice. */
/* func_8015A1D8 */
MATCH void UI_MessageDrawPresetCursor(void) {
    MenuPanelTask* panel;
    s32            index;
    s32            row_offset;

    index      = g_UIMessageWindow.panel_index;
    row_offset = D_8017F962[index].scale * g_UIMessageWindow.selection_index;
    panel      = g_UIPanelCurrent;
    /* The retail call leaves both arguments unconverted; the shared u16 view of UI_CursorDraw masks each one, so the call goes through the 32-bit view. */
    ((void (*)(s32, s32, s32))UI_CursorDraw)((panel->pos.vx >> 4) + 4,
                                             (panel->pos.vy >> 4) + D_8017F962[index].row_offset + row_offset, 0);
}

/* The panel's x coordinate is signed (MENU_PANEL_FLOOR_X is negative), and the cursor opener's shared declaration types its first parameter u16; calling through that type would zero-extend the coordinate, which retail does not do. */
/* func_8015A264 */
MATCH void UI_MessageDrawChoiceCursor(void) {
    /* FAKE: signed cursor-call prototype. */
    ((void (*)(s16, u16, s32))UI_CursorDraw)((g_UIPanelCurrent->pos.vx >> 4) + 4,
                                             D_801490CF[g_UIMessageWindow.selection_index], 0);
}
