/* The camp menu: its sub steps, the new game start, the config rows, the glyph drawing and the camp steps. */
#include "start_08.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "sys/actor.h"

/* func_801E1680 */
MATCH void Menu_RunConfigStep(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigStepRoutines, g_MenuStep.state);
}

/* func_801E16BC */
MATCH void Menu_ConfigOpen(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigOpenStepRoutines, D_80148653);
}

/* func_801E16F8 */
MATCH void Menu_ConfigFadeIn(void) {
    UI_ModeSet(UI_MODE_FADE_IN);
    D_80148655 = 0;
    D_80148653 += 1;
}

/* func_801E1734 */
MATCH void Menu_ConfigShow(void) {
    Menu_DrawClutStrip(g_WindowClut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    Menu_DrawConfigWindow(0x1C, 0x40);
    func_801E2668(0xFF, 0x70, 0x26);
    if (WINDOW_EFFECT_IDLE()) {
        D_80148654 = 0;
        D_80148653 = 0;
        D_80148652 += 1;
    }
}

/* func_801E17D0 */
MATCH void Menu_ConfigSlideIn(void) {
    u8 next;

    D_80148655 = 0;
    if (D_80148654 == 5) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    Menu_DrawClutStrip(g_WindowClut);
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - D_80148654 * 0x10) & 0xFFF0, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    Menu_DrawConfigWindow((D_80148654 << 6) | 0x1C, 0x40);
    func_801E2668(0xFF, 0x70, 0x26 - D_80148654 * 0x10);
    next       = D_80148654 - 1;
    D_80148654 = next;
    if (next == 0) {
        D_80148654 = 0;
        D_80148653 = 0;
        D_80148652 += 1;
    }
}

extern void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style); /* local: void read; a sibling copy is s32 */

/* func_801E18D0 */
MATCH void Menu_ConfigChooseHeader(void) {
    s32 pressed;

    D_80148654 = 0;
    Menu_DrawClutStrip(g_WindowClut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    WinDrawCueText(28, 19, (u16)((s8)D_80148655 + 0xBC));
    Menu_DrawConfigWindow(0x1C, 0x40);
    func_801E2668(0xFF, 0x70, 0x26);
    UI_CursorDraw((((s8)D_80148655 * 0x30) + 0x76) & 0xFFFE, 42, 0);
    pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & INPUT_DIRECTIONAL);
    if (pressed & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        /* Retail reads this byte signed for the toggle test. */
        if (*(s8*)&D_80148655 == 0) {
            D_80148655 = 1;
        } else {
            D_80148655 = 0;
        }
    }
    if (pressed & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        D_80148655 = 7;
        D_80148652 += 1;
        return;
    }
    if (pressed & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        D_80148655 = 2;
        D_80148652 += 1;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) {
        s8* mode = (s8*)&D_80148655;

        if (*mode == 0) {
            if (g_GameEntryState != 2) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            }
            D_80148653 = 0;
            D_80148654 = 0;
            D_80148652 += 3;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        func_801E2668((u8)*mode, 0x70, 0x26);
        UI_CursorDraw(((*mode * 0x30) + 0x76) & 0xFFFE, 42, 0);
        g_MessageSpeed                  = 1;
        g_InputMasks[INPUT_SLOT_SPEAK]  = PADRdown | PADL2 | PADR2;
        g_InputMasks[INPUT_SLOT_MOVE]   = PADRright;
        g_InputMasks[INPUT_SLOT_ACTION] = PADRup;
        g_InputMasks[INPUT_SLOT_MENU]   = PADRleft;
        g_InputMasks[INPUT_SLOT_VIEW]   = PADR1;
        g_WindowStyle                   = 0;
        g_WindowClut                    = 0;
        g_SndMono                       = 0;
        D_80144954                      = 0;
        D_80144955                      = 0;
        g_AutoRun                       = 0;
        g_InputMasks[INPUT_SLOT_CHANGE] = PADL1;
        return;
    }
    if (g_GameEntryState == 2) {
        if (g_PadStates[0].pressed & PADstart) {
            goto advance;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) {
        goto advance; /* Shared advance block, as in retail. */
    }
    return;
advance:
    if (g_GameEntryState != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    D_80148654 = 0;
    D_80148653 = 0;
    D_80148652 += 3;
}

/* Settings list: draws the selected row, applies the row's toggle, then moves the selection. */
/* func_801E1C20 */
MATCH void Menu_ConfigChooseOption(void) {
    u8*  selection;
    u8*  option;
    u8*  timer;
    u8*  step;
    u16* pad;
    u8   next;
    s32  input;

    selection = &D_80148655;
    Menu_DrawClutStrip(g_WindowClut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    WinDrawCueText(28, 19, (u16)((s8)*selection + 0xBC));
    Menu_DrawConfigWindow(0x1C, 0x40);
    func_801E2668(*selection, 0x70, 0x26);
    switch ((s8)*selection - 2) {
        case 0:
            if (g_PadStates[0].pressed & PADLright) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_MessageSpeed;
                next    = *option + 1;
                *option = next;
                if ((s8)next >= 3) {
                    *option = 0;
                }
            } else if (g_PadStates[0].pressed & PADLleft) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_MessageSpeed;
                next    = *option - 1;
                *option = next;
                if ((s8)next < 0) {
                    *option = 2;
                }
            }
            break;
        case 1:
            if (g_PadStates[0].pressed & PADLright) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_WindowStyle;
                next    = *option + 1;
                *option = next;
                if ((s8)next >= 4) {
                    *option = 0;
                }
            } else if (g_PadStates[0].pressed & PADLleft) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_WindowStyle;
                next    = *option - 1;
                *option = next;
                if ((s8)next < 0) {
                    *option = 3;
                }
            }
            break;
        case 2:
            if (g_PadStates[0].pressed & PADLleft) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_WindowClut;
                next    = *option - 1;
                *option = next;
                if ((s8)next < 0) {
                    *option = 3;
                }
            } else if (g_PadStates[0].pressed & PADLright) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_WindowClut;
                next    = *option + 1;
                *option = next;
                if ((s8)next >= 4) {
                    *option = 0;
                }
            }
            break;
        case 3:
            if (g_PadStates[0].pressed & (PADLright | PADLleft)) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SndMono_nv;
                next    = *option ^ 1;
                *option = next;
                if (next == 0) {
                    SsSetStereo();
                } else {
                    SsSetMono();
                }
            }
            break;
        case 4:
            if (g_PadStates[0].pressed & (PADLright | PADLleft)) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_AutoRun;
                next    = *option ^ 1;
                *option = next;
            }
            break;
        case 5:
            if (g_PadStates[0].pressed & (g_InputMasks[MENU_INPUT_CONFIRM] | PADLright | PADLleft)) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                D_80148655 = 8;
                D_80148652++;
                return;
            }
            break;
    }
    pad   = &g_PadStates[0].pressed;
    input = INPUT_REPEATED(*pad, INPUT_DIRECTIONAL);
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        D_80148654 = 0;
        D_80148655--;
        if ((s8)D_80148655 < 2) {
            D_80148655 = 0;
            D_80148652--;
        }
    } else if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        D_80148654 = 0;
        D_80148655++;
        if ((s8)D_80148655 >= 8) {
            D_80148655 = 0;
            D_80148652--;
        }
    } else if (*pad & (g_InputMasks[MENU_INPUT_CANCEL] | PADstart)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        step       = &D_80148652;
        D_80148655 = 0;
        (*step)--;
    }
    timer = &D_80148654;
    if (*timer < 3) {
        (*timer)++;
    }
}

