#include "area170_13.h"

/* func_801F44F8 */
MATCH void Area_HeShellsGateRun(void) {
    SYS_DISPATCH_BYTE(D_801F57BC + 0x100, SELF(Actor)->header.step);
}
