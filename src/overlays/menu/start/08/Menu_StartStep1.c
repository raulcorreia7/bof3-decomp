#include "start_08.h"

/* func_801D1B24 */
MATCH void Menu_StartStep1(void) {
    SYS_DISPATCH_BYTE(D_801EC380, g_MenuStep.sub_step);
}
