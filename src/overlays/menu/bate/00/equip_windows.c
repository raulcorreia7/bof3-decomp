#include "bate_00.h"

static void Menu_BateCalcPreviewStats(u16* base, u16* current, u16* trial, u8* change, u8* equipped, u8 swap, u8 slot);
static void Menu_BateStatsInit(void);
static void Menu_BateDrawTick(s16 x, s16 y);
s32         Char_GetExpForLevel(s32 character, s32 level);
static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);

MATCH void Menu_BateEquipChooseItem(void) {
    s32 cursor_x;
    s32 row;
    s32 first;
    s32 category;
    s32 row_offset;
    s32 buttons;
    u16 pad;
    u8  old_cursor;
    u8  first_row;
    u8  last_row;
    u8  next;
    u8* cursor;

    category                       = g_UIPanelTasks[0].v.equip.category;
    cursor_x                       = (u16)D_80148334;
    row                            = g_UIPanelTasks[0].v.equip.cursor;
    first                          = LOBU(D_8014833A);
    g_UIPanelTasks[1].flags        = 0;
    g_UIPanelTasks[4].pos.vx       = cursor_x + 7;
    row_offset                     = row - first;
    g_UIPanelTasks[4].pos.vy       = (u16)(g_UIPanelTasks[0].pos.vy + (row_offset * 13 + 26));
    g_UIPanelTasks[2].u.message.id = Item_GetDescription(category, g_UIPanelTasks[0].flags);
    g_UIPanelTasks[3].u.message.id = 221;
    buttons                        = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    Menu_BateSetEquipability();
    old_cursor = g_UIPanelTasks[0].v.equip.cursor;
    if (buttons & PADLup) {
        if (old_cursor != 0) {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor - 1;
        }
        if (g_UIPanelTasks[0].v.equip.cursor < g_UIPanelTasks[0].v.equip.first) {
            g_UIPanelTasks[0].u.addr.unk_10 = 240;
        }
    } else if (buttons & PADLdown) {
        if (old_cursor < 127) {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor + 1;
        }
        if (g_UIPanelTasks[0].v.equip.cursor >= g_UIPanelTasks[0].v.equip.first + 9) {
            g_UIPanelTasks[0].u.addr.unk_10 = 16;
        }
    } else if (buttons & PADL1) {
        first_row = g_UIPanelTasks[0].v.equip.first;
        if (first_row == 0) {
            g_UIPanelTasks[0].v.equip.cursor = 0;
        } else if (first_row < 9) {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor - first_row;
            g_UIPanelTasks[0].v.equip.first  = 0;
        } else {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor - 9;
            g_UIPanelTasks[0].v.equip.first  = first_row - 9;
        }
    } else if (buttons & PADR1) {
        last_row = g_UIPanelTasks[0].v.equip.first;
        if (last_row == 119) {
            g_UIPanelTasks[0].v.equip.cursor = 127;
        } else if (old_cursor >= 111) {
            next                             = old_cursor + 119;
            g_UIPanelTasks[0].v.equip.cursor = next - last_row;
            g_UIPanelTasks[0].v.equip.first  = 119;
        } else {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor + 9;
            g_UIPanelTasks[0].v.equip.first  = last_row + 9;
        }
    }
    cursor = &g_UIPanelTasks[0].v.equip.cursor;
    if (old_cursor != *cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if ((s16)g_UIPanelTasks[0].u.addr.unk_10 == 0) {
        pad = g_PadStates[0].pressed;
        if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (g_UIPanelTasks[0].flags != 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
                Menu_ApplyEquipment();
                *cursor = GAME_NONE;
                g_MenuStep.state -= 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            }
        } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            *cursor = GAME_NONE;
            g_MenuStep.state -= 1;
        }
    }
}

/* func_801D153C */
MATCH void Menu_RunBateStep2Sub2(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep2Sub2StepHandlers, D_80148652);
}