#ifdef NON_MATCHING
/* Settings screen: draws the option rows and rebinds a pressed button to its input slot. */
/* func_801E206C */
NON_MATCHING void Menu_ConfigChooseButtons(void) {
    u8* cursor;
    u8* row;
    s32 cue;
    u16 buttons; /* the pressed actions, reduced to the first one */
    u16 scan;    /* the pressed actions, scanned for the first one */
    s32 i;
    s32 keys;
    u8* step;

    Menu_DrawClutStrip(g_WindowClut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    Menu_DrawConfigWindow(0x1C, 0x40);
    cursor = &D_80148655;
    func_801E2668(*cursor, 0x70, 0x26);
    cue = (s8)*cursor;
    if (cue != 9) {
        cue += 0xBC;
        cue = (u16)cue;
    } else if (g_AutoRun == 0) {
        cue = 0xC5;
    } else {
        cue = 0xCA;
    }
    WinDrawCueText(28, 19, cue);
    Menu_DrawButtonConfigWindow(0xA8, 0x62);
    UI_CursorDraw(0xB0, (((s8)D_80148655 - 8) * 0x12 + 0x6A) & 0xFFFE, 0);
    buttons = g_PadStates[0].pressed & (PADRup | PADRdown | PADRleft | PADRright | PADL1 | PADR1);
    scan    = buttons;
    if (buttons != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_InputMasks[INPUT_SLOT_SPEAK] &= ~(PADL2 | PADR2);
        g_InputMasks[INPUT_SLOT_CONFIRM] &= ~(PADL2 | PADR2);
        for (i = 0; i < 16; i++) {
            if ((scan >> i) & 1) {
                i += 1;
                break;
            }
        }
        for (; i < 16; i++) {
            buttons &= ~(1 << i);
        }
        for (i = 0; i < 6; i++) {
            if (buttons & g_InputMasks[D_801ECD14[i]]) {
                break;
            }
        }
        if (i != 6) {
            g_InputMasks[D_801ECD14[i]] = g_InputMasks[D_801ECD0C[(s8)D_80148655]];
        }
        g_InputMasks[D_801ECD0C[(s8)D_80148655]] = buttons;
        g_InputMasks[INPUT_SLOT_SPEAK] |= PADL2 | PADR2;
        g_InputMasks[INPUT_SLOT_CONFIRM] |= PADL2 | PADR2;
    }
    keys = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (keys & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        row  = &D_80148655;
        *row = *row - 1;
        if ((s8)*row < 8) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
            *row = 0xD;
        }
    } else if (keys & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        row  = &D_80148655;
        *row = *row + 1;
        if ((s8)*row >= 0xE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
            *row = 8;
        }
    } else if (g_PadStates[0].pressed & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        D_80148655 = 7;
        D_80148652 = D_80148652 - 1;
    } else if (g_PadStates[0].pressed & PADstart) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        step       = &D_80148652;
        D_80148655 = 0;
        buttons    = *step;
        *step      = buttons - 2;
    }
}
#else
INCLUDE_ASM(Menu_ConfigChooseButtons);
#endif

/* func_801E2408 */
MATCH void Menu_ConfigClose(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigCloseStepRoutines, D_80148653);
}

/* func_801E2444 */
MATCH void Menu_ConfigSlideOut(void) {
    u8* level;
    u8  value;

    Menu_DrawClutStrip(g_WindowClut);
    if (g_GameEntryState == 2) {
        Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
        Menu_DrawConfigWindow(0x1C, 0x40);
        func_801E2668(0, 0x70, 0x26);
        UI_ModeSet(UI_MODE_FADE_OUT);
        D_8014865F = 0x1E;
        D_80148653 += 1;
        return;
    }
    level = &D_80148654;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - *level * 0x10) & 0xFFF0, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    Menu_DrawConfigWindow((*level << 6) | 0x1C, 0x40);
    func_801E2668(0, 0x70, 0x26 - *level * 0x10);
    value  = *level + 1;
    *level = value;
    if (value == 5) {
        D_80148651 += 1;
    }
}

