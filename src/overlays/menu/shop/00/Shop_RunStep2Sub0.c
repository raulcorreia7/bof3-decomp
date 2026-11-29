#include "shop_00.h"

/* Step table dispatched by the shop state counter. */

/* func_801D1120 */
MATCH void Shop_RunStep2Sub0(void) {
    SYS_DISPATCH_BYTE(g_ShopStep2Sub0StepRoutines, g_MenuStep.state);
}
