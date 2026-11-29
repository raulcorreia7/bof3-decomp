#include "sisyou_00.h"

/* Sub-handler table of sisyou step 3 (g_MasterMenuStepRoutines[3] is Master_RunStep3); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2BE8 */
MATCH void Master_RunStep3(void) {
    SYS_DISPATCH_BYTE(g_MenuMasterStep3StepRoutines, g_MenuMasterSubStep);
}
