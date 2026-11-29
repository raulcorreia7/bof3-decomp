#include "area117_13.h"

/* func_801F33B4 */
MATCH void Area_FactoryEntrancePanelRun(void) {
    SYS_DISPATCH_BYTE(D_801F4624 + 0x20, SELF(Actor)->header.step);
}