extern void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style); /* local: void read; a sibling copy is s32 */

MATCH void Menu_StartNewGame(void) {
    u32* p;
    u8*  counter;
    u8   count;
    s32  i;

    counter  = &D_8014865F;
    count    = *counter;
    *counter = count - 1;
    if (count == 0) {
        D_801448EA[0] = 0;
        g_GameAreaId  = 0xFFFF;
        Scene_Start(SCENARIO_NEW_GAME);
        i = 0x13;
        p = (u32*)(D_801448EA + 0x636);
        for (; i >= 0; i--) {
            *p = 0;
            p -= 2;
        }
        SYS_ThreadReplace(Game_RunMain);
    }
    if (WINDOW_EFFECT_BUSY()) {
        Menu_DrawClutStrip(g_WindowClut);
        Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
        Menu_DrawConfigWindow(0x1C, 0x40);
        func_801E2668(0, 0x70, 0x26);
    }
}

MATCH void func_801E2668(s32 icon_type, s32 icon_x, s32 icon_y) {
    Menu_DrawCommandRow(icon_x, icon_y, 6, icon_type & BYTE_MASK, g_WindowStyle);
}

/* One config row's option and its current value. */
typedef struct {
    u8 option;
    u8 value;
} ConfigPair;

/* Draws the config window: the frame and six option rows, the selected row with its value. */
/* func_801E26A8 */
MATCH void Menu_DrawConfigWindow(s32 x, s32 y) {
    ConfigPair pairs[6] = {{0, g_MessageSpeed}, {1, g_WindowStyle}, {2, g_WindowClut}, {3, g_SndMono}, {4, g_AutoRun}, {5, 0}};
    u16        left;
    s32        row;
    s16        i;

    Menu_DrawWindowFrame((s16)x, (s16)y, 0x21, 0xD);
    left = x + 5;
    row  = y + 9;
    for (i = 0; i < 6; i++, row += 0xF) {
        Menu_DrawConfigRow(left, (u16)row, i & BYTE_MASK, (s8)g_ConfigSelect[1] - 2 == i ? g_ConfigSelect[0] : 0);
        Menu_DrawConfigLabels(left, (u16)row, pairs[i].option, pairs[i].value, (s8)g_ConfigSelect[1] - 2 == i ? g_ConfigSelect[0] : 0);
    }
}

typedef struct {
    char* text[6];
} ConfigText;

typedef struct {
    Record10   unk_00;
    u8         pad_0A[6];
    Record11   unk_10;
    u8         pad_1B[5];
    Record11   unk_20;
    u8         pad_2B[5];
    Record6    unk_30;
    u8         pad_36[2];
    Record8    unk_38;
    Record11   unk_40;
    u8         pad_4B[5];
    ConfigText chosen;
    ConfigText all;
} ConfigRowLabels;

typedef union {
    ConfigRowLabels fields;
    s32             words[32];
} ConfigRow;

