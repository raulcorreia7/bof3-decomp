#include "shop_00.h"

/* Step table dispatched by the shop state counter. */

/* func_801D12C0 */
MATCH void Shop_RunStep2Sub1(void) {
    SYS_DISPATCH_BYTE(g_ShopStep2Sub1StepRoutines, g_MenuStep.state);
}