MATCH static void Menu_BateFadeOutCountdown(void) {
    u8* timer = &D_80148654;
    u8  count;

    Menu_DrawClutStrip(g_WindowClut);
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        UI_ModeSet(UI_MODE_FAST_FADE_OUT);
        D_80148652 += 1;
    }
}

MATCH static void Menu_BateFadeOutEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        D_80148654 = 0;
        D_80148650 = 1;
        D_80148651 = 0;
        D_80148652 = 0;
        strncpy(&D_80144DE4, D_801D86F0, 5);
        return;
    }
    Menu_DrawClutStrip(g_WindowClut);
}

/* Draws the equip menu's four stat rows, the six slot icons and the two equipped item names. */
MATCH static void Menu_BateDrawEquipPreview(s32 panel_x, s32 panel_y, u8 category, u8 item_id) {
    enum {
        BATE_EQUIP_OUTLINE_INSET_X = 1
    };

    Character* character;
    u8*        name;
    u16        base[EQUIP_PREVIEW_STAT_COUNT];
    u16        current[EQUIP_PREVIEW_STAT_COUNT];
    u8         change[EQUIP_PREVIEW_STAT_COUNT];
    u8         equipped[2];
    s16        value_y;
    s16        trial_y;
    u8         i;
    u16        left;
    u16        top;
    u16        icon_y;
    s16        row;

    character = &g_Characters[MENU_BATE_CHARACTER_RECORD];
    left      = panel_x;
    top       = panel_y;
    UI_WindowDraw(left, top, 0x8B, 0x9F, UI_WINDOW_OPEN_ALL, g_WindowStyle);
    UI_TextDraw((s16)(panel_x + 5), (s16)(panel_y + 2), UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH, character->name);
    UI_WindowDrawOutline((s16)(panel_x + BATE_EQUIP_OUTLINE_INSET_X), (s16)(panel_y + 0x11), 0x88, 0x37, UI_WINDOW_OUTLINE_OPEN_ALL | UI_WINDOW_OUTLINE_BLEND);
    base[EQUIP_PREVIEW_POWER]           = character->base.power;
    base[EQUIP_PREVIEW_DEFENSE]         = character->base.defense;
    base[EQUIP_PREVIEW_INTELLIGENCE]    = character->base.intelligence;
    base[EQUIP_PREVIEW_AGILITY]         = character->base.agility;
    current[EQUIP_PREVIEW_POWER]        = character->stats.power;
    current[EQUIP_PREVIEW_DEFENSE]      = character->stats.defense;
    current[EQUIP_PREVIEW_INTELLIGENCE] = character->stats.intelligence;
    current[EQUIP_PREVIEW_AGILITY]      = character->stats.agility;
    equipped[0]                         = character->equip.weapon;
    equipped[1]                         = character->equip.armor;
    Menu_BateCalcPreviewStats(base, current, D_801D8ECC, change, equipped, category, item_id);
    for (i = 0; i < EQUIP_PREVIEW_STAT_COUNT; i++) {
        row     = i * 13 + 0x13;
        value_y = top + row;
        UI_TextDraw((s16)(panel_x + 5), value_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, D_801D8744[i]);
        sprintf(g_UITextFormatBuffer, D_801D0C04, current[i]);
        row     = i * 13 + 0x15;
        trial_y = top + row;
        UI_TextDrawGlyphString((s16)(left + 0x29), trial_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        if ((u8)Item_CanEquip(0, (category == 1) ? EQUIP_SLOT_WEAPON : EQUIP_SLOT_ARMOR, category, item_id)) {
            sprintf(g_UITextFormatBuffer, D_801D0C04, D_801D8ECC[i]);
            UI_TextDrawGlyphString((s16)(panel_x + 0x59), trial_y, change[i], g_UITextFormatBuffer);
        } else {
            sprintf(g_UITextFormatBuffer, D_801D0C0C);
            UI_TextDrawGlyphString((s16)(panel_x + 0x59), trial_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        }
    }
    UI_WindowDrawOutline((s16)(left + BATE_EQUIP_OUTLINE_INSET_X), (s16)(top + 0x49), 0x88, 0x52, UI_WINDOW_OUTLINE_OPEN_ALL | UI_WINDOW_OUTLINE_BLEND);
    sprintf(g_UITextFormatBuffer, D_801D0C14);
    for (i = 0, icon_y = top + 0x51; i < EQUIP_SLOT_COUNT; i++) {
        UI_IconDraw((u16)(left + 6), (u16)(icon_y + i * 13), D_801D8754[i], 0);
        if (i != EQUIP_SLOT_WEAPON && i != EQUIP_SLOT_ARMOR) {
            row = i * 13 + 0x4F;
            UI_TextDrawASCII((s16)(left + 0x11), (s16)(top + row), UI_TEXT_NORMAL, g_UITextFormatBuffer);
        }
    }
    name = (u8*)&g_Weapons[character->equip.weapon];
    UI_TextDraw((s16)(left + 0x11), (s16)(top + 0x4F), UI_TEXT_NORMAL, Game_ReadCommand(name) & BYTE_MASK, name);
    name = (u8*)&g_Armors[character->equip.armor];
    UI_TextDraw((s16)(left + 0x11), (s16)(top + 0x76), UI_TEXT_NORMAL, Game_ReadCommand(name) & BYTE_MASK, name);
}

/* Totals the equipment menu's current and trial stat rows and marks each stat up (2), down (1) or equal (0). */
MATCH static void Menu_BateCalcPreviewStats(u16* base, u16* current, u16* trial, u8* change, u8* equipped, u8 swap, u8 slot) {
    Weapon* weapon;
    Armor*  armor;
    s32     i;

    weapon     = &g_Weapons[equipped[0]];
    armor      = &g_Armors[equipped[1]];
    current[0] = base[0] + weapon->power;
    current[1] = base[1] + armor->power;
    current[2] = base[2];
    current[3] = base[3] - (weapon->weight + armor->weight);
    if ((s16)current[3] < 0)
        current[3] = 0;
    if (swap == 1)
        weapon = &g_Weapons[slot];
    else
        weapon = &g_Weapons[equipped[0]];
    if (swap == 1)
        armor = &g_Armors[equipped[1]];
    else
        armor = &g_Armors[slot];
    trial[0] = base[0] + weapon->power;
    trial[1] = base[1] + armor->power;
    trial[2] = base[2];
    trial[3] = base[3] - (weapon->weight + armor->weight);
    if ((s16)trial[3] < 0)
        trial[3] = 0;
    for (i = 0; (u8)i < EQUIP_PREVIEW_STAT_COUNT; i++) {
        if (current[(u8)i] < trial[(u8)i])
            change[(u8)i] = 2;
        else if (trial[(u8)i] < current[(u8)i])
            change[(u8)i] = 1;
        else
            change[(u8)i] = 0;
    }
}

/* Opens panels 0 to 3 and closes panel 4; panel 0 selects the first party slot that holds 0 or 7. */
MATCH void func_801D1C90(void) {
    u8  i;
    s32 terminator;
    u8* task;
    u8* selected;
    u8  value;

    i                        = 0;
    terminator               = 7;
    task                     = (u8*)&g_UIPanelTasks[0].panel;
    selected                 = task + 0xB;
    *task                    = 2;
    g_UIPanelTasks[0].mode   = 2;
    g_UIPanelTasks[0].state  = 2;
    g_UIPanelTasks[0].active = 1;
    g_UIPanelTasks[0].pos.vx = 0x140;
    g_UIPanelTasks[0].pos.vy = 0x3E;
    do {
        value = g_PartyFieldOrder[i];
        if (value == 0 || value == terminator) {
            *selected = i;
            break;
        }
        i++;
    } while (i < 3);
    g_UIPanelTasks[0].v.equip.slot         = 0;
    g_UIPanelTasks[0].v.equip.cursor       = 0;
    g_UIPanelTasks[0].v.equip.first        = 0;
    g_UIPanelTasks[0].v.equip.category     = ITEM_CATEGORY_ITEM;
    g_UIPanelTasks[0].flags                = 0;
    g_UIPanelTasks[0].u.addr.unk_10        = 0;
    g_UIPanelTasks[0].item_table           = (s32)D_801D8EE0;
    g_UIPanelTasks[1].panel                = 2;
    g_UIPanelTasks[1].mode                 = 3;
    g_UIPanelTasks[1].state                = 2;
    g_UIPanelTasks[1].active               = 1;
    g_UIPanelTasks[1].pos.vx               = -0xAA;
    g_UIPanelTasks[1].pos.vy               = 0x3E;
    g_UIPanelTasks[1].v.selection.cursor   = 0;
    g_UIPanelTasks[1].v.selection.member   = 7;
    g_UIPanelTasks[1].v.selection.selected = GAME_NONE;
    g_UIPanelTasks[1].flags                = 1;
    g_UIPanelTasks[1].item_table           = (s32)D_801D8EE0;
    g_UIPanelTasks[2].panel                = 2;
    g_UIPanelTasks[2].mode                 = 4;
    g_UIPanelTasks[2].state                = 2;
    g_UIPanelTasks[2].active               = 1;
    g_UIPanelTasks[2].pos.vx               = 0x14;
    g_UIPanelTasks[2].pos.vy               = -0x14;
    g_UIPanelTasks[2].u.addr.unk_10        = 0;
    g_UIPanelTasks[2].u.addr.unk_12        = 0x118;
    g_UIPanelTasks[3].panel                = 2;
    g_UIPanelTasks[3].mode                 = 4;
    g_UIPanelTasks[3].state                = 3;
    g_UIPanelTasks[3].active               = 1;
    g_UIPanelTasks[3].pos.vx               = 0xA4;
    g_UIPanelTasks[3].pos.vy               = -0x14;
    g_UIPanelTasks[3].u.addr.unk_10        = 0;
    g_UIPanelTasks[3].u.addr.unk_12        = 0x80;
    g_UIPanelTasks[4].panel                = 2;
    g_UIPanelTasks[4].mode                 = 1;
    g_UIPanelTasks[4].active               = 0;
}

/* Applies the equipment menu's trial set to the record it edits. */
/* func_801D1E8C */
MATCH static void Menu_ApplyEquipment(void) {
    u8* slots[EQUIP_SLOT_COUNT];
    u8  item;
    u8  slot;

    slots[EQUIP_SLOT_WEAPON]      = &g_Characters[MENU_BATE_CHARACTER_RECORD].equip.weapon;
    slots[EQUIP_SLOT_SHIELD]      = &g_Characters[MENU_BATE_CHARACTER_RECORD].equip.shield;
    slots[EQUIP_SLOT_HELMET]      = &g_Characters[MENU_BATE_CHARACTER_RECORD].equip.helmet;
    slots[EQUIP_SLOT_ARMOR]       = &g_Characters[MENU_BATE_CHARACTER_RECORD].equip.armor;
    slots[EQUIP_SLOT_ACCESSORY_1] = &g_Characters[MENU_BATE_CHARACTER_RECORD].equip.accessories[0];
    slots[EQUIP_SLOT_ACCESSORY_2] = &g_Characters[MENU_BATE_CHARACTER_RECORD].equip.accessories[1];

    for (slot = 0; slot < EQUIP_SLOT_COUNT; slot++) {
        item = D_801D8ED4.equipped_items[slot];
        if (item == 0) {
            continue;
        }
        if (item == *slots[slot]) {
            continue;
        }
        Item_Remove(D_801D875C[slot], item, 1, 0);
        Item_Add(D_801D875C[slot], *slots[slot], 1, 0);
        *slots[slot] = D_801D8ED4.equipped_items[slot];
    }
    Char_RebuildStats(&g_Characters[MENU_BATE_CHARACTER_RECORD]);
}

MATCH static void Menu_BateSetEquipability(void) {
    u8 slot;

    slot = g_UIPanelTasks[0].flags;
    if (Item_GetEquipability(g_UIPanelTasks[0].v.equip.category, slot) & 0x1) {
        D_80148511 = 0;
    } else {
        D_80148511 = 1;
    }
    D_801D8ED4.equipped_items[0]                                    = g_Characters[7].equip.weapon;
    D_801D8ED4.equipped_items[1]                                    = g_Characters[7].equip.shield;
    D_801D8ED4.equipped_items[2]                                    = g_Characters[7].equip.helmet;
    D_801D8ED4.equipped_items[3]                                    = g_Characters[7].equip.armor;
    D_801D8ED4.equipped_items[4]                                    = g_Characters[7].equip.accessories[0];
    /* @bug The trial set stores both accessories to the first accessory slot, so the second keeps its old value. */
    D_801D8ED4.equipped_items[4]                                    = g_Characters[7].equip.accessories[1];
    D_801D8ED4.equipped_items[g_UIPanelTasks[1].v.selection.cursor] = slot;
}

/* func_801D2070 */
MATCH void Menu_RunBateStep3(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep3StepHandlers, D_80148651);
}

/* func_801D20AC */
MATCH void Menu_RunBateStep3Sub0(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep3Sub0StepHandlers, D_80148652);
}

