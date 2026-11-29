#include "shop_00.h"

/* func_801E2590 */
MATCH void Shop_RunStep9Sub2(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub2StepRoutines, g_MenuStep.state);
}
