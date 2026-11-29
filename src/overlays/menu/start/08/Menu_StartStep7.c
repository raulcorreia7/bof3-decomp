#include "start_08.h"

/* func_801DB5AC */
MATCH void Menu_StartStep7(void) {
    SYS_DISPATCH_BYTE(D_801EC58C, g_MenuStep.sub_step);
}
