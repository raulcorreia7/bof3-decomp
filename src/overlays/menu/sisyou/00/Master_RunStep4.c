#include "sisyou_00.h"

/* Sub-handler table of sisyou step 4 (g_MasterMenuStepRoutines[4] is Master_RunStep4); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D32D4 */
MATCH void Master_RunStep4(void) {
    SYS_DISPATCH_BYTE(g_MenuMasterStep4StepRoutines, g_MenuMasterSubStep);
}
