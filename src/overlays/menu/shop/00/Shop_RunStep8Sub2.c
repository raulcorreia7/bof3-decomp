#include "shop_00.h"

/* Step table dispatched by the shop state counter. */

/* func_801D34F0 */
MATCH void Shop_RunStep8Sub2(void) {
    SYS_DISPATCH_BYTE(g_ShopStep8Sub2StepRoutines, g_MenuStep.state);
}
