/* The window kit of the shisu menu: character, stat, equipment, item and save windows. */
#include "shisu_00.h"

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
        Menu_DrawCharacterPortrait((px + 0x56) & HALF_MASK, (py + 2) & HALF_MASK, stats->character_id, (u8)shaded == 0 ? (stats->status >> 6) & 2 : 1);
        text_clut = clut & BYTE_MASK;
        UI_TextDraw(x + 20, y + 3, text_clut, CHARACTER_NAME_LENGTH, stats);
    } while (0);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->level);
    text_y = (s16)(y + 0x17);
    UI_TextDrawGlyphString(x + 22, text_y, text_clut, g_UITextFormatBuffer);
    if ((LOWU(stats->status) & (STATUS_CONFUSED | STATUS_POISONED)) == (STATUS_CONFUSED | STATUS_POISONED)) {
        if (g_FrameCount & 0x20) {
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D9B3C);
        } else {
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D9B44);
        }
    } else if (stats->status & STATUS_POISONED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D9B3C);
    } else if (stats->status & STATUS_CONFUSED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, D_801D9B44);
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

static s32  Char_GetExpForLevel(s32 character, s32 level);
static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);

/* func_801D4158 */
MATCH static void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag) {
    Character* character;
    s16        label_x;
    s32        text_x;
    s32        exp_value;
    /* FAKE: retail reserves 24 frame bytes between the outgoing arguments and the saved registers that no statement in the body uses. */
    FAKE_STACK_PADS(u8, 24);

    UI_WindowDraw((u16)(x + 3), (u16)(y + 3), 0x65, 0x25, UI_WINDOW_STYLE_PLAIN, CHARACTER_BLOCK->window_style);
    character = (Character*)CHARACTER_BLOCK->records[index];
    text_x    = x;
    label_x   = text_x + 0x26;
    UI_TextDraw((flag == 0) ? text_x + 0x2C : label_x, (s16)(y + 7), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, (flag == 0) ? (u8*)&g_MenuLabelEquip[8] : (u8*)&g_MenuLabelEquip[0xC]);
    if (flag == 0) {
        exp_value = character->exp;
    } else {
        exp_value = Char_GetExpForLevel(index, (character->level + 1) & BYTE_MASK);
    }
    if (exp_value != -1) {
        sprintf(g_UITextFormatBuffer, &g_MenuStatFormat[0x14], exp_value);
    } else {
        sprintf(g_UITextFormatBuffer, &g_MenuStatFormat[0x18]);
    }
    UI_TextDrawAscii((s16)(x + 0x15), (s16)(y + 0x1A), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_SpriteDrawRun(x, y, g_MenuExperienceSprites, UI_SPRITE_ALT_PAGE);
}

#include "overlays/menu/shared/Menu_DrawCursorFrame.h"

#include "shared/Menu_DrawPortrait.h"

#include "overlays/menu/shared/Menu_DrawCharacterPortrait.h"

#include "overlays/menu/shared/Menu_DrawTintedLine.h"

#include "overlays/menu/shared/Menu_DrawItemRow.h"

#include "overlays/menu/shared/Menu_DrawEquipment.h"

#include "overlays/menu/shared/Menu_DrawFormationPreview.h"

#include "overlays/menu/shared/Menu_DrawIcon.h"

/* func_801D5620 */
MATCH static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color) {
    MenuDrawPanelIcon(x, y, u, v, clut, color);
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
const u8   D_801D0D48[4]                = {0, 0, 0, 0};

#include "overlays/menu/shared/Menu_DrawClutStrip.h"

#include "overlays/menu/shared/Menu_DrawFilledPanel.h"

#include "overlays/menu/shared/Menu_DrawWindowFrame.h"

#include "overlays/menu/shared/Menu_DrawInventoryWindow.h"

MATCH static void func_801D835C(MenuChoicePanel* panel) {
    Ability* ability;
    u8*      list;
    s32      level;
    s32      count;
    s32      locked;
    u8       shade;
    s32      x;
    u16      y;
    u8       flags;
    u8       n;

    UI_WindowDraw((panel->pos.vx + 3) & HALF_MASK, (panel->pos.vy + 3) & HALF_MASK, 154, 160, UI_WINDOW_STYLE_PLAIN, g_WindowStyle);
    n    = 0;
    list = Party_GetAbilities(panel->group, panel->group_first, 0);
    y    = panel->pos.vy;
    do {
        if (*list != 0) {
            locked = (u8)Char_CanUseAbility(panel->type, D_80148656, *list) == 0;
            shade  = locked ? UI_TEXT_DIM : UI_TEXT_NORMAL;
            if (n == panel->drawn_cursor) {
                shade = UI_TEXT_HIGHLIGHT;
            }
            level   = Char_AbilityGetElement(*list);
            ability = (Ability*)&g_Abilities[*list];
            count   = Char_AbilityGetCost(g_CharSlot[g_PartyFieldOrder[(s8)D_80148656]], *list, 0);
            if (n == panel->drawn_cursor || n == panel->group_cursor) {
                if (shade != UI_TEXT_DIM) {
                    UI_ListDrawAbilityRow((s16)(panel->pos.vx + 7), (s16)(y + 0x1A), UI_TEXT_DIM, level, (u8*)ability, count, 1);
                }
                UI_ListDrawAbilityRow((s16)(panel->pos.vx + 7), (s16)(y + 0x18), shade, level, (u8*)ability, count, locked);
            } else {
                UI_ListDrawAbilityRow((s16)(panel->pos.vx + 7), (s16)(y + 0x1A), shade, level, (u8*)ability, count, locked);
            }
        }
        n++;
        y += 13;
        list++;
    } while (n < 10);
    x = (u16)panel->pos.vx + 0x4E;
    UI_TextDraw((x - strlen(g_MenuAbilityListNames[panel->group_first]) * 4), (panel->pos.vy + 7), UI_TEXT_NORMAL, MENU_LABEL_LENGTH, g_MenuAbilityListNames[panel->group_first]);
    UI_SpriteDrawRun(panel->pos.vx, panel->pos.vy, (panel->unk_09 & MENU_LIST_FLAG_TAB_2) ? g_MenuListTab2OnSprites : g_MenuListTab2OffSprites, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(panel->pos.vx, panel->pos.vy, (panel->unk_09 & MENU_LIST_FLAG_TAB_1) ? g_MenuListTab1OnSprites : g_MenuListTab1OffSprites, UI_SPRITE_ALT_PAGE);
    flags = panel->unk_09;
    if (!(flags & MENU_LIST_FRAME_MASK)) {
        panel->unk_09 = 0;
    } else {
        panel->unk_09 = flags - MENU_LIST_FRAME_STEP;
    }
    for (n = 0; n < 10; n++) {
        UI_SpriteDraw(panel->pos.vx + (n + 5) * 8, panel->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(panel->pos.vx, panel->pos.vy + (n + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy + 24, UI_SPRITE_FRAME_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (n = 0; n < 15; n++) {
        UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy + (n + 4) * 8, UI_SPRITE_FRAME_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(panel->pos.vx, panel->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy + 152, UI_SPRITE_FRAME_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    if (panel->message_id != 0) {
        UI_SpriteDraw(panel->pos.vx + 8, panel->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy, UI_SPRITE_MARK_RIGHT, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(panel->pos.vx + (n + 1) * 8, panel->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
}

#include "overlays/menu/shared/Menu_DrawPanelFrame.h"

/* func_801D8A78 */
#include "overlays/menu/shared/Menu_DrawEquipChoiceWindow.h"

#include "overlays/menu/shared/SAVE_DrawSlotRow.h"

#include "overlays/menu/shared/SAVE_DrawPortTabs.h"