/* func_801D20E8 */
MATCH static void Menu_StartFadeIn_801D20E8(void) {
    u8* count;

    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    count = &D_80148652;
    *count += 1;
}

MATCH static void Menu_BateStatsOpen(void) {
    Menu_DrawClutStrip(g_WindowClut);
    func_801D2304(0x37, 0x37);
    if (WINDOW_EFFECT_IDLE()) {
        Menu_BateStatsInit();
        D_80148658 = 0;
        D_80148652 = 0;
        D_80148651 += 1;
    }
}

/* Counts each shown stat gain up to its target in turn; a press jumps to the target, the last press leaves. */
MATCH void Menu_BateStatsCount(void) {
    s8*  stat;
    s32* shown;
    s32* counter;

    Menu_DrawClutStrip(g_WindowClut);
    func_801D2304(55, 55);
    stat = &D_80148658;
    if (*stat < 6) {
        counter = &D_801D8F00[*stat];
        *counter += D_801D8778[*stat];
        shown = &D_801D8F00[*stat];
        if ((u32)*shown < (u32)D_801D8EE8[*stat] && LOBU(g_PadStates[0].pressed) == 0) {
            return;
        }
        *shown = D_801D8EE8[*stat];
        (*stat)++;
    } else if (LOBU(g_PadStates[0].pressed) != 0) {
        UI_ModeSet(UI_MODE_FAST_FADE_OUT);
        D_80148651++;
    }
}

