#include "shop_00.h"
#include "hooks/gameplay.h"
#include "hooks/mods.h"
#include "hooks/viewport.h"

/* The skill ink steps and their sub steps. */

/* The skill ink steps and their sub steps. */

static void Menu_SkillInkInitPanels(void);

/* func_801DF978 */
MATCH void Menu_UpdateSkillInk(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSubStepHandlers, g_MenuStep.sub_step);
}

/* File-local declarations: D_801E6260 and Menu_SkillInkInitPanels are not shared with other targets yet, so they stay owned by this translation unit. */

/* func_801DF9B4 */
MATCH void Menu_SkillInkOpen(void) {
    u8* counter;
    u8  count;

#if HOOK_PROVIDER_ENABLED
    {
        s32 order = HOOK_VALUE(HOOK_SORT_ORDER, HOOK_SORT_ORDER_NONE, HOOK_SORT_LIST_ABILITY_STOCK);
        if (order == HOOK_SORT_ORDER_AP_DESC || order == HOOK_SORT_ORDER_AP_ASC) {
            Menu_UpdateAbilityStockSort(order);
        }
    }
#endif
    Menu_SkillInkInitPanels();
    counter                 = &g_MenuStep.sub_step;
    count                   = *counter;
    g_SkillInkCommandCursor = 0;
    *counter                = count + 1;
}

/* func_801DF9EC */
MATCH void Menu_SkillInkChooseCommand(void) {
    s32  input;
    s8   selected;
    u8   has_item;
    u16  item_count;
    u16* pressed;
    /* FAKE: reuse a1 for the panel number and member byte instead of a3. */
    FAKE_REG(u8, panel_value, "a1");

    selected                               = g_SkillInkCommandCursor;
    g_UIPanelTasks[1].v.selection.selected = 0xFF;
    g_UIPanelTasks[0].u.addr.cells[0]      = selected + 0x73;
    if (g_UIPanelTasks[1].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[1].pos.vx + selected * 0x30;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[1].pos.vy + 4;
    } else {
        g_UIPanelTasks[21].active = 0;
    }

    pressed = &g_PadStates[0].pressed;
    input   = INPUT_GetRepeatedButtons(*pressed & (PADLleft | PADLright));
    if (input & (PADLleft | PADLright)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_SkillInkCommandCursor ^= 1;
    }
    if (*pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*(s8*)&g_SkillInkCommandCursor != 0) {
            has_item = SKILL_INK_FREE();
            if (has_item == 0) {
                item_count = Item_Count(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 0);
                if (item_count == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    return;
                }
            }
            has_item = SKILL_INK_FREE();
            if (has_item == 0) {
                g_MenuPhaseSubStep++;
                g_MenuYesNoCursor = 1;
            } else {
                /* FAKE: hold the confirm sound argument in a0 during panel setup. */
                FAKE_REG(u32, confirm_sound, "a0");

                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                confirm_sound = EMI_SE_ID(SND_BANK_COMMON, 3);
                /* FAKE: load the sound argument before the panel number. */
                FAKE_BARRIER();
                g_SkillInkMemberIndex             = 0;
                g_UIPanelTasks[2].mode            = 13;
                g_UIPanelTasks[2].state           = 2;
                panel_value                       = 7;
                g_UIPanelTasks[2].active          = 1;
                g_UIPanelTasks[2].pos.vx          = VIEWPORT_PANEL_OFF_LEFT(-150);
                g_UIPanelTasks[3].state           = 2;
                g_UIPanelTasks[2].pos.vy          = 116;
                g_UIPanelTasks[3].active          = 1;
                g_UIPanelTasks[3].v.skills.cursor = 0;
                g_UIPanelTasks[2].panel           = panel_value;
                g_UIPanelTasks[3].mode            = 12;
                g_UIPanelTasks[3].v.skills.mark   = 0xFF;
                g_UIPanelTasks[3].panel           = panel_value;
                panel_value                       = g_SkillInkMemberIds[0];
                g_UIPanelTasks[2].v.skills.member = panel_value;
                g_UIPanelTasks[3].flags           = 0;
                g_UIPanelTasks[3].v.skills.member = panel_value;
                g_UIPanelTasks[3].pos.vx          = VIEWPORT_PANEL_OFF_RIGHT();
                g_UIPanelTasks[3].pos.vy          = 62;
                g_MenuPhaseState                  = 1;
                g_MenuStep.sub_step++;
                SND_SEPlay(confirm_sound);
                g_UIPanelTasks[1].v.selection.selected = g_SkillInkCommandCursor;
                g_MenuSelectValue                      = 5;
                return;
            }
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_UIPanelTasks[4].panel           = 7;
            g_UIPanelTasks[4].mode            = 11;
            g_BattleMessageState              = 3;
            g_UIPanelTasks[4].active          = 1;
            g_UIPanelTasks[4].v.skills.mark   = 0xFF;
            g_UIPanelTasks[4].v.skills.member = 0;
            g_UIPanelTasks[4].v.skills.cursor = 0;
            g_UIPanelTasks[4].flags           = 0;
            g_UIPanelTasks[4].pos.vx          = VIEWPORT_PANEL_OFF_LEFT(-170);
            g_UIPanelTasks[4].pos.vy          = 62;
            g_MenuStep.sub_step += 2;
        }
        g_UIPanelTasks[1].v.selection.selected = g_SkillInkCommandCursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_MenuSelectValue = 5;
        g_MenuPhaseState  = 0;
    } else if (*pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[0].state   = 1;
        g_UIPanelTasks[1].state   = 1;
        g_UIPanelTasks[21].active = 0;
        has_item                  = Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN);
        if (has_item == 0) {
            g_UIPanelTasks[6].state = 1;
        }
        g_MenuSelectValue  = 5;
        g_MenuPhaseSubStep = 4;
    }
}

