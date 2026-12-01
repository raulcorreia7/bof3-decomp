/* The character, stat, equipment and portrait windows the menu overlays share. */
#include "start_08.h"

static s32 Char_GetExpForLevel(s32 character, s32 level);

MATCH void Menu_DrawCharacterWindow(s32 px, s32 py, u8 character_index, s32 shaded, s32 unused) {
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
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, g_MenuLabelPoison);
        } else {
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, g_MenuLabelConfusion);
        }
    } else if (stats->status & STATUS_POISONED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, g_MenuLabelPoison);
    } else if (stats->status & STATUS_CONFUSED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, g_MenuLabelConfusion);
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
    TEXT_Format(g_UITextFormatBuffer, g_MenuCurrentValueFormat, stats->hp);
    UI_TextDrawGlyphString(x + 22, y + 31, clut, g_UITextFormatBuffer);
    if ((u8)shaded == 0) {
        clut = (stats->fatigue != 0) * 4;
    } else {
        clut = 7;
    }
    TEXT_Format(g_UITextFormatBuffer, g_MenuMaxValueFormat, stats->stats.max_hp);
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
    TEXT_Format(g_UITextFormatBuffer, g_MenuCurrentValueFormat, stats->ap);
    UI_TextDrawGlyphString(x + 22, y + 39, clut, g_UITextFormatBuffer);
    clut = (u8)shaded ? 7 : 0;
    TEXT_Format(g_UITextFormatBuffer, g_MenuMaxValueFormat, stats->stats.max_ap);
    UI_TextDrawGlyphString(x + 22, y + 39, clut, g_UITextFormatBuffer);
    UI_SpriteDrawRun(x, y, g_MenuCharacterFrameSprites, 0);
    Menu_DrawExperienceLine(x + 0x14, y + 0x12, character_index, stats->level, stats->exp);
    /* FAKE: dead stores keep px and py the CSE heads of their x and y copies. */
    px = 0;
    py = 0;
}

#include "overlays/menu/shared/Menu_DrawStatPanel.h"

#include "overlays/menu/shared/Menu_DrawEquipmentPanel.h"

#include "overlays/menu/shared/Menu_DrawExperienceWindow.h"

/* func_801DC150 */
MATCH void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag){MENU_DRAW_EXPERIENCE_WINDOW(g_MenuLabelEquip + 8, g_MenuLabelEquip + 12, g_MenuExperienceSprites)}
#include "overlays/menu/shared/Menu_DrawCursorFrame.h"

/* Start-panel sprite atlas records: u, v, clut x, clut y (4-byte stride). */

#include "shared/Menu_DrawPortrait.h"

#include "overlays/menu/shared/Menu_DrawCharacterPortrait.h"

#include "overlays/menu/shared/Menu_DrawTintedLine.h"

#include "overlays/menu/shared/Menu_DrawItemRow.h"

#include "overlays/menu/shared/Menu_DrawEquipment.h"

/* func_801DCDB8 */
#include "overlays/menu/shared/Menu_DrawFormationPreview.h"

#include "overlays/menu/shared/Menu_DrawIcon.h"

/* func_801DD618 */
MATCH void Menu_DrawPanelIcon(u16 icon_x, u16 icon_y, s32 icon_u, s32 icon_v, u16 icon_clut, u8 icon_shade) {
    MenuDrawPanelIcon(icon_x, icon_y, icon_u, icon_v, icon_clut, icon_shade);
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