MATCH void Menu_BateStatsEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        D_80148654 = 0;
        D_80148650 = 1;
        D_80148651 = 0;
        D_80148652 = 0;
        return;
    }
    Menu_DrawClutStrip(g_WindowClut);
    func_801D2304(0x37, 0x37);
}

/* Draws the stats panel: three rows of label, counter and record. */
MATCH void func_801D2304(s32 x, s32 y) {
    enum {
        MSG_BATE_RESULTS           = 0xE7,
        MSG_BATE_SUCCESSFUL_BLOCKS = 0xE8,
        MSG_BATE_DEFENSE           = 0xEB,
        MSG_BATE_POINTS            = 0xEF,
        MSG_BATE_HITS              = 0xF0
    };

    enum {
        BATE_RESULTS_TITLE_X    = 81,
        BATE_RESULTS_TITLE_Y    = 6,
        BATE_RESULTS_COUNTER_X  = 6,
        BATE_RESULTS_NUMBER_X   = 30,
        BATE_RESULTS_UNIT_X     = 90,
        BATE_RESULTS_GAIN_X     = 148,
        BATE_RESULTS_LABEL_Y    = 30,
        BATE_RESULTS_NUMBER_Y   = 43,
        BATE_RESULTS_ROW_HEIGHT = 32,
        BATE_RESULTS_ROW_COUNT  = 3
    };

    u16 left;
    u16 top;
    u8  i;
    s16 row_id;
    s32 line;
    s32 label_y;
    s16 value_y;
    s16 value_offset;

    left = x;
    top  = y;
    UI_WindowDraw((u16)(x - 4), (u16)(y - 8), 0xDC, 0x8C, UI_WINDOW_OPEN_ALL, g_WindowStyle);
    Menu_DrawPanelFrame((s16)(x - 4), (s16)(y - 8), 26, 16);
    UI_TextDraw((s16)(x + BATE_RESULTS_TITLE_X), (s16)(y + BATE_RESULTS_TITLE_Y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_BATE_RESULTS));
    i = 0;
    do {
        row_id  = i;
        line    = i * BATE_RESULTS_ROW_HEIGHT;
        label_y = line + BATE_RESULTS_LABEL_Y;
        UI_TextDraw((s16)(left + BATE_RESULTS_COUNTER_X), (s16)(top + label_y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_BATE_SUCCESSFUL_BLOCKS + row_id));
        UI_TextDraw((s16)(left + BATE_RESULTS_GAIN_X), (s16)(top + label_y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_BATE_DEFENSE + row_id));
        sprintf(g_UITextFormatBuffer, D_801D0C18, D_801D8F00[i]);
        value_offset = line + BATE_RESULTS_NUMBER_Y;
        value_y      = top + value_offset;
        UI_TextDrawASCII((s16)(left + BATE_RESULTS_NUMBER_X), value_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        sprintf(g_UITextFormatBuffer, D_801D0C1C, D_801D8F00[i + BATE_RESULTS_ROW_COUNT]);
        UI_TextDrawASCII((s16)(left + BATE_RESULTS_GAIN_X), value_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        Menu_BateDrawTick((s16)(left + BATE_RESULTS_GAIN_X), value_y);
        i += 1;
    } while (i < BATE_RESULTS_ROW_COUNT);
    UI_TextDraw((s16)(left + BATE_RESULTS_UNIT_X), (s16)(top + BATE_RESULTS_NUMBER_Y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_BATE_HITS));
    UI_TextDraw((s16)(left + BATE_RESULTS_UNIT_X), (s16)(top + BATE_RESULTS_NUMBER_Y + BATE_RESULTS_ROW_HEIGHT), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_BATE_POINTS));
    UI_TextDraw((s16)(left + BATE_RESULTS_UNIT_X), (s16)(top + BATE_RESULTS_NUMBER_Y + 2 * BATE_RESULTS_ROW_HEIGHT), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_BATE_POINTS));
}

