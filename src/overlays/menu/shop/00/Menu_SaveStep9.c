#include "shop_00.h"

/* func_801D50C0 */
MATCH void Menu_SaveStep9(void) {
    u8 count;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x9F);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    if ((Menu_ChooseYesNo() & BYTE_MASK) != 0) {
        if (D_8014865B != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            count      = D_80148652;
            D_801E60EC = SAVE_WAIT_OVERWRITE;
            D_80148652 = 0x13;
            D_80148654 = 2;
            D_801E6094 = ++count;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            D_80148652--;
        }
    }
}
