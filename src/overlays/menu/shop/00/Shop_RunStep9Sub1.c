#include "shop_00.h"

/* func_801E2114 */
MATCH void Shop_RunStep9Sub1(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub1StepRoutines, g_MenuStep.state);
}
