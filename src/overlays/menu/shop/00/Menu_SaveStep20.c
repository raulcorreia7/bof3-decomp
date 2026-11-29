#include "shop_00.h"

/* func_801D6018 */
MATCH void Menu_SaveStep20(void) {
    u8 count;

    MENU_DRAW_HEADER();
    if (g_UIWindowChannel & FRONTEND_FLAG_CONFIRM) {
        if (D_8014865B == 0) {
            count      = D_80148651;
            D_80148654 = 0;
            D_80148651 = count + 1;
        } else {
            D_80148651 = 3;
            D_80148652 = 0;
        }
    }
}
