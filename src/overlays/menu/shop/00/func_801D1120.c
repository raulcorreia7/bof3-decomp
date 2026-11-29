#include "shop_00.h"

/* Step table dispatched by the shop state counter. */

MATCH void func_801D1120(void) {
    SYS_DISPATCH_BYTE(g_ShopStep2Sub0StepRoutines, g_MenuStep.state);
}
