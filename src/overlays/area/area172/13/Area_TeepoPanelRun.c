#include "area172_13.h"

/* func_801F4D80 */
MATCH void Area_TeepoPanelRun(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x1714, SELF(Actor)->header.mode);
}
