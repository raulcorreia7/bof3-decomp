/* Draw the four stat labels, their values and the glyph rows.toml. */
/* func_801D1444 (sisyou), func_801D2C2C (bate), func_801D3BD4 (shisu), func_801D86D4 (shop), func_801DBBCC (start) */
MATCH void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index) {
    u8* base;
    u8* entryp;
    u8* base16;
    s16 xb;
    s16 x30;
    s16 x53;
    s16 x78;
    s16 y8;
    s16 y10;
    s16 y15;
    s16 y17;
    u8  i;
    s32 index_off;

    base = &g_SaveData.window_style;
    y15  = panel_x + 5;
    UI_WindowDraw((s32)((u16)y15), (s32)((u16)(panel_y + 3)), MENU_STAT_WINDOW_WIDTH, MENU_STAT_WINDOW_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, (s32)base[0]);
    xb        = panel_x + 0xB;
    y8        = panel_y + 8;
    /* FAKE: pointer local. The index product is materialised first and the `+0x16` in its own statement, so the constant lands on the base pointer's register instead of folding onto the index register; `base` is dead after this point, so base16 reuses it. */
    index_off = palette_index * PARTY_RECORD_STRIDE;
    base16    = base + 0x16;
    entryp    = index_off + base16;
    UI_TextDraw(xb, y8, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelPower);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, *((u16*)(entryp + 0x20)));
    x30 = panel_x + 0x30;
    y10 = panel_y + 0xA;
    UI_TextDrawGlyphString(x30, y10, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    y15 = panel_y + 0x15;
    UI_TextDraw(xb, y15, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelDefense);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, *((u16*)(entryp + 0x22)));
    y17 = panel_y + 0x17;
    UI_TextDrawGlyphString(x30, y17, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    x53 = panel_x + 0x53;
    UI_TextDraw(x53, y8, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelIntelligence);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, *((u16*)(entryp + 0x26)));
    x78 = panel_x + 0x78;
    UI_TextDrawGlyphString(x78, y10, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_TextDraw(x53, y15, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelAgility);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, *((u16*)(entryp + 0x24)));
    UI_TextDrawGlyphString(x78, y17, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    if (entryp[0x1B] != GAME_NONE) {
        x30 = entryp[0x1B] + 0x111;
        UI_MessageSetVariable(0, 8, UI_MessageGetText(x30));
        WinDrawCueText(xb, panel_y + 34, 0x34);
    }
    UI_SpriteDrawRun(panel_x, panel_y, g_MenuStatFrameLeft, 0);
    for (i = 0; i < 16; i++) {
        UI_SpriteDrawRun(panel_x + (i * 8), panel_y, g_MenuStatFrameMiddle, 0);
    }
    UI_SpriteDrawRun(panel_x, panel_y, g_MenuStatFrameRight, 0);
}

/* Draw the equipment panel: the six equipped items, each with its sprite, and the EQUIP caption.toml. */

/* Layout in pixels: the panel in frame cells, the caption and its icon, and the equipment rows. */
#define MENU_EQUIPMENT_PANEL_WIDTH  9
#define MENU_EQUIPMENT_PANEL_HEIGHT 10
#define MENU_EQUIPMENT_CAPTION_X    46
#define MENU_EQUIPMENT_CAPTION_Y    7
#define MENU_EQUIPMENT_EMBLEM_X     7
#define MENU_EQUIPMENT_EMBLEM_Y     5
#define MENU_EQUIPMENT_EMBLEM_SIZE  16
#define MENU_EQUIPMENT_FIRST_ROW_Y  26
#define MENU_EQUIPMENT_ROW_HEIGHT   13
#define MENU_EQUIPMENT_ROW_ICON_X   5
#define MENU_EQUIPMENT_ROW_ICON_DY  2
#define MENU_EQUIPMENT_ROW_NAME_X   17
#define MENU_EQUIPMENT_ROW_COUNT    6

/* 0x801D2F64 (bate), 0x801D3F0C (shisu), 0x801D8A0C (shop), 0x801DBF04 (start) */
/* func_801D2F64 (bate), func_801D3F0C (shisu), func_801D8A0C (shop), func_801DBF04 (start/08) */
MATCH void Menu_DrawEquipmentPanel(s16 x, s16 y, u8 record_index) {
    const volatile void* items[MENU_EQUIPMENT_ROW_COUNT];
    Character*           record;
    u16                  row_y;
    u8                   row;

    Menu_DrawFilledPanel(x, y, MENU_EQUIPMENT_PANEL_WIDTH, MENU_EQUIPMENT_PANEL_HEIGHT);
    record = &g_SaveData.characters[record_index];
    UI_TextDraw((s16)(x + MENU_EQUIPMENT_CAPTION_X), (s16)(y + MENU_EQUIPMENT_CAPTION_Y), UI_TEXT_NORMAL,
                TEXT_LENGTH_MAX, g_MenuLabelEquip);
    UI_IconDrawCell(0, (s32)(u16)(x + MENU_EQUIPMENT_EMBLEM_X), (s32)(u16)(y + MENU_EQUIPMENT_EMBLEM_Y),
                    MENU_EQUIPMENT_EMBLEM_SIZE, MENU_EQUIPMENT_EMBLEM_SIZE, GFX_COLOR_NEUTRAL);

    items[0] = &g_Weapons[record->equip.weapon];
    items[1] = &g_Armors[record->equip.shield];
    items[2] = &g_Armors[record->equip.helmet];
    items[3] = &g_Armors[record->equip.armor];
    items[4] = &g_Accessories[record->equip.accessories[0]];
    items[5] = &g_Accessories[record->equip.accessories[1]];

    for (row = 0; row < MENU_EQUIPMENT_ROW_COUNT; row++) {
        row_y = (u16)(y + (row * MENU_EQUIPMENT_ROW_HEIGHT + MENU_EQUIPMENT_FIRST_ROW_Y));
        UI_IconDraw((s32)(u16)(x + MENU_EQUIPMENT_ROW_ICON_X), (s32)(u16)(row_y + MENU_EQUIPMENT_ROW_ICON_DY),
                    g_MenuEquipRowIcons[row], 0);
        UI_TextDraw((s16)(x + MENU_EQUIPMENT_ROW_NAME_X), (s16)row_y, UI_TEXT_NORMAL,
                    Game_ReadCommand((u8*)items[row]) & BYTE_MASK, (u8*)items[row]);
    }
}
