#include "shop_00.h"

/* func_801D5790 */
MATCH void Menu_SaveStep13(void) {
    u8 prev;

    g_SaveSlotCount = 3;
    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x90);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    if (Menu_ChooseYesNo() & BYTE_MASK) {
        if (D_8014865B != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            prev       = D_80148652;
            D_801E60EC = SAVE_WAIT_CREATE;
            D_80148652 = 0x13;
            D_80148654 = 2;
            D_801E6094 = prev + 1;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        D_80148652 -= 5;
    }
}