/* Draws one config-menu row: its window, the chosen setting's text, the cursor and a line. */
MATCH void Menu_DrawConfigRow(s32 raw_x, s32 raw_y, s32 raw_option_index, s32 select_step) {
    s16       x            = raw_x;
    s16       y            = raw_y;
    u8        option_index = raw_option_index;
    ConfigRow work;
    s16       line_x;
    LINE_F2*  line;

    work.fields.unk_00      = D_801D0DE0;
    work.fields.unk_10      = D_801D0DEC;
    work.fields.unk_20      = D_801D0DF8;
    work.fields.unk_30      = D_801D0E04;
    work.fields.unk_38      = D_801D0E0C;
    work.fields.unk_40      = D_801D0E14;
    work.fields.all.text[0] = (char*)&work.fields.unk_00;
    work.fields.all.text[1] = (char*)&work.fields.unk_10;
    work.fields.all.text[2] = (char*)&work.fields.unk_20;
    work.fields.all.text[3] = (char*)&work.fields.unk_30;
    work.fields.all.text[4] = (char*)&work.fields.unk_38;
    work.fields.all.text[5] = (char*)&work.fields.unk_40;
    work.fields.chosen      = work.fields.all;
    UI_WindowDraw(x & HALF_MASK, (y - (select_step & BYTE_MASK)) & HALF_MASK, 249, ((select_step & BYTE_MASK) * 2) + 11, 0, CHARACTER_BLOCK->window_style);
    if ((u8)select_step == 3) {
        UI_TextDraw((s16)(x + 58) - (strlen(work.fields.chosen.text[option_index]) * 4), (s16)(y - 1), 0, TEXT_LENGTH_MAX, work.fields.chosen.text[option_index]);
        if (g_MenuStep.state != 1) {
            UI_CursorDraw((x + 4) & HALF_MASK, y & HALF_MASK, 0);
        }
    } else {
        UI_TextDrawString((s16)(x + 58) - (strlen(work.fields.chosen.text[option_index]) * 4), (s16)(y + 2), 0, TEXT_LENGTH_MAX, work.fields.chosen.text[option_index]);
    }
    line = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(line);
    line_x   = x + 0x74;
    line->x1 = line_x;
    setXY0(line, line_x, (s16)(y + 1) - (select_step & BYTE_MASK));
    line->y1 = (s16)(y + (select_step & BYTE_MASK) + 9);
    setRGB0(line, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Per-group first label row and label count. */

/* func_801E2C00 */
MATCH void Menu_DrawConfigLabels(u16 x, s32 y, s32 group, s32 selected, s32 mode) {
    StartLabel* label;
    u8          flag;
    s16         i;

    label = &D_801ECD24[D_801ECDAC[group & BYTE_MASK]];
    for (i = 0; i < D_801ECDB4[group & BYTE_MASK]; label++, i++) {
        flag = ((selected & BYTE_MASK) == i) * 2;
        if ((selected & BYTE_MASK) == i && mode == 3) {
            UI_TextDraw(x + (s8)label->offset_x - label->length * 4 + 116, y - 2, flag, label->length, label->text);
        } else {
            UI_TextDrawString(x + (s8)label->offset_x - label->length * 4 + 116, y + 2, flag, label->length, label->text);
        }
    }
}

/* func_801E2D84 */
MATCH void Menu_DrawButtonConfigWindow(s16 x, s32 y) {
    u8   data[6];
    u16* flag_table;
    s32  row_y;
    s32  i;

    memcpy(data, D_801D0E20, sizeof(data));
    Menu_DrawWindowFrame(x, y, 12, 15);
    i          = 0;
    row_y      = y + 6;
    flag_table = g_InputMasks;
    do {
        u8  cell;
        s32 cell_y;

        cell   = i;
        cell_y = (row_y + cell * 0x12) & HALF_MASK;
        Menu_DrawButtonConfigRow((u16)(x + 5), cell_y, cell);
        Menu_DrawButtonCaption((x + 0x44), cell_y, flag_table[data[cell]]);
        i += 1;
    } while ((i & BYTE_MASK) < 6U);
}

/* The 0x7E-byte six-row panel table and the seven-byte attribute tail copied out of the fixed tables at the top of this unit. */
typedef struct MenuPanelRows {
    u8 rows[6][0x15];
} MenuPanelRows;

ASSERT_SIZE(MenuPanelRows, 0x7E);

typedef struct MenuPanelTail {
    u8 bytes[7];
} MenuPanelTail;

/* func_801E2E90 */
#ifdef NON_MATCHING
NON_MATCHING void Menu_DrawButtonConfigRow(s32 x, s32 y, s32 row_index) {
    MenuPanelRows table;
    MenuPanelTail tail;
    u8*           row;
    LINE_F2*      line;
    s32           index;
    u8            icon;
    s32           text_left;
    /* The integer round trip keeps the window base in one register, as retail does. */
    u8*           window_style = (u8*)(u32)&g_WindowStyle;

    table     = *(MenuPanelRows*)&D_801D0E28;
    /* Retail copies the unused attribute tail and sizes its frame with it. */
    tail      = *(MenuPanelTail*)&D_801D0EA8;
    index     = row_index & BYTE_MASK;
    row       = table.rows[index];
    text_left = x + 32;

    UI_WindowDraw(x, y, 84, 16, 0, *window_style);
    icon = *row;
    row++;
    UI_TextDraw(text_left - icon * 4, y + 1, 0, 6, row);
    if (index != 1) {
        UI_MessageGetText((u8)row_index + 0xCA);
    } else {
        UI_MessageGetText((u16)(window_style[4] == 0 ? (u8)row_index + 0xCA : 0xD0));
    }

    line = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(line);
    line->x1 = x + 63;
    setXY0(line, x + 63, y + 1);
    line->y1 = y + 14;
    setRGB0(line, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}
#else
INCLUDE_ASM(Menu_DrawButtonConfigRow);
#endif

/* func_801E30FC */
MATCH void Menu_DrawButtonCaption(u16 caption_x, u16 caption_y, s32 flags) {
    u8 data[24];
    /* FAKE: retail keeps the row y in s0. */
    FAKE_REG(u16, y, "s0");

    memcpy(data, s_RowCaptionTags, 0x18);
    y = caption_y;
    if (flags & 0x20) {
        UI_TextDraw(caption_x + 6, y + 1, UI_TEXT_HIGHLIGHT, 3, data);
    } else if (flags & 0x40) {
        UI_TextDraw(caption_x + 6, y + 1, 1, 3, (data + 3));
    } else if (flags & 0x10) {
        UI_TextDraw(caption_x + 6, y + 1, 6, 3, (data + 6));
    } else if (flags & 0x80) {
        UI_TextDraw(caption_x + 6, y + 1, 5, 3, (data + 9));
    } else if (flags & 0x4) {
        UI_TextDraw(caption_x + 4, y + 1, 0, 3, (data + 0xC));
        UI_TextDrawString(caption_x + 12, y + 5, 0, 1, data + 0x12);
    } else if (flags & 0x8) {
        UI_TextDraw(caption_x + 4, y + 1, 0, 3, (data + 0xF));
        UI_TextDrawString(caption_x + 12, y + 5, 0, 1, data + 0x12);
    } else if (flags & 0x100) {
        GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
        y = (y + 3) & HALF_MASK;
        Menu_DrawPanelIcon(caption_x + 1, y, 6, 2, GetClut(0, STAGE_PALETTE_Y) & HALF_MASK, 128);
        Menu_DrawPanelIcon(caption_x + 9, y, 7, 2, GetClut(0, STAGE_PALETTE_Y) & HALF_MASK, 128);
        Menu_DrawPanelIcon(caption_x + 0x11, y, 8, 2, GetClut(0, STAGE_PALETTE_Y) & HALF_MASK, 128);
    }
}

#ifdef NON_MATCHING
#define GLYPH_COL(c) ((u8)((c) % 21))
#define GLYPH_ROW(c) ((u8)((c) / 21))

NON_MATCHING u8* Menu_DrawGlyphAt(s16 x, s16 y, u8 color, u8* cursor, u8 glyph_left, u8 glyph_right) {
    POLY_FT4* poly;
    int       code;
    u8        left8;
    u8        right8;
    s16       right_a;
    s16       right_b;
    s16       right_c;
    s16       bottom_a;
    s16       bottom_b;
    s16       bottom_c;

    left8  = glyph_left;
    right8 = glyph_right;
    Menu_SetGlyphPage(0);
    poly = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(poly);
    code = *cursor;
    switch (code) {
        case 0:
        case 1:
        case 255:
            return cursor + 1;
        case 21:
            cursor += 1;
            right_a  = x + (right8 - left8);
            bottom_a = y + 12;
            setXY4(poly, x, y, right_a, y, x, bottom_a, right_a, bottom_a);
            poly->u0 = glyph_left + ((*cursor + 0x64) % 21) * 12;
            poly->v0 = ((*cursor + 0x64) / 21) * 12;
            poly->u1 = glyph_right + ((*cursor + 0x64) % 21) * 12;
            poly->v1 = ((*cursor + 0x64) / 21) * 12;
            poly->u2 = glyph_left + ((*cursor + 0x64) % 21) * 12;
            poly->v2 = ((*cursor + 0x64) / 21) * 12 + 12;
            poly->u3 = ((*cursor + 0x64) % 21) * 12 + glyph_right;
            poly->v3 = ((*cursor + 0x64) / 21) * 12 + 12;
            setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, 0);
            break;
        case 18:
        case 19:
            cursor += 1;
            right_b  = x + (right8 - left8);
            bottom_b = y + 12;
            setXY4(poly, x, y, right_b, y, x, bottom_b, right_b, bottom_b);
            poly->u0 = glyph_left + GLYPH_COL(*cursor) * 12;
            poly->v0 = GLYPH_ROW(*cursor) * 12;
            poly->u1 = glyph_right + GLYPH_COL(*cursor) * 12;
            poly->v1 = GLYPH_ROW(*cursor) * 12;
            poly->u2 = glyph_left + GLYPH_COL(*cursor) * 12;
            poly->v2 = GLYPH_ROW(*cursor) * 12 + 12;
            poly->u3 = GLYPH_COL(*cursor) * 12 + glyph_right;
            poly->v3 = GLYPH_ROW(*cursor) * 12 + 12;
            setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, 256);
            break;
        default:
            right_c  = x + (right8 - left8);
            bottom_c = y + 12;
            setXY4(poly, x, y, right_c, y, x, bottom_c, right_c, bottom_c);
            if (*cursor < 0x5B) {
                poly->u0 = left8 + GLYPH_COL(*cursor) * 12;
                poly->v0 = GLYPH_ROW(*cursor) * 12;
                poly->u1 = right8 + GLYPH_COL(*cursor) * 12;
                poly->v1 = GLYPH_ROW(*cursor) * 12;
                poly->u2 = left8 + GLYPH_COL(*cursor) * 12;
                poly->v2 = GLYPH_ROW(*cursor) * 12 + 12;
                poly->u3 = right8 + GLYPH_COL(*cursor) * 12;
                poly->v3 = GLYPH_ROW(*cursor) * 12 + 12;
            } else {
                poly->u0 = left8 + ((*cursor + 0x23) % 21) * 12;
                poly->v0 = ((*cursor + 0x23) / 21) * 12;
                poly->u1 = right8 + ((*cursor + 0x23) % 21) * 12;
                poly->v1 = ((*cursor + 0x23) / 21) * 12;
                poly->u2 = left8 + ((*cursor + 0x23) % 21) * 12;
                poly->v2 = ((*cursor + 0x23) / 21) * 12 + 12;
                poly->u3 = right8 + ((*cursor + 0x23) % 21) * 12;
                poly->v3 = ((*cursor + 0x23) / 21) * 12 + 12;
            }
            setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, 0);
            break;
    }
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    return cursor + 1;
}
#else
INCLUDE_ASM(Menu_DrawGlyphAt);
#endif

