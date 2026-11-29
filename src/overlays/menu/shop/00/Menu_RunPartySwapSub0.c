#include "shop_00.h"

/* func_801DE1C4 */
MATCH void Menu_RunPartySwapSub0(void) {
    SYS_DISPATCH_BYTE(g_PartySwapSub0StepRoutines, g_MenuStep.state);
}
