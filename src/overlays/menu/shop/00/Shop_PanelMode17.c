#include "shop_00.h"

/* func_801E440C */
MATCH void Shop_PanelMode17(void) {
    g_ShopPanel17StepRoutines[g_UIPanelCurrent->state]();
    func_801E4E9C(g_UIPanelCurrent);
}
