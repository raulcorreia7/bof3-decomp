#include "start_08.h"

/* func_801D2DAC */
MATCH void Menu_RunStartStep2(void) {
    SYS_DISPATCH_BYTE(g_MenuStartStep2StepRoutines, g_MenuStep.sub_step);
}
