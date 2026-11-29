#include "start_08.h"

/* func_801DB550 */
MATCH void Menu_StartStep8(void) {
    SYS_DISPATCH_BYTE(D_801EC578, g_MenuStep.sub_step);
}