MATCH static void Menu_BateStatsInit(void) {
    Character* character;
    u8         i;

    i = 0;
    do {
        D_801D8F00[i] = 0;
        i++;
    } while (i < 6);
    D_801D8EE8[0] = D_801FE4EF;
    D_801D8EE8[1] = D_801FE4E8;
    D_801D8EE8[2] = D_801FE4F0;
    D_801D8EE8[3] = D_801FE4EF;
    D_801D8EE8[4] = D_801FE4E8 / 20;
    if (D_801FE4F0 < 50) {
        D_801D8EE8[5] = 2;
    } else if (D_801FE4F0 - 50 < 30) {
        D_801D8EE8[5] = 4;
    } else if (D_801FE4F0 >= 80) {
        D_801D8EE8[5] = 6;
    }
    character = &g_Characters[MENU_BATE_CHARACTER_RECORD];
    Char_AddStat(&character->base.defense, (s16)D_801D8EE8[3]);
    Char_AddStat(&character->stats.defense, (s16)D_801D8EE8[3]);
    Char_AddCappedStat(&character->base.max_hp, (u16)D_801D8EE8[4]);
    Char_AddCappedStat(&character->stats.max_hp, (u16)D_801D8EE8[4]);
    Char_AddStat(&character->base.power, (s16)D_801D8EE8[5]);
    Char_AddStat(&character->stats.power, (s16)D_801D8EE8[5]);
}

