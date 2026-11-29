#include "shop_00.h"

/* func_801E3BA4 */
MATCH void Shop_PanelMode11(void) {
    g_ShopPanel11StepRoutines[g_UIPanelCurrent->state]();
    func_801E112C(g_UIPanelCurrent);
}
