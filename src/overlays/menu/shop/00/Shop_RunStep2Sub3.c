#include "shop_00.h"

/* Step table dispatched by the shop state counter. */

/* func_801D27EC */
MATCH void Shop_RunStep2Sub3(void) {
    SYS_DISPATCH_BYTE(g_ShopStep2Sub3StepRoutines, g_MenuStep.state);
}