/* func_801DFDB8 */
MATCH void Menu_UpdateSkillInkSub2(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub2StepHandlers, g_MenuStep.state);
}

/* func_801DFDF4 */
MATCH void Menu_SkillInkSub2Step0(void) {
    s8*  toggle;
    u16* pad;
    s32  side;
    u8   ff;
    u8   count;
    u8   tbl;
    u8   tbl2;
    /* FAKE: pin keeps the shared constant 2 in the retail v1 home. */
    FAKE_REG(u8, two, "v1");

    toggle                = &g_MenuYesNoCursor;
    pad                   = &g_PadStates[0].pressed;
    g_ShopHeaderMessageId = 0x36;
    g_UICursorPanelActive = 1;
    side                  = 1 - *toggle;
    g_UICursorPanelX      = g_MenuHeaderPanelX + (Shl32(side, 5)) + 0xDE;
    g_UICursorPanelY      = g_MenuHeaderPanelY + 5;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *toggle ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_SkillInkMemberIndex = 0;
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 1, 0);
            two                     = 2;
            g_MenuCommandPanelId    = 7;
            g_MenuCommandPanelMode  = 0xD;
            g_MenuCommandPanelState = two;
            *g_UIPanelTailBytes     = 1;
            tbl                     = g_SkillInkMemberIds[g_SkillInkMemberIndex];
            g_ShopSkillPanelState   = two;
            /* FAKE: the block steers regalloc */
            do {
                count               = g_MenuPhaseState;
                g_MenuCommandPanelX = VIEWPORT_PANEL_OFF_LEFT(-0x96);
            } while (0);
            /* FAKE: the block steers regalloc */
            do {
                g_MenuCommandPanelY     = 0x74;
                g_ShopSkillPanelMode    = 0xC;
                ff                      = 0xFF;
                g_ShopSkillPanelId      = 7;
                g_ShopSkillPanelActive  = 1;
                g_MenuCommandPanelParam = tbl;
            } while (0);
            tbl2 = g_SkillInkMemberIds[g_SkillInkMemberIndex];
            /* FAKE: the block steers the tail block's scheduling. */
            do {
                count++;
                g_ShopSkillPanelMark   = ff;
                g_ShopSkillPanelX      = VIEWPORT_PANEL_OFF_RIGHT();
                g_ShopSkillPanelCursor = 0;
                g_ShopSkillPanelFlags  = 0;
                g_ShopSkillPanelY      = 0x3E;
                g_MenuPhaseState       = count;
                g_ShopSkillPanelMember = tbl2;
            } while (0);
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseSubStep -= 1;
        return;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseSubStep -= 1;
    }
}

/* func_801E0028 */
MATCH void Menu_SkillInkSub2Step1(void) {
    volatile u8* p;
    u8           val;

    SHOP_TICK_COUNTDOWN_AND_STEP();
}

/* func_801E006C */
MATCH void Menu_SkillInkSub2Step2(void) {
    s32 input;
    /* FAKE: pin keeps the shared 0xFF constant in a0, so its load schedules before the other constants. */
    FAKE_REG(s32, ff, "a0");

    UI_MessageSetVariable(0, 5, g_SaveData.characters[g_SkillInkMemberIds[g_SkillInkMemberIndex]].name);
    g_ShopHeaderMessageId = 0x75;
    if (g_UIPanelTasks[3].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[3].pos.vx;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[21].pos.vx + 0x2A;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[3].pos.vy + 7;
    } else {
        g_UIPanelTasks[21].active = 0;
    }
    input = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[3].flags = 0x32;
        g_SkillInkMemberIndex   = g_SkillInkMemberIndex - 1;
        if (((s8)g_SkillInkMemberIndex) < 0) {
            g_SkillInkMemberIndex = g_SkillInkMemberCount - 1;
        }
    } else if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[3].flags = 0x31;
        g_SkillInkMemberIndex += 1;
        if ((g_SkillInkMemberIndex) > (g_SkillInkMemberCount - 1)) {
            g_SkillInkMemberIndex = 0;
        }
    }
    g_UIPanelTasks[2].v.skills.member = g_SkillInkMemberIds[g_SkillInkMemberIndex];
    g_UIPanelTasks[3].v.skills.member = g_SkillInkMemberIds[g_SkillInkMemberIndex];
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        input                             = 1;
        g_UIPanelTasks[3].state           = 3;
        g_UIPanelTasks[4].panel           = 7;
        g_UIPanelTasks[4].mode            = 0xB;
        g_BattleMessageState              = 2;
        ff                                = 0xFF;
        g_UIPanelTasks[3].v.skills.mark   = ff;
        g_UIPanelTasks[4].v.skills.mark   = ff;
        g_UIPanelTasks[2].state           = input;
        g_UIPanelTasks[4].active          = input;
        g_UIPanelTasks[4].v.skills.member = 0;
        g_UIPanelTasks[4].v.skills.cursor = 0;
        g_UIPanelTasks[4].pos.vx          = VIEWPORT_PANEL_OFF_RIGHT();
        g_UIPanelTasks[4].pos.vy          = 0x3E;
        g_UIPanelTasks[4].flags           = 0;
        (*((s8*)(&g_MenuStep.state)))++;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[2].state = 1;
        g_UIPanelTasks[3].state = 1;
        (*((s8*)(&g_MenuStep.sub_step)))--;
    }
}

