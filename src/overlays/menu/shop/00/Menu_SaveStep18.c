#include "shop_00.h"

/* File-local declarations: shared fill-style byte, shop panel/state bytes, the panel mode/flag bytes and helpers owned by this target or the executable overlay. */

/* func_801D5D98 */
MATCH void Menu_SaveStep18(void) {
    u8  count;
    u8* panel_state;

    MENU_DRAW_HEADER();
    panel_state  = &D_80148652;
    *panel_state = 0;
    if (D_801E60F0 == 2 || D_8014865C == -2) {
        if (D_80143BB4 != 0 && D_801E6110 == 0) {
            g_InputRepeatButtons = 0;
            g_InputRepeatDelay   = 0;
            D_8014865B           = 0;
            *panel_state         = 0x14;
            UI_MessageRequest(MSG_SYSTEM_ASK_WHAT_TO_DO);
        } else {
            count      = D_80148651;
            D_80148654 = 0;
            D_80148651 = count + 1;
        }
    } else {
        D_80148651   = 1;
        *panel_state = 1;
    }
}
