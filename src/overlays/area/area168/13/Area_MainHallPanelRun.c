#include "area168_13.h"

/* func_801F3D6C */
MATCH void Area_MainHallPanelRun(void) {
    SYS_DISPATCH_BYTE(D_801F4B2C + 0x74, SELF(Actor)->header.step);
}