MATCH static void Menu_BateDrawTick(s16 x, s16 y) {
    LINE_F2* line;

    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY2(line, x + 5, y, x + 5, y + 0xA);
    line->b0 = 0x80;
    line->g0 = 0x80;
    line->r0 = 0x80;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY2(line, x, y + 5, x + 0xA, y + 5);
    line->b0 = 0x80;
    line->g0 = 0x80;
    line->r0 = 0x80;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Draws one party member's status window from g_Characters. */
MATCH static void Menu_DrawCharacterWindow(s32 px, s32 py, u8 character_index, s32 shaded, s32 unused) {
    Character* records;
    Character* stats;
    u32        clut;
    u32        text_clut;
    s32        text_y;
    s32        x;
    s32        y;

    clut = (u8)shaded ? 7 : 0;
    UI_WindowDraw(px + 3, py + 3, MENU_CHARACTER_WINDOW_WIDTH, MENU_CHARACTER_WINDOW_HEIGHT, (u8)shaded, CHARACTER_BLOCK->window_style);
    x = px;
    y = py;
    /* FAKE: the block keeps the x and y copies below the window call. */
    do {
        records = (Character*)CHARACTER_BLOCK->records;
        stats   = &records[character_index];
        Menu_DrawCharacterPortrait(px + 0x56, py + 2, stats->character_id, (u8)shaded == 0 ? (stats->status >> 6) & 2 : 1);
        text_clut = clut & BYTE_MASK;
        UI_TextDraw(x + 20, y + 3, text_clut, CHARACTER_NAME_LENGTH, stats);
    } while (0);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->level);
    text_y = (s16)(y + 0x17);
    UI_TextDrawGlyphString(x + 22, text_y, text_clut, g_UITextFormatBuffer);
    if ((LOWU(stats->status) & (STATUS_CONFUSED | STATUS_POISONED)) == (STATUS_CONFUSED | STATUS_POISONED)) {
        if (g_FrameCount & 0x20) {
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D8B18);
        } else {
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D8B20);
        }
    } else if (stats->status & STATUS_POISONED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D8B18);
    } else if (stats->status & STATUS_CONFUSED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D8B20);
    }
    if (stats->hp < (u32)(stats->stats.max_hp >> 2)) {
        stats->status |= STATUS_LOW_HP;
    } else {
        stats->status &= ~STATUS_LOW_HP;
    }
    if ((u8)shaded == 0) {
        if (stats->status & STATUS_LOW_HP) {
            clut = 4;
        }
        if (stats->hp < 2) {
            clut = 2;
        }
    } else {
        clut = 7;
    }
    TEXT_Format(g_UITextFormatBuffer, D_801D0C24, stats->hp);
    UI_TextDrawGlyphString(x + 22, y + 31, clut, g_UITextFormatBuffer);
    if ((u8)shaded == 0) {
        clut = (stats->fatigue != 0) * 4;
    } else {
        clut = 7;
    }
    TEXT_Format(g_UITextFormatBuffer, D_801D0C2C, stats->stats.max_hp);
    UI_TextDrawGlyphString(x + 22, y + 31, clut, g_UITextFormatBuffer);
    clut = (u8)shaded ? 7 : 0;
    if ((u8)shaded == 0) {
        if (stats->ap < (u32)(stats->stats.max_ap >> 2)) {
            clut = 4;
        }
        if (stats->ap == 0) {
            clut = 2;
        }
    } else {
        clut = 7;
    }
    TEXT_Format(g_UITextFormatBuffer, D_801D0C24, stats->ap);
    UI_TextDrawGlyphString(x + 22, y + 39, clut, g_UITextFormatBuffer);
    clut = (u8)shaded ? 7 : 0;
    TEXT_Format(g_UITextFormatBuffer, D_801D0C2C, stats->stats.max_ap);
    UI_TextDrawGlyphString(x + 22, y + 39, clut, g_UITextFormatBuffer);
    UI_SpriteDrawRun(x, y, D_801D8780, 0);
    Menu_DrawExperienceLine(x + 0x14, y + 0x12, character_index, stats->level, stats->exp);
    /* FAKE: dead stores keep px and py the CSE heads of their x and y copies. */
    px = 0;
    py = 0;
}

