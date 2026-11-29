#include "shop_00.h"

/* Mode table for the shop's active mode, indexed by the shared
 * shop-state byte g_MenuStep.state. */

MATCH void SAVE_DispatchState(void) {
    SYS_DISPATCH_BYTE(g_SaveStepRoutines, g_MenuStep.state);
}
