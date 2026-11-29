#include "shop_00.h"

/* func_801D10E4 */
MATCH void Shop_RunStep2(void) {
    SYS_DISPATCH_BYTE(g_ShopStep2StepRoutines, g_MenuStep.sub_step);
}
