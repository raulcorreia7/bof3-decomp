#include "shop_00.h"

/* Step table dispatched by the shop state counter. */

MATCH void func_801D3310(void) {
    SYS_DISPATCH_BYTE(g_ShopStep8StepRoutines, g_MenuStep.sub_step);
}