/* func_801E3E34 */
MATCH void Menu_SetGlyphPage(u16 line_index) {
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, line_index));
}

/* func_801E3E88 */
MATCH void Menu_RunCampStep(void) {
    g_MenuCampStepRoutines[g_GameEntrySubstate]();
}

/* func_801E3EC4 */
MATCH void Menu_CampInit(void) {
    u8*    hint;
    Actor* work;
    Actor* tail;

    hint              = &g_EmiLoadedCharacterIndex;
    g_Game.flags      = 0;
    g_Game.walk_flags = 0;
    *hint             = 0;
    g_Game.current    = g_BattlePartyBattlers;
    SELF_SET(g_BattlePartyBattlers);
    Party_MemberLoadSprite(CHAR_ID_RYU_YOUNG, 0);
    SELF_BYTES[0]                    = 1;
    g_Game.current->chr.character_id = CHAR_ID_RYU_YOUNG;
    work                             = SELF(Actor);
    work->draw_layer                 = 0;
    tail                             = SELF(Actor);
    work->screen_x                   = 0x10A;
    work->screen_y                   = 0x51;
    tail->unk_48                     = 0;
    SELF_BYTES[9]                    = 1;
    SELF_BYTES[0x24]                 = 0x81;
    SELF_BYTES[6]                    = 4;
    SELF_BYTES[9]                    = 0;
    Script_Select((SELF(Actor)->unk_06 + 8) & BYTE_MASK);
    D_801ED7EC     = 1;
    *hint          = 0xFF;
    D_801ED864     = 0x80;
    D_80148694     = 0;
    D_801ED868     = 0x40;
    g_MenuCampStep = 0;
    /* FAKE: retail takes the step counter's address before the increment. */
    (*(CampMenuStepCounter*)&g_GameEntrySubstate).rows[0] += 1;
}

/* func_801E4024 */
MATCH void Menu_RunCampChoice(void) {
    SYS_DISPATCH_BYTE(g_MenuCampChoiceStepRoutines, g_MenuCampStep);
}

void Menu_DrawBackdrop(void);

/* func_801E4060 */
MATCH void Menu_CampChoiceBegin(void) {
    Menu_DrawBackdrop();
    D_80148654 = 2;
    g_MenuCampStep += 1;
}

void Menu_DrawBackdrop(void);

