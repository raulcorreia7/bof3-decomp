/* When the member cannot equip the item the window is shaded and shows the current stats. */
/* func_801DEEE8 (start), func_801DB9F0 (shop), func_801D5F48 (bate), func_801D6EF0 (shisu) */
MATCH void Menu_DrawEquipStatWindow(u16 x, u16 y, u8 character_index, u8 item_type, u8 item_id) {
    Character* character;
    u8         flags[EQUIP_PREVIEW_STAT_COUNT];
    u16        values[EQUIP_PREVIEW_STAT_COUNT];
    u8         shaded;
    u8         clut;
    u8         category;
    u8         i;

    character = &g_SaveData.characters[character_index];
    clut      = 0;
    switch (item_type) {
        case ITEM_TYPE_ITEM:
        case ITEM_TYPE_UNUSED:
        default:
            category = ITEM_CATEGORY_ITEM;
            break;
        case ITEM_TYPE_WEAPON:
            category = ITEM_CATEGORY_WEAPON;
            break;
        case ITEM_TYPE_SHIELD:
        case ITEM_TYPE_HELMET:
        case ITEM_TYPE_ARMOR:
            category = ITEM_CATEGORY_ARMOR;
            break;
        case ITEM_TYPE_ACCESSORY:
        case ITEM_TYPE_FISHING_LURE:
        case ITEM_TYPE_FISHING_ROD:
            category = ITEM_CATEGORY_ACCESSORY;
            break;
    }
    shaded = ((Item_GetEquipability(category, item_id) >> Seam_SafeShiftCount(character_index)) ^ 1) & 1;
    UI_WindowDraw((x + MENU_EQUIP_STAT_INSET) & HALF_MASK, (y + MENU_EQUIP_STAT_INSET) & HALF_MASK,
                  MENU_EQUIP_STAT_WINDOW_WIDTH, MENU_EQUIP_STAT_WINDOW_HEIGHT, shaded, g_SaveData.window_style);
    if (shaded == 0) {
        Char_PreviewEquip(character_index, EQUIP_SLOT_OF_TYPE(item_type), item_id, flags, values);
        values[EQUIP_STAT_ROW_AGILITY] = values[EQUIP_PREVIEW_AGILITY];
        flags[EQUIP_STAT_ROW_AGILITY]  = flags[EQUIP_PREVIEW_AGILITY];
        for (i = 0; i < MENU_EQUIP_STAT_ROWS; i++) {
            TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, values[i]);
            UI_TextDrawGlyphString(x + MENU_EQUIP_STAT_VALUE_X,
                                   y + i * MENU_EQUIP_STAT_ROW_HEIGHT + MENU_EQUIP_STAT_VALUE_Y, flags[i],
                                   g_UITextFormatBuffer);
        }
    } else {
        clut = UI_TEXT_DIM;
        TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, character->stats.power);
        UI_TextDrawGlyphString(x + MENU_EQUIP_STAT_VALUE_X,
                               y + EQUIP_STAT_ROW_POWER * MENU_EQUIP_STAT_ROW_HEIGHT + MENU_EQUIP_STAT_VALUE_Y,
                               UI_TEXT_DIM, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, character->stats.defense);
        UI_TextDrawGlyphString(x + MENU_EQUIP_STAT_VALUE_X,
                               y + EQUIP_STAT_ROW_DEFENSE * MENU_EQUIP_STAT_ROW_HEIGHT + MENU_EQUIP_STAT_VALUE_Y,
                               UI_TEXT_DIM, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, character->stats.agility);
        UI_TextDrawGlyphString(x + MENU_EQUIP_STAT_VALUE_X,
                               y + EQUIP_STAT_ROW_AGILITY * MENU_EQUIP_STAT_ROW_HEIGHT + MENU_EQUIP_STAT_VALUE_Y,
                               UI_TEXT_DIM, g_UITextFormatBuffer);
    }
    Menu_DrawCharacterPortrait((x + MENU_EQUIP_STAT_PORTRAIT_X) & HALF_MASK,
                               (y + MENU_EQUIP_STAT_PORTRAIT_Y) & HALF_MASK, character->character_id, shaded);
    for (i = 0; i < MENU_EQUIP_STAT_ROWS; i++) {
        UI_TextDraw(x + MENU_EQUIP_STAT_LABEL_X, y + i * MENU_EQUIP_STAT_ROW_HEIGHT + MENU_EQUIP_STAT_LABEL_Y, clut,
                    TEXT_LENGTH_MAX, &g_MenuEquipStatLabels[i * MENU_EQUIP_STAT_LABEL_SIZE]);
    }
    UI_SpriteDrawRun(x, y, g_MenuEquipStatSprites, 0);
}
