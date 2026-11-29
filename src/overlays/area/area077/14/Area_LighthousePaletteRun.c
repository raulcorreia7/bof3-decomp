#include "area077_14.h"

/* func_801F4CDC */
MATCH void Area_LighthousePaletteRun(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x34, SELF(Actor)->header.step);
}
