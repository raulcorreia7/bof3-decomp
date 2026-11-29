#include "start_08.h"

/* func_801D2410 */
MATCH void Menu_RunStartStep6(void) {
    SYS_DISPATCH_BYTE(g_MenuStartStep6StepRoutines, g_MenuStep.sub_step);
}
