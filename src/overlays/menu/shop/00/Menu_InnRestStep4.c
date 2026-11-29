#include "shop_00.h"

/* func_801D446C */
MATCH void Menu_InnRestStep4(void) {
    s16 i;

    MENU_DRAW_HEADER();
    if (WINDOW_EFFECT_IDLE()) {
        func_801D68D0(1);
        D_8014865B           = 1;
        D_80148652           = D_80148652 + 1;
        g_InputRepeatButtons = 0;
        g_InputRepeatDelay   = 0;
        if (D_8014865C != -1) {
            UI_MessageRequest(MSG_SYSTEM_ASK_SAVE_MORNING);
        }
        for (i = 0; i < 4; i++) {
            if (D_801E6100[i] != 0) {
                SsSepReplay(0, i);
            }
        }
    }
}