/* func_801E40A0 */
MATCH void Menu_CampChoiceDelay(void) {
    u8* timer;

    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    timer = &D_80148654;
    if (TIMER_EXPIRED(*timer)) {
        g_MenuCampStep++;
    }
}

/* func_801E411C */
MATCH void Menu_CampChoiceScanCards(void) {
    u16* flag_word;
    s32  packed;
    u8   next_state;

    Menu_DrawBackdrop();
    UI_TextDraw(70, 190, 0, TEXT_LENGTH_MAX, UI_MessageGetText(0xA8));
    flag_word = (u16*)&g_UIWindowChannel;
    *flag_word |= 2;
    packed = Menu_ScanSaveCards();

    if ((((u16)packed >> 8) == 0) || ((packed & 0xF) == 0)) {
        D_801ED86C = 1;
    } else if ((((u16)packed >> 8) == 2) && ((packed & 0xF) == ((u16)packed >> 8))) {
        D_801ED86C = 0;
        UI_MessageRequest(MSG_SYSTEM_NO_MEMORY_CARD);
    } else if ((((((u16)packed >> 8) - 2) < 2U) && ((packed & 0xF) == 3)) || ((((u16)packed >> 8) == 3) && ((packed & 0xF) == 2))) {
        D_801ED86C = 0;
        UI_MessageRequest(MSG_SYSTEM_MEMORY_CARD_FULL);
    } else if (((((u16)packed >> 8) == 1) && (((packed & 0xF) == 1) || ((packed & 0xF) != 0))) || ((((u16)packed >> 8) != 0) && ((packed & 0xF) == 1))) {
        D_801ED86C = 0;
    }
    next_state     = g_MenuCampStep + 1;
    D_801ED7EC     = D_801ED86C - 1;
    g_MenuCampStep = next_state;
}

/* sig-kept: the retail caller passes the tile and type as words. */
#define func_801E7720 ((void (*)(s32, u8))func_801E7720)

void Menu_DrawBackdrop(void);

/* func_801E4288 */
MATCH void Menu_CampChoiceSetupSlide(void) {
    u8* state;

    state      = &D_80148654;
    *state     = 0;
    D_801ED864 = 0;
    D_801ED868 = 0;
    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    func_801E7720(0xBE, *state);
    func_801E6D88(1);
    g_MenuCampStep += 1;
}

/* sig-kept: the retail caller passes the tile and type as words. */
#define func_801E7720 ((void (*)(s32, u8))func_801E7720)

void Menu_DrawBackdrop(void);

/* func_801E4318 */
MATCH void Menu_CampChoiceSlideIn(void) {
    u8* step;

    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    step = &D_80148654;
    func_801E7720(0xBE, *step);
    func_801E6D88(1);
    *step += 0x10;
    D_801ED864 += 8;
    D_801ED868 += 8;
    if (D_801ED86C == 0) {
        if (D_801ED868 >= 0x41) {
            D_801ED868 = 0x40;
        }
    } else if (D_801ED864 >= 0x41) {
        D_801ED864 = 0x40;
    }
    if (D_80148654 == 0) {
        g_MenuCampStep += 1;
    }
}

void Menu_DrawBackdrop(void);

/* func_801E441C */
MATCH void Menu_CampChoicePick(void) {
    Menu_DrawBackdrop();
    func_801E6D88(0);
    if (g_UIWindowChannel & FRONTEND_FLAG_CONFIRM) {
        if ((D_801ED86C != 0) && (g_PadStates[0].pressed & (PADLup | PADLdown))) {
            D_801ED7EC ^= 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
        if (D_801ED7EC != 0) {
            D_801ED864 += 8;
            if (D_801ED864 >= 0x81) {
                D_801ED864 = 0x80;
            }
            D_801ED868 -= 8;
            CLAMP_MIN(D_801ED868, 0x40);
        } else {
            D_801ED864 -= 8;
            CLAMP_MIN(D_801ED864, 0x40);
            D_801ED868 += 8;
            if (D_801ED868 >= 0x81) {
                D_801ED868 = 0x80;
            }
        }
        if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) || (g_PadStates[0].pressed & PADstart)) {
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_MenuCampStep += 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
        }
    }
}

void Menu_DrawBackdrop(void);

/* func_801E45CC */
MATCH void Menu_CampChoiceEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = D_801ED7EC ? 2 : 3;
    } else {
        Menu_DrawBackdrop();
        func_801E6D88(0);
    }
}

/* func_801E462C */
MATCH void Menu_UpdateCamp(void) {
    D_801ED138[g_MenuCampStep]();
    Area_SceneDraw();
}

/* Start-overlay state byte and the prompt/effect hooks this state runs. */

/* func_801E4670 */
MATCH void Menu_NameEntryInit(void) {
    Party_InitDefaults();
    D_801ED7D8      = s_CampMenuState;
    g_AreaDrawFlags = AREA_DRAW_SORTED_RECORDS;
    D_801ED7DC      = 0;
    D_801ED7E4      = 0;
    D_801ED7E0      = 0;
    D_801ED7E8      = 2;
    Menu_DrawNameEntryScreen();
    UI_ModeSet(UI_MODE_FADE_IN);
    g_MenuCampStep += 1;
}

/* func_801E46F8 */
MATCH void Menu_NameEntryFadeIn(void) {
    Menu_DrawNameEntryScreen();
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep += 1;
    }
}

