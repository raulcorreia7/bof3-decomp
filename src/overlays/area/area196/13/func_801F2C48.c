#include "area196_13.h"

MATCH void func_801F2C48(void) {
    SELF(Actor)->timer  = 0;
    SELF(Actor)->unk_0A = 0;
    SELF(Actor)->header.step += 1;
    Area_DrawRingCone(0);
    func_801F3850();
}
