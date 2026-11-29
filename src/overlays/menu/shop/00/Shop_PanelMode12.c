#include "shop_00.h"

/* func_801E3CF8 */
MATCH void Shop_PanelMode12(void) {
    g_ShopPanel12StepRoutines[g_UIPanelCurrent->state]();
    func_801E1710(g_UIPanelCurrent);
}