/* func_801E4744 */
MATCH void Menu_NameEntryPick(void) {
    u8  cell_index;
    u8  col;
    u8  row;
    u8* cell;
    s8  slot;
    u16 count;
    s32 input;

    Menu_DrawNameEntryScreen();
    input = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADL2 | PADR1 | PADR2));
    cell  = &D_801ECDBC[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0];
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row        = D_801ED7E4 - 1;
            D_801ED7E4 = row;
            if ((s8)row < 0) {
                D_801ED7E4 = 7;
            }
        } while (D_801ECDBC[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
    } else if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row        = D_801ED7E4 + 1;
            D_801ED7E4 = row;
            if ((s8)row >= 8) {
                D_801ED7E4 = 0;
            }
        } while (D_801ECDBC[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
    } else if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            D_801ED7E0 = 9;
        } else {
            do {
                col        = D_801ED7E0 - 1;
                D_801ED7E0 = col;
                if ((s8)col < 0) {
                    D_801ED7E0 = 0xB;
                }
            } while (D_801ECDBC[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
        }
    } else if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            D_801ED7E0 = 0;
        } else {
            do {
                col        = D_801ED7E0 + 1;
                D_801ED7E0 = col;
                if ((s8)col >= 0xC) {
                    D_801ED7E0 = 0;
                }
            } while (D_801ECDBC[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
        }
    }
    if (g_PadStates[0].pressed & PADRdown) {
        cell = &D_801ECDBC[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0];
        switch (*cell) {
            case NAME_ENTRY_NEXT:
                if (D_801ED7DC < 4) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    D_801ED7DC += 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case NAME_ENTRY_BACK:
                if (D_801ED7DC != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    D_801ED7DC -= 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case NAME_ENTRY_QUIT:
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_MenuCampStep      = 0;
                g_GameEntrySubstate = 1;
                break;
            case NAME_ENTRY_START:
                g_PadStates[0].pressed |= PADstart;
                break;
            default:
                D_801ED105 = 0;
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                s_CampMenuState[D_801ED7DC] = *cell;
                if (D_801ED7DC < 4) {
                    D_801ED7DC += 1;
                }
                break;
        }
    }
    if ((g_PadStates[0].pressed & PADRright) || (input & (PADR1 | PADR2))) {
        if (D_801ED7DC < 4) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC += 1;
        }
    } else if (g_PadStates[0].pressed & PADRleft) {
        if (D_801ED7DC != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC -= 1;
        }
    } else if (input & PADL1) {
        if (D_801ED7DC != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC -= 1;
        }
    } else if (input & PADL2) {
        if (D_801ED7DC != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC -= 1;
        }
    } else {
        if (g_PadStates[0].pressed & PADRup) {
            D_801ED105 = 0;
            cell_index = D_801ED7DC & BYTE_MASK;
            if (cell_index != 0 && (s_CampMenuState[cell_index] == 0xFF || s_CampMenuState[cell_index] == 0)) {
                D_801ED7DC -= 1;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            s_CampMenuState[D_801ED7DC] = 0xFF;
            return;
        }
        if (g_PadStates[0].pressed & PADstart) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
            count = 5;
            for (slot = 4; slot >= 0; slot--) {
                if (s_CampMenuState[slot] != 0xFF) {
                    break;
                }
                count--;
            }
            if (count == 0) {
                for (slot = 0; slot < 5; slot++) {
                    s_CampMenuState[slot] = g_Characters[0].name[slot];
                }
            } else if (count < 5) {
                for (slot = 4; slot >= 0; slot--) {
                    if (s_CampMenuState[slot] != 0xFF) {
                        break;
                    }
                    s_CampMenuState[slot] = 0;
                }
            }
            for (slot = 0; slot < 5; slot++) {
                g_Characters[0].name[slot] = s_CampMenuState[slot];
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_MenuCampStep += 1;
        }
    }
}

/* func_801E4E8C */
MATCH void Menu_NameEntryEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = 4;
    } else {
        Menu_DrawNameEntryScreen();
    }
}

/* func_801E4ED4 */
MATCH void Menu_RunLoadGame(void) {
    SYS_DISPATCH_BYTE(g_MenuLoadGameStepRoutines, g_MenuCampStep);
}

/* func_801E4F10 */
MATCH void Menu_LoadGameFadeIn(void) {
    UI_ModeSet(UI_MODE_FADE_IN);
    g_MenuStartTimer = 3;
    g_MenuCampStep += 1;
}

/* func_801E4F50 */
MATCH void Menu_LoadGameHeaderIn(void) {
    Menu_DrawClutStrip(g_WindowClut);
    Menu_DrawHeaderBar(MENU_HEADER_X, (g_MenuStartTimer * 20 + 0x12) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    if (g_MenuStartTimer > 0) {
        g_MenuStartTimer--;
    }
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep++;
    }
}

/* func_801E4FFC */
MATCH void Menu_LoadGameShowChecking(void) {
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    g_MenuStartTimer      = 2;
    D_801ED7FC            = 2;
    g_MenuStartReturnStep = g_MenuCampStep + 1;
    g_MenuCampStep        = 0xE;
}

/* start_08.h declares the card-port cell u8; retail stores it with `sw`, and the etc/start/09 view owns the same cell as an s32. */

/* func_801E5078 */
MATCH void Menu_LoadGameScanCards(void) {
    s32 port;
    s32 first_status;
    s32 second_status;

    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    UI_TextDraw(28, 21, 0, TEXT_LENGTH_MAX, UI_MessageGetText(0xA8));
    g_SaveCardPort = 0;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    port           = 1;
    first_status   = g_SaveCardStatus;
    g_SaveCardPort = port;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    second_status = g_SaveCardStatus;
    if ((first_status == CARD_EVENT_OK) || (first_status == CARD_EVENT_NEW)) {
        if ((second_status == CARD_EVENT_OK) || (second_status == CARD_EVENT_NEW)) {
            D_801ED7F8     = 1;
            g_SaveCardPort = 0;
            D_801ED7F4     = 0;
            D_801ED870     = 3;
        } else {
            g_SaveCardPort = 0;
            D_801ED7F4     = 0;
            D_801ED7F8     = 0;
            D_801ED870     = 1;
        }
    } else if ((second_status == CARD_EVENT_OK) || (second_status == CARD_EVENT_NEW)) {
        D_801ED7F4     = 1;
        D_801ED7F8     = 1;
        g_SaveCardPort = port;
        D_801ED870     = 2;
    } else {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        g_SaveCardStatus = SAVE_LOAD_STATUS_NO_CARD;
        g_MenuCampStep   = 0xD;
        D_801ED870       = 0;
        return;
    }
    g_MenuStartTimer = 4;
    g_MenuCampStep += 1;
}

