#include "shop_00.h"

/* func_801D430C */
MATCH void Menu_InnRestStep1(void) {
    u8* counter;

    if (WINDOW_EFFECT_IDLE()) {
        func_801D6E94();
        counter = &g_MenuStep.state;
        *counter += 1;
    } else if (D_8014865C != -1) {
        MENU_DRAW_HEADER();
        WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xA4);
    }
}
