#include "shop_00.h"

/* func_801E44E0 */
MATCH void Shop_PanelMode18(void) {
    g_ShopPanel18StepRoutines[g_UIPanelCurrent->state]();
    func_801E1E80(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}