#include "overlays/menu/shared/Menu_DrawStatPanel.h"

#include "overlays/menu/shared/Menu_DrawEquipmentPanel.h"

#include "overlays/menu/shared/Menu_DrawExperienceWindow.h"

/* func_801D31B0 */
MATCH static void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag){MENU_DRAW_EXPERIENCE_WINDOW(D_801D8B48, D_801D8B4C, D_801D8984)}
#include "overlays/menu/shared/Menu_DrawCursorFrame.h"

#include "shared/Menu_DrawPortrait.h"

#include "overlays/menu/shared/Menu_DrawCharacterPortrait.h"

#include "overlays/menu/shared/Menu_DrawTintedLine.h"

#include "overlays/menu/shared/Menu_DrawItemRow.h"

#include "overlays/menu/shared/Menu_DrawEquipment.h"

#include "overlays/menu/shared/Menu_DrawFormationPreview.h"

#include "overlays/menu/shared/Menu_DrawIcon.h"

/* func_801D4678 */
MATCH static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color) {
    UI_DrawPanelIcon(x, y, u, v, clut, color);
}

#include "overlays/menu/shared/Menu_DrawExperienceLine.h"

#include "overlays/menu/shared/Menu_DrawZennyWindow.h"

#include "overlays/menu/shared/Menu_DrawPlayTimeWindow.h"

