#include "sisyou_00.h"

/* Sub-handler table of sisyou step 1 (g_MasterMenuStepRoutines[1] is Master_RunMenuSub); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2688 */
MATCH void Master_RunMenuSub(void) {
    SYS_DISPATCH_BYTE(g_MasterMenuSubStepRoutines, g_MenuMasterSubStep);
}
