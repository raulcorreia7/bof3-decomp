#include "shop_00.h"

/* func_801D6184 */
MATCH void Shop_RunStep10(void) {
    SYS_DISPATCH_BYTE(g_ShopStep10StepRoutines, g_MenuStep.sub_step);
}
