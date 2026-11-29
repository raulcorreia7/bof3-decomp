#include "sisyou_00.h"

/* Sub-handler table of sisyou step 5 (g_MasterMenuStepRoutines[5] is Master_RunStep5); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D3924 */
MATCH void Master_RunStep5(void) {
    SYS_DISPATCH_BYTE(g_MenuMasterStep5StepRoutines, g_MenuMasterSubStep);
}