#include "overlays/menu/shared/Menu_ChooseYesNo.h"

#include "overlays/menu/shared/Menu_DrawCommandRow.h"

#include "overlays/menu/shared/Item_GetPrice.h"

#include "overlays/menu/shared/Char_GetExpForLevel.h"

#include "overlays/menu/shared/Char_GetExpProgress.h"

#include "shared/Menu_DrawHeaderBar.h"

#include "overlays/menu/shared/Menu_DrawEquipCompareWindow.h"

#include "overlays/menu/shared/Menu_DrawRowIcons.h"

#include "overlays/menu/shared/Menu_DrawEquipStatWindow.h"

const char g_MenuInventoryCountFormat[] = "%3d/%3d";
const u8   D_801D0D64[4]                = {0, 0, 0, 0};

#include "overlays/menu/shared/Menu_DrawClutStrip.h"

#include "overlays/menu/shared/Menu_DrawFilledPanel.h"

#include "overlays/menu/shared/Menu_DrawWindowFrame.h"

#include "overlays/menu/shared/Menu_DrawInventoryWindow.h"

/* func_801D73B4 */
#include "overlays/menu/shared/Menu_DrawAbilityList.h"

#include "overlays/menu/shared/Menu_DrawPanelFrame.h"

/* func_801D7AD0 */
#include "overlays/menu/shared/Menu_DrawEquipChoiceWindow.h"

#include "overlays/menu/shared/SAVE_DrawSlotRow.h"

#include "overlays/menu/shared/SAVE_DrawPortTabs.h"

/* The format strings, the ten formation layouts of the party formation menu, and the address runs ahead of the code. */
static char s_gap_801D0C04[8]         = "  %3d";
static char s_gap_801D0C0C[8]         = " ---";
static char s_gap_801D0C14[]          = "---";
static char s_gap_801D0C18[]          = "%7d";
static char s_gap_801D0C1C[]          = "%4d";
char        g_MenuStatFormat[]        = "%3d";
static char s_gap_801D0C24[]          = "%3d/   ";
static char s_gap_801D0C2C[]          = "   /%3d";
char        g_MenuExperienceFormat[]  = "%8d";
char        g_MenuExperienceBlank[12] = "--------";
char        g_MenuZennyFormat[]       = "%7d";
char        g_MenuNextExpBlank[]      = "-------";
#include "overlays/menu/shared/Menu_FormationData.h"
