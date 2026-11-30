/* The config screen steps: header, options and buttons. */
#include "start_08.h"
#include "sys/actor.h"

/* func_801E1680 */
MATCH void Menu_RunConfigStep(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigStepHandlers, g_MenuStep.state);
}

/* func_801E16BC */
MATCH void Menu_ConfigOpen(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigOpenStepHandlers, D_80148653);
}

/* func_801E16F8 */
MATCH static void Menu_ConfigFadeIn(void) {
    UI_ModeSet(UI_MODE_FADE_IN);
    D_80148655 = 0;
    D_80148653 += 1;
}

/* func_801E1734 */
MATCH static void Menu_ConfigShow(void) {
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
MATCH static void Menu_ConfigSlideIn(void) {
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
        if (LOB(D_80148655) == 0) {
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
            if (g_GameEntryState != GAME_MODE_FIELD) {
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
    if (g_GameEntryState == GAME_MODE_FIELD) {
        if (g_PadStates[0].pressed & PADstart) {
            goto advance;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) {
        goto advance; /* Shared advance block, as in retail. */
    }
    return;
advance:
    if (g_GameEntryState != GAME_MODE_FIELD) {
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
    SYS_DISPATCH_BYTE(g_MenuConfigCloseStepHandlers, D_80148653);
}

/* func_801E2444 */
MATCH static void Menu_ConfigSlideOut(void) {
    u8* level;
    u8  value;

    Menu_DrawClutStrip(g_WindowClut);
    if (g_GameEntryState == GAME_MODE_FIELD) {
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
