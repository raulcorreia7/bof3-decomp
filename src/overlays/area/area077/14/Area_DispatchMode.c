#include "area077_14.h"

/* func_801F4034 */
MATCH void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x20, SELF(Actor)->header.mode);
}
