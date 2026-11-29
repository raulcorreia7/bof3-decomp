#include "shop_00.h"

/* func_801E4224 */
MATCH void Shop_PanelMode15(void) {
    g_ShopPanel15StepRoutines[g_UIPanelCurrent->state]();
    func_801E45C0(g_UIPanelCurrent);
}
