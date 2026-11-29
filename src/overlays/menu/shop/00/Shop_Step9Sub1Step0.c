#include "shop_00.h"

/* func_801E2150 */
MATCH void Shop_Step9Sub1Step0(void) {
    s32 buttons;
    u16 pad;
    u8  next;
    u8  row;

    D_80148340                = 0x32;
    g_UIPanelTasks[21].active = 1;
    g_UIPanelTasks[8].unk_0A  = 0;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[1].pos.vx + 4;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[1].pos.vy + (g_UIPanelTasks[1].unk_0B - g_UIPanelTasks[1].unk_0A) * 0xD + 0x1A;
    buttons                   = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    row                       = g_UIPanelTasks[1].unk_0B;
    if (buttons & PADLup) {
        if (row != 0) {
            g_UIPanelTasks[1].unk_0B = row - 1;
        }
        if (g_UIPanelTasks[1].unk_0B < g_UIPanelTasks[1].unk_0A) {
            g_UIPanelTasks[1].unk_08 = 0xF0;
        }
    } else if (buttons & PADLdown) {
        if (row < 16) {
            g_UIPanelTasks[1].unk_0B = row + 1;
        }
        if (g_UIPanelTasks[1].unk_0B >= g_UIPanelTasks[1].unk_0A + 9) {
            g_UIPanelTasks[1].unk_08 = 0x10;
        }
    } else if (buttons & PADL1) {
        if (g_UIPanelTasks[1].unk_0A == 0) {
            g_UIPanelTasks[1].unk_0B = 0;
        } else if (g_UIPanelTasks[1].unk_0A < 9) {
            g_UIPanelTasks[1].unk_0B -= g_UIPanelTasks[1].unk_0A;
            g_UIPanelTasks[1].unk_0A = 0;
        } else {
            g_UIPanelTasks[1].unk_0B -= 9;
            g_UIPanelTasks[1].unk_0A -= 9;
        }
    } else if (buttons & PADR1) {
        if (g_UIPanelTasks[1].unk_0A == 8) {
            g_UIPanelTasks[1].unk_0B = 0x10;
        } else {
            next                     = row + 8;
            g_UIPanelTasks[1].unk_0B = next - g_UIPanelTasks[1].unk_0A;
            g_UIPanelTasks[1].unk_0A = 8;
        }
    }
    if (row != g_UIPanelTasks[1].unk_0B) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_UIPanelTasks[1].unk_08 == 0) {
        pad = g_PadStates[0].pressed;
        if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (g_UIPanelTasks[1].flags != GAME_NONE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                func_801E2724();
                g_UIPanelTasks[1].state   = 3;
                g_UIPanelTasks[21].active = 0;
                D_80148654                = 8;
                D_80148652 += 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            }
        } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_UIPanelTasks[0].state   = 1;
            g_UIPanelTasks[1].state   = 1;
            g_UIPanelTasks[21].active = 0;
            D_80148654                = 0xA;
            D_80148652                = 0;
            D_80148651 += 1;
        }
    }
}
