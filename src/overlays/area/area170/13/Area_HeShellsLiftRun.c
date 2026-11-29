#include "area170_13.h"

/* func_801F3BE8 */
MATCH void Area_HeShellsLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F57BC + 0xD0, SELF(Actor)->header.step);
}
