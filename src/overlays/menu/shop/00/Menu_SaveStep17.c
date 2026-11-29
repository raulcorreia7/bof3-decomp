#include "shop_00.h"

/* func_801D5CB0 */
MATCH void Menu_SaveStep17(void) {
    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, D_801E60EC + 0x85);
    SAVE_DrawPortTabs(98, 76, D_801E60F8, g_SaveCardPort, 1);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus == CARD_EVENT_OK || g_SaveCardStatus == CARD_EVENT_NEW) {
        if (func_801EF200() != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            g_SaveCardStatus = SAVE_WRITE_STATUS_FORMAT_FAILED;
        } else {
            g_SaveCardStatus = SAVE_WRITE_STATUS_FORMATTED;
        }
    }
    g_MenuStep.state = 0xC;
}
