#include "sisyou_00.h"

/* Sisyou step table: the seven step handlers Master_MenuStep0, Master_RunMenuSub, Master_RunStep2, Master_RunStep3, Master_RunStep4, Master_RunStep5 and Menu_ApplyMasterMode, indexed by the step byte g_MenuMasterStep. */

MATCH void Menu_UpdateMaster(void) {
    SYS_DISPATCH_BYTE(g_MasterMenuStepRoutines, g_MenuMasterStep);
}