/* func_801E032C */
MATCH void Menu_SkillInkSub2Step3(void) {
    s32 input;
    s32 row;
    u8* cell;
    u8* entry;
    u8* cursor;
    u8* index;
    u8  previous;
    s8  next;

    entry                 = (u8*)&g_SaveData.characters[g_UIPanelTasks[3].v.skills.member] +
                            DECOMP_OFFSETOF(Character, abilities.skill) + g_UIPanelTasks[3].v.skills.cursor;
    g_ShopHeaderMessageId = g_Abilities[*entry].description;
    if (g_UIPanelTasks[3].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[3].pos.vx + 7;
        row                       = g_UIPanelTasks[3].v.skills.cursor * 0xD + 0x1A;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[3].pos.vy + row;
    } else {
        g_UIPanelTasks[21].active = 0;
    }
    input    = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    cursor   = &g_UIPanelTasks[3].v.skills.cursor;
    previous = *cursor;
    if (input & PADLup) {
        next    = previous - 1;
        *cursor = next;
        if (next < 0) {
            *cursor = 0;
        }
    } else if (input & PADLdown) {
        next    = previous + 1;
        *cursor = next;
        if ((u8)next >= 0xA) {
            *cursor = 9;
        }
    }
    index = &g_UIPanelTasks[3].v.skills.cursor;
    if (previous != *index) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    g_UIPanelTasks[3].v.skills.mark = GAME_NONE;
    cell                            = (u8*)&g_SaveData.characters[g_UIPanelTasks[3].v.skills.member] +
                                      DECOMP_OFFSETOF(Character, abilities.skill) + *index;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_UIPanelTasks[3].v.skills.mark = *index;
        step                            = &g_MenuPhaseState;
        (*step)++;
        return;
    }
    if (g_PadStates[0].pressed & PADRleft) {
        if (*cell != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Char_AbilityAdd(*cell, 0, 1, 0);
            *cell = 0;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[2].state         = 2;
        g_UIPanelTasks[3].state         = 4;
        g_UIPanelTasks[3].v.skills.mark = GAME_NONE;
        g_BattleMessageState            = 1;
        step                            = &g_MenuPhaseState;
        (*step)--;
    }
}

/* func_801E05E0 */
MATCH void Menu_SkillInkSub2Step4(void) {
    s32 pad;
    s32 cursor_y;
    u16 cue;
    u32 scroll;
    u32 scroll_hi;
    u8* item_ptr;
    u8* cursor_ptr;
    u8  slot;
    u8  swapped;
    u8  new_scroll;
    u8  old;

    g_ShopHeaderMessageId = LOH(g_Abilities[g_SaveData.ability_stock[g_ShopSkillListCursor]].description);
    g_UICursorPanelActive = 1;
    g_UICursorPanelX      = g_MenuListPanelX + 7;
    cursor_y              = ((g_ShopSkillListCursor - g_ShopSkillListFirst) * 0xD) + 0x1A;
    g_UICursorPanelY      = cursor_y + g_MenuListPanelY;
    pad                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown | PADL1 | PADR1));
    old                   = g_ShopSkillListCursor;
/* Steps cursor and page-scroll state for the 128-entry Skill Ink note list. */
#define MENU_SKILL_INK_LIST_SCROLL()                                    \
    if (pad & PADLup) {                                                 \
        if (old != 0) {                                                 \
            g_ShopSkillListCursor -= 1;                                 \
        }                                                               \
        if ((u8)g_ShopSkillListCursor < (u8)g_ShopSkillListFirst) {     \
            g_ShopSkillListScroll = 0xF0;                               \
        }                                                               \
    } else if (pad & PADLdown) {                                        \
        if (old < 0x7FU) {                                              \
            g_ShopSkillListCursor += 1;                                 \
        }                                                               \
        if ((s32)g_ShopSkillListCursor >= (g_ShopSkillListFirst + 9)) { \
            g_ShopSkillListScroll = 0x10;                               \
        }                                                               \
    } else if (pad & PADL1) {                                           \
        scroll = g_ShopSkillListFirst & BYTE_MASK;                      \
        if (scroll == 0) {                                              \
            g_ShopSkillListCursor = 0;                                  \
        } else if (scroll < 9U) {                                       \
            g_ShopSkillListCursor -= g_ShopSkillListFirst;              \
            g_ShopSkillListFirst = 0;                                   \
        } else {                                                        \
            g_ShopSkillListCursor -= 9;                                 \
            new_scroll = g_ShopSkillListFirst - 9;                      \
            goto next_step;                                             \
        }                                                               \
    } else if (pad & PADR1) {                                           \
        scroll_hi = g_ShopSkillListFirst & BYTE_MASK;                   \
        if (scroll_hi == 0x77) {                                        \
            g_ShopSkillListCursor = 0x7F;                               \
        } else {                                                        \
            if (scroll_hi >= 0x6FU) {                                   \
                scroll                = g_ShopSkillListCursor + 0x77;   \
                g_ShopSkillListCursor = scroll - g_ShopSkillListFirst;  \
                new_scroll            = 0x77;                           \
            } else {                                                    \
                g_ShopSkillListCursor += 9;                             \
                new_scroll = g_ShopSkillListFirst + 9;                  \
            }                                                           \
        next_step:                                                      \
            g_ShopSkillListFirst = new_scroll;                          \
        }                                                               \
    }

    MENU_SKILL_INK_LIST_SCROLL();
    cursor_ptr = &g_ShopSkillListCursor;
    if (old != *cursor_ptr) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_ShopSkillListScroll == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            item_ptr = (u8*)&g_SaveData.characters[g_ShopSkillPanelMember] +
                       DECOMP_OFFSETOF(Character, abilities.skill) + g_ShopSkillPanelCursor;
            slot     = g_SaveData.ability_stock[*cursor_ptr];
            if ((slot != 0) || (*item_ptr != 0)) {
                swapped                               = *item_ptr;
                *item_ptr                             = slot;
                g_SaveData.ability_stock[*cursor_ptr] = swapped;
                cue                                   = 0x103;
                goto after_check;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        cue = 0x106;
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        after_check:
            SND_SEPlay(cue);
            g_MenuStep.state -= 1;
        }
    }
}

