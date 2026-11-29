#include "sisyou_00.h"

/* Sub-handler table of sisyou step 2 (g_MasterMenuStepRoutines[2] is Master_RunStep2); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D278C */
MATCH void Master_RunStep2(void) {
    SYS_DISPATCH_BYTE(g_MenuMasterStep2StepRoutines, g_MenuMasterSubStep);
}
