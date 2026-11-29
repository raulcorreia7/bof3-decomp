#include "shop_00.h"

/* func_801D47AC */
MATCH void Menu_SaveStep2(void) {
    s32 first_status;
    s32 second_status;
    u8  count;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, D_801E60EC + 0x85);
    g_SaveCardPort = 0;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    first_status   = g_SaveCardStatus;
    g_SaveCardPort = 1;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    second_status = g_SaveCardStatus;
    if (first_status == CARD_EVENT_OK || first_status == CARD_EVENT_NEW) {
        if (second_status == CARD_EVENT_OK || second_status == CARD_EVENT_NEW) {
            D_801E608C     = 1;
            g_SaveCardPort = 0;
            D_801E6088     = 0;
            D_801E60F8     = 3;
        } else {
            g_SaveCardPort = 0;
            D_801E6088     = 0;
            D_801E608C     = 0;
            D_801E60F8     = 1;
        }
    } else if (second_status == CARD_EVENT_OK || second_status == CARD_EVENT_NEW) {
        D_801E6088     = 1;
        D_801E608C     = 1;
        g_SaveCardPort = 1;
        D_801E60F8     = 2;
    } else {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        D_80148652 = 0xC;
        D_801E60F8 = 0;
        return;
    }
    count      = D_80148652;
    D_80148654 = 4;
    D_80148652 = count + 1;
}
