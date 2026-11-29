#include "shop_00.h"

/* func_801E4338 */
MATCH void Shop_PanelMode16(void) {
    g_ShopPanel16StepRoutines[g_UIPanelCurrent->state]();
    Menu_DrawCuePanel(g_UIPanelCurrent);
}
