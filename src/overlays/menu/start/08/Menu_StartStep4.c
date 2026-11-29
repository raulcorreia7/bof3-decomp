#include "start_08.h"

/* func_801D52AC */
MATCH void Menu_StartStep4(void) {
    SYS_DISPATCH_BYTE(D_801EC41C, g_MenuStep.sub_step);
}
