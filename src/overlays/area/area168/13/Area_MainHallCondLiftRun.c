#include "area168_13.h"

/* func_801F44B0 */
MATCH void Area_MainHallCondLiftRun(void) {
    SYS_DISPATCH_BYTE(D_801F4B2C + 0x8C, SELF(Actor)->header.step);
}
