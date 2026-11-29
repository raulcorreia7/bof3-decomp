#include "shop_00.h"

/* func_801E200C */
MATCH void Shop_RunStep9(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9StepRoutines, g_MenuStep.sub_step);
}