/* func_801E524C */
MATCH void Menu_LoadGameCardPanelIn(void) {
    s8 count;

    if (g_MenuStartTimer == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    Menu_DrawCardPanel(0x62 - g_MenuStartTimer * 0x30, 0x4C, D_801ED870, g_SaveCardPort, 0);
    count            = g_MenuStartTimer - 1;
    g_MenuStartTimer = count;
    if (count == 0) {
        g_MenuCampStep += 1;
    }
}

/* func_801E5320 */
MATCH void Menu_LoadGameChooseCard(void) {
    u32  prev;
    u8   prev_byte;
    u16* pad;
    u8   count;

    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    WinDrawCueText(28, 21, 0xAA);
    Menu_DrawCardPanel(0x62, 0x4C, D_801ED870, g_SaveCardPort, 0);
    prev      = g_SaveCardPort;
    prev_byte = prev;
    if ((g_PadStates[0].pressed & (PADLup | PADLdown)) != 0) {
        if (prev == D_801ED7F4) {
            g_SaveCardPort = D_801ED7F8;
        } else {
            g_SaveCardPort = D_801ED7F4;
        }
        if (prev_byte != g_SaveCardPort) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
    }
    pad = &g_PadStates[0].pressed;
    if ((*pad & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_MenuStartTimer      = 2;
        D_801ED7FC            = 5;
        count                 = g_MenuCampStep;
        g_MenuCampStep        = 0xE;
        g_MenuStartReturnStep = count + 1;
    } else if ((*pad & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = 1;
    }
}

/* func_801E54A4 */
MATCH void Menu_LoadGameReadDirectory(void) {
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    Menu_DrawCardPanel(0x62, 0x4C, D_801ED870, g_SaveCardPort, 0);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    g_SaveSlotFirst = 0;
    if (g_SaveCardStatus == CARD_EVENT_OK) {
        g_SaveSlotCount = func_801EFCA8(g_SaveFileNameFormat, 0x10);
        if (g_SaveCardDirectory[0] != 0) {
            Menu_ClearSaveSlots();
            g_SaveSlotCount  = 3;
            g_MenuStartTimer = 0;
            g_MenuCampStep += 1;
            return;
        }
        g_SaveCardStatus = SAVE_LOAD_STATUS_NO_FILE;
        goto queue_cue;
    }
queue_cue:
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    g_MenuCampStep = 0xD;
}

/* func_801E55B8 */
MATCH void Menu_LoadGameCardPanelOut(void) {
    s8 count;

    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    Menu_DrawCardPanel(0x62 + g_MenuStartTimer * 0x30, 0x4C, D_801ED870, g_SaveCardPort, 0);
    count            = g_MenuStartTimer + 1;
    g_MenuStartTimer = count;
    if (count == 4) {
        g_MenuCampStep += 1;
    }
}

/* func_801E5674 */
MATCH void Menu_LoadGameSlotsIn(void) {
    s8 count;

    if (g_MenuStartTimer == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots(SAVE_SLOTS_X - g_MenuStartTimer * 0x50, SAVE_SLOTS_Y, 1);
    count            = g_MenuStartTimer - 1;
    g_MenuStartTimer = count;
    if (count == 0) {
        g_MenuCampStep += 1;
    }
}

/* The staged shop record is a 0x1C-byte slot and the byte at +0x15 marks the slot hidden (0xFF); g_SaveSlots[0].bytes.card_index is that byte of the first slot, so the cursor's slot sits one stride per index above it. */
#define SHOP_SLOT_STRIDE 0x1C

/* func_801E5738 */
MATCH void Menu_LoadGameChooseSlot(void) {
    s32 pressed;
    u8  prev_slot;
    u8  slot;

    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    UI_TextDraw(28, 21, 0, TEXT_LENGTH_MAX, UI_MessageGetText(0xAC));
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 1U);
    pressed   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    prev_slot = g_SaveSlotFirst;
    if (pressed & PADLup) {
        slot            = prev_slot - 1;
        g_SaveSlotFirst = slot;
        if ((s8)slot < 0) {
            g_SaveSlotFirst = g_SaveSlotCount - 1;
        }
    } else {
        if (pressed & PADLdown) {
            g_SaveSlotFirst = prev_slot + 1;
            if ((g_SaveSlotFirst & BYTE_MASK) >= g_SaveSlotCount) {
                g_SaveSlotFirst = 0;
            }
        }
    }
    if (prev_slot != g_SaveSlotFirst) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*(&g_SaveSlots[0].bytes.card_index + (g_SaveSlotFirst * SHOP_SLOT_STRIDE)) != GAME_NONE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            D_8014865B = 1;
            g_MenuCampStep++;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuCampStep = 0xC;
    }
}

/* func_801E590C */
MATCH void Menu_LoadGameConfirm(void) {
    u8 count;

    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    WinDrawCueText(28, 21, 0xB9);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    if ((Menu_ChooseYesNo() & BYTE_MASK) != 0) {
        if (D_8014865B != 0) {
            count                 = g_MenuCampStep;
            D_801ED7FC            = 0xA;
            g_MenuCampStep        = 0xE;
            g_MenuStartTimer      = 2;
            g_MenuStartReturnStep = count + 1;
            return;
        }
        g_MenuCampStep--;
    }
}
