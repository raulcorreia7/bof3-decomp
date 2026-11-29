#include "start_08.h"

/* func_801D7204 */
MATCH void Menu_StartStep3(void) {
    SYS_DISPATCH_BYTE(D_801EC460, g_MenuStep.sub_step);
}