/* func_801E092C */
MATCH void Menu_UpdateSkillInkSub3(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub3StepHandlers, g_MenuStep.state);
}

/* func_801E0968 */
MATCH void Menu_SkillInkSub3Step0(void) {
    u8* delay_ptr;
    u8  count;

    delay_ptr = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*delay_ptr)) {
        g_UIPanelTasks[5].panel                = 7;
        g_UIPanelTasks[5].mode                 = 0xE;
        g_UIPanelTasks[5].active               = 1;
        g_UIPanelTasks[5].v.selection.selected = GAME_NONE;
        g_UIPanelTasks[5].pos.vx               = 0xC8;
        g_UIPanelTasks[5].v.selection.cursor   = 0;
        g_UIPanelTasks[5].pos.vy               = 0x3F;
        count                                  = g_MenuPhaseState;
        g_MenuPhaseState                       = count + 1;
    }
}

/* func_801E09F4 */
MATCH void Menu_SkillInkSub3Step1(void) {
    s32 raw;
    s32 buttons;
    u16 sum;
    u8  count;
    u8* flag;
    u8  count2;
    u8* flag2;

    g_ShopHeaderMessageId     = 0x18;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[5].pos.vx + 5;
    sum                       = (g_UIPanelTasks[5].v.selection.cursor << 4) + 0x1A;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[5].pos.vy + sum;
    buttons                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (buttons & PADLup) {
        u8 next;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        next                                 = g_UIPanelTasks[5].v.selection.cursor - 1;
        g_UIPanelTasks[5].v.selection.cursor = next;
        if ((s8)next < 0) {
            g_UIPanelTasks[5].v.selection.cursor = 2;
        }
    } else if (buttons & PADLdown) {
        u8 next;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        next                                 = g_UIPanelTasks[5].v.selection.cursor + 1;
        g_UIPanelTasks[5].v.selection.cursor = next;
        if ((next & BYTE_MASK) >= 3U) {
            g_UIPanelTasks[5].v.selection.cursor = 0;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        raw = g_UIPanelTasks[5].v.selection.cursor & BYTE_MASK;
        if (raw == 0) {
            (void)HOOK_EVENT(HOOK_SORT_SELECTED, HOOK_SORT_LIST_ABILITY_STOCK, HOOK_SORT_ORDER_MANUAL);
            flag                                   = &g_MenuStep.state;
            count                                  = *flag;
            g_UIPanelTasks[5].v.selection.selected = g_UIPanelTasks[5].v.selection.cursor;
            *flag                                  = count + 1;
            return;
        }
        Menu_UpdateAbilityStockSort(raw);
        (void)HOOK_EVENT(HOOK_SORT_SELECTED, HOOK_SORT_LIST_ABILITY_STOCK, raw);
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        flag2                    = &g_MenuStep.sub_step;
        g_UIPanelTasks[5].active = 0;
        count2                   = *flag2;
        g_BattleMessageState     = 4;
        *flag2                   = count2 - 2;
    }
}

/* Moves the ability-stock cursor and swaps two stock entries on confirm. */
/* func_801E0BAC */
MATCH void Menu_SkillInkSub3Step2(void) {
    s32  pad;
    s32  cursor_y;
    u32  scroll;
    u32  scroll_hi;
    u16* desc;
    u8   slot;
    u8   swapped;
    u8   new_scroll;
    u8   old;

    desc                  = (u16*)&g_Abilities[g_SaveData.ability_stock[g_ShopSkillListCursor]].description;
    g_ShopHeaderMessageId = *desc;
    g_UICursorPanelActive = 1;
    g_UICursorPanelX      = g_MenuListPanelX;
    cursor_y              = ((g_ShopSkillListCursor - g_ShopSkillListFirst) * 0xD) + 0x1A;
    g_UICursorPanelY      = cursor_y + g_MenuListPanelY;
    pad                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown | PADL1 | PADR1));
    old                   = g_ShopSkillListCursor;
    MENU_SKILL_INK_LIST_SCROLL();
    if (old != g_UIPanelTasks[4].v.skills.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_ShopSkillListScroll == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (g_UIPanelTasks[4].v.skills.mark == GAME_NONE) {
                if (g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.cursor] != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_UIPanelTasks[4].v.skills.mark = g_UIPanelTasks[4].v.skills.cursor;
                    return;
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            slot    = g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.cursor];
            swapped = g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.mark];
            g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.mark]   = slot;
            g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.cursor] = swapped;
            g_UIPanelTasks[4].v.skills.mark                             = GAME_NONE;
            return;
        }
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            if (g_UIPanelTasks[4].v.skills.mark == GAME_NONE) {
                g_ShopSortSelected = GAME_NONE;
                g_MenuStep.state -= 1;
                return;
            }
            g_UIPanelTasks[4].v.skills.mark = GAME_NONE;
        }
    }
}

