#include "area196_13.h"

MATCH void func_801F2CA4(void) {
    if (g_AreaSceneMode == 1) {
        SELF(Actor)->header.step += 1;
    }
    Area_DrawRingCone(0);
}
