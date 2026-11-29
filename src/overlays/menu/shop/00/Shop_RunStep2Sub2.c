#include "shop_00.h"

/* Step table dispatched by the shop state counter. */

/* func_801D14B0 */
MATCH void Shop_RunStep2Sub2(void) {
    SYS_DISPATCH_BYTE(g_ShopStep2Sub2StepRoutines, g_MenuStep.state);
}