/* func_801E0F28 */
MATCH void Menu_SkillInkWaitClose(void) {
    Menu_TickCountdown();
}

/* func_801E0F78 */
MATCH static void Menu_SkillInkInitPanels(void) {
    u8 count;

    g_SkillInkMemberCount = 0;
    for (count = 0; count < CHAR_INDEX_COUNT; count++) {
        if (g_SaveData.characters[count].party_flags & PARTY_FLAG_JOINED) {
            g_SkillInkMemberIds[g_SkillInkMemberCount++] = count;
        }
    }

    g_UIPanelTasks[0].panel                = 7;
    g_UIPanelTasks[0].mode                 = 0;
    g_UIPanelTasks[0].state                = 2;
    g_UIPanelTasks[0].active               = 1;
    g_UIPanelTasks[0].v.vars[2]            = 0;
    g_UIPanelTasks[0].pos.vx               = 0x14;
    g_UIPanelTasks[0].pos.vy               = -0x14;
    g_UIPanelTasks[1].panel                = 7;
    g_UIPanelTasks[1].mode                 = 2;
    g_UIPanelTasks[1].state                = 2;
    g_UIPanelTasks[1].active               = 1;
    g_UIPanelTasks[1].v.selection.cursor   = 4;
    g_UIPanelTasks[1].v.selection.selected = GAME_NONE;
    g_UIPanelTasks[1].pos.vx               = 0x70;
    g_UIPanelTasks[1].pos.vy               = -0x14;
    g_UIPanelTasks[21].panel               = 7;
    g_UIPanelTasks[21].mode                = 3;
    g_UIPanelTasks[21].v.vars[2]           = 4;
    g_UIPanelTasks[21].active              = 0;
    if (!(Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN) & BYTE_MASK)) {
        g_UIPanelTasks[6].panel  = 7;
        g_UIPanelTasks[6].mode   = 0x12;
        g_UIPanelTasks[6].state  = 2;
        g_UIPanelTasks[6].active = 1;
        g_UIPanelTasks[6].pos.vx = VIEWPORT_PANEL_OFF_RIGHT();
        g_UIPanelTasks[6].pos.vy = 0x26;
    }
}

/* Merged from menu_ability_stock.c */
/* The ability stock: its list screen and the sort by cost. */

/* Draws one ability row, adding a drop-shadow lift when the row is selected or marked. */
#define SHOP_DRAW_ABILITY_LIST_ROW(x, y, shade, level, name, cost, highlighted)                 \
    if (highlighted) {                                                                          \
        UI_ListDrawAbilityRow((x), (s16)((y) + 0x1A), UI_TEXT_DIM, (level), (name), (cost), 1); \
        UI_ListDrawAbilityRow((x), (s16)((y) + 0x18), (shade), (level), (name), (cost), 0);     \
    } else {                                                                                    \
        UI_ListDrawAbilityRow((x), (s16)((y) + 0x1A), 0, (level), (name), (cost), 0);           \
    }

