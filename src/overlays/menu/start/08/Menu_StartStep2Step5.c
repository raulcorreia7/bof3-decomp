#include "start_08.h"

/* func_801D3848 */
MATCH void Menu_StartStep2Step5(void) {
    SYS_DISPATCH_BYTE(D_801EC3D4, g_MenuStep.state);
}
