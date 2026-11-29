#include "shop_00.h"

/* func_801D5390 */
MATCH void Menu_SaveStep11(void) {
    u8* cursor;
    u8  step;

    MENU_DRAW_HEADER();
    cursor = &D_80148654;
    SAVE_DrawSlots((*cursor * 0x50 + SAVE_SLOTS_X), SAVE_SLOTS_Y, 0);
    step    = *cursor + 1;
    *cursor = step;
    if (step == 4) {
        if (D_801E6080 == 0) {
            g_MenuStep.state = 1;
        } else {
            g_MenuStep.state = 0x12;
        }
    }
}
