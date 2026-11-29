#include "shop_00.h"

/* func_801D66C8 */
MATCH void Shop_Step10Step6(void) {
    if (g_UIWindowChannel & FRONTEND_FLAG_CONFIRM) {
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
    }
}
