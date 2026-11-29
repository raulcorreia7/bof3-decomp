#include "sisyou_00.h"

/* Sub-handler table of sisyou step 3 (g_MasterMenuStepRoutines[3] is func_801D2BE8); the
 * sub-step byte g_MenuMasterSubStep selects the entry. */

MATCH void func_801D2BE8(void) {
    SYS_DISPATCH_BYTE(g_MenuMasterStep3StepRoutines, g_MenuMasterSubStep);
}
