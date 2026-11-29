#include "shop_00.h"

/* func_801D4970 */
MATCH void Menu_SaveStep3(void) {
    u8* counter;
    u8  count;

    counter = &D_80148654;
    count   = *counter;
    if (count == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    MENU_DRAW_HEADER();
    SAVE_DrawPortTabs(98 - *counter * 48, 76, D_801E60F8, g_SaveCardPort, 1);
    count = *counter;
    count--;
    *counter = count;
    if (count == 0) {
        D_80148652 = D_80148652 + 1;
    }
}
