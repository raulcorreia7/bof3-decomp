#include "shop_00.h"

/* func_801DE850 */
MATCH void Menu_RunPartySwapSub3(void) {
    SYS_DISPATCH_BYTE(g_PartySwapSub3StepRoutines, g_MenuStep.state);
}
