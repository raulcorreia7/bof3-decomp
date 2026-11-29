#include "area118_13.h"

/* func_801F2E20 */
MATCH void Area_FactoryPulseRun(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x14, SELF(Actor)->header.mode);
}