/* Draws the ability stock panel. */
/* func_801E112C */
MATCH void Shop_DrawAbilityStock(MenuPanelTask* task) {
    u8       row_offset;
    u8       count;
    u8       offset;
    u8       shade;
    u8       i;
    u16      y;
    s32      mask;
    s32      level;
    s32      title_x;
    u8*      types;
    Ability* ability;

    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    types =
        g_SaveData.ability_stock + (UI_ScrollList(&task->v.rows.first, &row_offset, &count, &task->flags) & BYTE_MASK);
    y = task->pos.vy + (s8)row_offset;
    for (i = 0; i < count + 9; i++) {
        if (*types != 0) {
            ability = (Ability*)&g_Abilities[*types];
            mask    = ((u32)task->flags >> 4) ^ 0xF;
            mask    = (mask != 0) ? -1 : 0;
            offset  = count & mask;
            level   = Char_AbilityGetElement(*types);
            shade   = (task->v.rows.first + i == task->v.rows.mark + offset) * 2;
            SHOP_DRAW_ABILITY_LIST_ROW((s16)(task->pos.vx + 7), y, shade, level, ability->name, ability->cost,
                                       task->v.rows.first + i == task->v.rows.cursor + offset ||
                                           task->v.rows.first + i == task->v.rows.mark + offset);
        }
        types++;
        y += 13;
    }
    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_TOP_HEIGHT, task->v.rows.shaded, g_SaveData.window_style);
    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 146) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_BOTTOM_HEIGHT, task->v.rows.shaded, g_SaveData.window_style);
    title_x = (Game_ReadCommand(g_SkillInkNoteTitle) & BYTE_MASK) * 4 - 0x4E;
    UI_TextDraw((task->pos.vx - title_x), (task->pos.vy + 7), UI_TEXT_NORMAL, MENU_LABEL_LENGTH, g_SkillInkNoteTitle);
    TEXT_Format(g_UITextFormatBuffer, g_MenuAbilityStockCountFormat,
                Party_CountAbilities(CHAR_INDEX_RYU, 0xFF, 0) & BYTE_MASK, 0x80);
    UI_TextDrawGlyphString((task->pos.vx + 85), (task->pos.vy + 146), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_ShopLine1Run, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_ShopLine2Run, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 10; i++) {
        UI_SpriteDraw(task->pos.vx + (i + 5) * 8, task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 15; i++) {
        UI_SpriteDraw(task->pos.vx, task->pos.vy + (i + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + 24, UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 12; i++) {
        UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + (i + 5) * 8, UI_SPRITE_LIST_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + 136, UI_SPRITE_LIST_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx, task->pos.vy + 144, UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 9; i++) {
        UI_SpriteDraw(task->pos.vx + (i + 1) * 8, task->pos.vy + 144, UI_SPRITE_LIST_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 80, task->pos.vy + 144, UI_SPRITE_LIST_BOTTOM_JOIN, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 6; i++) {
        UI_SpriteDraw(task->pos.vx + (i + 11) * 8, task->pos.vy + 144, UI_SPRITE_LIST_COUNT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + 144, UI_SPRITE_LIST_COUNT_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_ListDrawScrollbar(g_SaveData.ability_stock, task->v.rows.first, task->pos.vx + 144, task->pos.vy + 24, 9, 0x80,
                         0x74);
}

/* Draws the skill-ability list panel of one character. */
/* func_801E1710 */
MATCH void Shop_DrawSkillList(MenuPanelTask* task) {
    Ability* ability;
    u8*      list;
    u8*      record;
    s32      level;
    u8       shade;
    s32      name_width;
    u16      y;
    u8       flags;
    u8       n;

    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, 146, 160, UI_WINDOW_STYLE_PLAIN,
                  CHARACTER_BLOCK->window_style);
    n    = 0;
    y    = task->pos.vy;
    list = &CHARACTER_BLOCK->records[task->v.skills.member][DECOMP_OFFSETOF(Character, abilities.skill)];
    do {
        if (*list != 0) {
            level   = Char_AbilityGetElement(*list);
            shade   = (n == task->v.skills.mark) * 2;
            ability = (Ability*)&g_Abilities[*list];
            SHOP_DRAW_ABILITY_LIST_ROW((s16)(task->pos.vx + 7), y, shade, level, ability->name, ability->cost,
                                       n == task->v.skills.cursor || n == task->v.skills.mark);
        }
        n++;
        y += 13;
        list++;
    } while (n < 10);
    record     = g_SaveData.characters[task->v.skills.member].name;
    name_width = Game_ReadCommand(record);
    if ((u8)name_width >= 6) {
        name_width = 5;
    }
    UI_TextDraw((task->pos.vx - (u32)((u8)name_width * 6 - 72)), (task->pos.vy + 7), UI_TEXT_NORMAL,
                CHARACTER_NAME_LENGTH, record);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->flags & MENU_LIST_FLAG_TAB_2) ? g_ShopLine1FlagRun : g_ShopLine1Run, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx - 8, task->pos.vy,
                     (task->flags & MENU_LIST_FLAG_TAB_1) ? g_ShopLine3FlagRun : g_ShopLine3Run, UI_SPRITE_ALT_PAGE);
    flags = task->flags;
    if (!(flags & MENU_LIST_FRAME_MASK)) {
        task->flags = 0;
    } else {
        task->flags = flags - MENU_LIST_FRAME_STEP;
    }
    for (n = 0; n < 9; n++) {
        UI_SpriteDraw(task->pos.vx + (n + 5) * 8, task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(task->pos.vx, task->pos.vy + (n + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + 24, UI_SPRITE_FRAME_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (n = 0; n < 15; n++) {
        UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + (n + 4) * 8, UI_SPRITE_FRAME_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx, task->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + 152, UI_SPRITE_FRAME_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    for (n = 0; n < 16; n++) {
        UI_SpriteDraw(task->pos.vx + (n + 1) * 8, task->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
}

/* func_801E1B80 */
MATCH void Menu_UpdateAbilityStockSort(s32 cursor_row) {
    g_AbilityStockCommands[cursor_row & BYTE_MASK]();
}

/* func_801E1BB8 */
MATCH static void Shop_SwapSkillBytes(u8* first, u8* second) {
    Menu_SwapEntries(first, second);
}

/* func_801E1BCC */
MATCH void Menu_PackAbilityStock(void) {
    u8* abilities;
    u8  i;
    u8  j;

    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT - 1; i++) {
        abilities = g_SaveData.ability_stock;
        for (j = 0; j < ABILITY_STOCK_SLOT_COUNT - 1 - i; j++) {
            if (*abilities == 0 && *(abilities + 1) != 0) {
                Shop_SwapSkillBytes(abilities, abilities + 1);
            }
            abilities++;
        }
    }
}

/* Indexed at each use so the symbol address rematerializes per access (no held base pointer). */

/* func_801E1C88 */
MATCH void Menu_SortAbilityStockByCostDescending(void) {
    u8* abilities;
    u8  i;
    u8  j;
    u8  current;
    u8  nxt;

    Menu_PackAbilityStock();
    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT - 1; i++) {
        abilities = g_SaveData.ability_stock;
        for (j = 0; j < ABILITY_STOCK_SLOT_COUNT - 1 - i; j++) {
            current = *abilities;
            if (current != 0) {
                nxt = *(abilities + 1);
                if ((nxt != 0) && (g_Abilities[current].cost < g_Abilities[nxt].cost)) {
                    Shop_SwapSkillBytes(abilities, abilities + 1);
                }
            }
            abilities++;
        }
    }
}

/* Indexed at each use so the symbol address rematerializes per access (no held base pointer). */

/* func_801E1D84 */
MATCH void Menu_SortAbilityStockByCostAscending(void) {
    u8* abilities;
    u8  i;
    u8  j;
    u8  current;

    Menu_PackAbilityStock();
    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT - 1; i++) {
        abilities = g_SaveData.ability_stock;
        for (j = 0; j < ABILITY_STOCK_SLOT_COUNT - 1 - i; j++) {
            current = *abilities;
            if ((current != 0) && (*(abilities + 1) != 0) &&
                (g_Abilities[current].cost > g_Abilities[*(abilities + 1)].cost)) {
                Shop_SwapSkillBytes(abilities, abilities + 1);
            }
            abilities++;
        }
    }
}

/* func_801E1E80 */
MATCH void Shop_DrawSkillInkCount(s16 panel_x, s16 panel_y) {
    s16 x;
    s16 y;
    s16 base_x;
    s16 base_y;
    s32 scaled_y;
    s32 value;
    u8  i;

    x      = panel_x;
    y      = panel_y;
    base_x = x;
    base_y = y;

    scaled_y = TO_COORD(y);
    UI_WindowDraw(x + 3, y + 3, MENU_PLAY_TIME_WINDOW_WIDTH, MENU_PLAY_TIME_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    y += 4;
    UI_TextDraw(x + 4, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_SkillInkCountLabel);
    value = Item_Count(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 0);
    TEXT_Format(g_UITextFormatBuffer, g_ShopSkillInkCountFormat, value & HALF_MASK);
    UI_TextDrawASCII(x + 52, y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_SpriteDrawRun(x, FIX_INT(scaled_y), g_ShopSkillInkCaptionLeft, 0);
    for (i = 0; i < 9; i++) {
        UI_SpriteDrawRun((base_x + (i * 8)), FIX_INT(scaled_y), g_ShopSkillInkCaptionMiddle, 0);
    }
    UI_SpriteDrawRun(base_x, base_y, g_ShopSkillInkCaptionRight, 0);
}

/* Merged from shop_step9.c */
/* The shop step 9 screens. */

static void Shop_InitStep9MainPanels(void);
static void Shop_InitStep9DetailPanels(void);

/* func_801E200C */
MATCH void Shop_UpdateStep9(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9SubStepHandlers, g_MenuStep.sub_step);
}

/* func_801E2048 */
MATCH void Shop_UpdateStep9Sub0(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub0StepHandlers, g_MenuStep.state);
}

/* func_801E2084 */
MATCH void Shop_Step9Sub0Step0(void) {
    u8 count;

    Shop_InitStep9MainPanels();
    count             = g_MenuPhaseState;
    g_MenuSelectValue = 6;
    g_MenuPhaseState  = count + 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
}

/* func_801E20CC */
MATCH void Shop_Step9Sub0Step1(void) {
    volatile u8* timer;
    u8           temp;
    u8           count;

    timer  = &g_MenuSelectValue;
    temp   = *timer - 1;
    *timer = temp;
    if (temp == 0) {
        count              = g_MenuPhaseSubStep;
        g_MenuPhaseState   = 0;
        g_MenuPhaseSubStep = count + 1;
    }
}

/* func_801E2114 */
MATCH void Shop_UpdateStep9Sub1(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub1StepHandlers, g_MenuStep.state);
}

/* func_801E2150 */
MATCH void Shop_Step9Sub1Step0(void) {
    s32 buttons;
    u16 pad;
    u8  next;
    u8  row;

    g_ShopHeaderMessageId            = 0x32;
    g_UIPanelTasks[21].active        = 1;
    g_UIPanelTasks[8].v.stock.dimmed = 0;
    g_UIPanelTasks[21].pos.vx        = g_UIPanelTasks[1].pos.vx + 4;
    g_UIPanelTasks[21].pos.vy =
        g_UIPanelTasks[1].pos.vy + (g_UIPanelTasks[1].v.rows.cursor - g_UIPanelTasks[1].v.rows.first) * 0xD + 0x1A;
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    row     = g_UIPanelTasks[1].v.rows.cursor;
    if (buttons & PADLup) {
        if (row != 0) {
            g_UIPanelTasks[1].v.rows.cursor = row - 1;
        }
        if (g_UIPanelTasks[1].v.rows.cursor < g_UIPanelTasks[1].v.rows.first) {
            g_UIPanelTasks[1].v.rows.scroll = 0xF0;
        }
    } else if (buttons & PADLdown) {
        if (row < 16) {
            g_UIPanelTasks[1].v.rows.cursor = row + 1;
        }
        if (g_UIPanelTasks[1].v.rows.cursor >= g_UIPanelTasks[1].v.rows.first + 9) {
            g_UIPanelTasks[1].v.rows.scroll = 0x10;
        }
    } else if (buttons & PADL1) {
        if (g_UIPanelTasks[1].v.rows.first == 0) {
            g_UIPanelTasks[1].v.rows.cursor = 0;
        } else if (g_UIPanelTasks[1].v.rows.first < 9) {
            g_UIPanelTasks[1].v.rows.cursor -= g_UIPanelTasks[1].v.rows.first;
            g_UIPanelTasks[1].v.rows.first = 0;
        } else {
            g_UIPanelTasks[1].v.rows.cursor -= 9;
            g_UIPanelTasks[1].v.rows.first -= 9;
        }
    } else if (buttons & PADR1) {
        if (g_UIPanelTasks[1].v.rows.first == 8) {
            g_UIPanelTasks[1].v.rows.cursor = 0x10;
        } else {
            next                            = row + 8;
            g_UIPanelTasks[1].v.rows.cursor = next - g_UIPanelTasks[1].v.rows.first;
            g_UIPanelTasks[1].v.rows.first  = 8;
        }
    }
    if (row != g_UIPanelTasks[1].v.rows.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_UIPanelTasks[1].v.rows.scroll == 0) {
        pad = g_PadStates[0].pressed;
        if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (g_UIPanelTasks[1].flags != GAME_NONE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                Shop_InitStep9DetailPanels();
                g_UIPanelTasks[1].state   = 3;
                g_UIPanelTasks[21].active = 0;
                g_MenuSelectValue         = 8;
                g_MenuPhaseState += 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            }
        } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_UIPanelTasks[0].state   = 1;
            g_UIPanelTasks[1].state   = 1;
            g_UIPanelTasks[21].active = 0;
            g_MenuSelectValue         = 0xA;
            g_MenuPhaseState          = 0;
            g_MenuPhaseSubStep += 1;
        }
    }
}

/* func_801E2474 */
MATCH void Shop_Step9Sub1Step1(void) {
    u8* counter;
    u8  count;

    g_ShopHeaderMessageId         = g_UIPanelTasks[1].flags + 0x122;
    g_UIPanelTasks[1].v.rows.mark = g_UIPanelTasks[1].v.rows.cursor;

    counter = &g_MenuSelectValue;
    count   = *counter;
    if (count != 0) {
        *counter = count - 1;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_UIPanelTasks[1].state       = 2;
        g_UIPanelTasks[2].state       = 1;
        g_UIPanelTasks[3].state       = 1;
        g_UIPanelTasks[1].v.rows.mark = 0x7F;
        *counter                      = 8;
        g_MenuPhaseState++;
    }
}

/* func_801E254C */
MATCH void Shop_Step9Sub1Step2(void) {
    volatile u8* timer;
    u8           temp;

    timer  = &g_MenuSelectValue;
    temp   = *timer - 1;
    *timer = temp;
    if (temp == 0) {
        g_MenuPhaseState -= 2;
    }
}

/* func_801E2590 */
MATCH void Shop_UpdateStep9Sub2(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub2StepHandlers, g_MenuStep.state);
}

/* func_801E25CC */
MATCH void Shop_Step9Sub2Step0(void) {
    volatile u8* p;
    u8           val;

    SHOP_TICK_COUNTDOWN_AND_STEP();
}

/* func_801E2610 */
MATCH void Shop_Step9Sub2Step1(void) {
    u8* counter = &g_MenuStep.state;

    *counter += 1;
}

/* func_801E262C */
MATCH void Shop_Step9Sub2Step2(void) {
    g_MenuStep.step     = 1;
    g_MenuStep.sub_step = 0;
    g_MenuStep.state    = 0;
}

/* func_801E2650 */
MATCH static void Shop_InitStep9MainPanels(void) {
    u8* panel;
    s32 offset;

    panel                     = (u8*)g_UIPanelTasks;
    g_UIPanelTasks[0].panel   = 7;
    g_UIPanelTasks[0].mode    = 0;
    g_UIPanelTasks[0].state   = 2;
    panel[0]                  = 1;
    g_MenuHeaderPanelX        = 0x14;
    /* FAKE: retail reads D_80148336 as s16. */
    (LOH(g_MenuHeaderPanelY)) = -0x14;
    g_UICursorPanelMode       = 3;
    g_ShopHeaderMessageId     = 0;
    g_UICursorPanelId         = 7;
    offset                    = 20 * sizeof(MenuPanelTask);
    panel                     = panel + 21 * sizeof(MenuPanelTask);
    panel[0]                  = 0;
    g_ShopSubPanelMode        = 0xF;
    g_ShopMasterListMark      = 0x7F;
    g_MenuSubPanelX           = VIEWPORT_PANEL_OFF_LEFT(-0x64);
    g_ShopSubPanelId          = 7;
    g_ShopSubPanelState       = 2;
    g_ShopMasterListCursor    = 0;
    g_ShopMasterListFirst     = 0;
    g_ShopMasterListSelected  = 0;
    g_ShopMasterListScroll    = 0;
    g_MenuSubPanelY           = 0x3E;
    panel[-offset]            = 1;
}

/* File-local declarations: shop panel slot flags, type/count/source bytes and frame halfwords are not declared by this target's shop_00.h. */

/* func_801E2724 */
MATCH static void Shop_InitStep9DetailPanels(void) {
    u8* flags = g_UIPanelTailBytes;

    g_UIPanelTasks[2].panel     = 7;
    g_UIPanelTasks[2].mode      = 0x10;
    g_UIPanelTasks[2].state     = 2;
    g_MenuCommandPanelX         = VIEWPORT_PANEL_OFF_RIGHT();
    g_MenuCommandPanelY         = 0x3F;
    g_UIPanelTasks[2].v.vars[2] = g_UIPanelTasks[1].flags;
    *flags                      = 1;
    g_UIPanelTasks[3].mode      = 0x11;
    g_UIPanelTasks[3].pos.vx    = 0xB4;
    g_UIPanelTasks[3].panel     = 7;
    g_UIPanelTasks[3].state     = 2;
    g_UIPanelTasks[3].pos.vy    = 0xF0;
    flags += sizeof(MenuPanelTask);
    *flags = 1;
}

/* File-local declaration: the panel dispatch table selected by panel-task byte 2 is owned by this translation unit. */

/* func_801E27BC */
MATCH void Shop_UpdatePanelMode(void) {
    g_ShopPanelModeHandlers[g_UIPanelCurrent->mode]();
}
