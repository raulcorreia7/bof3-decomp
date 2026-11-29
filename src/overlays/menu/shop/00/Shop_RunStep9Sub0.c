#include "shop_00.h"

/* func_801E2048 */
MATCH void Shop_RunStep9Sub0(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub0StepRoutines, g_MenuStep.state);
}
