/* area076: one source file; the bytes show no boundary inside this image. */
#include "area076_13.h"

/* area076's code in link order: one translation unit for the whole .text run. */

MATCH s32 func_801F2C04(void) {
    s8* state = &g_SceneEventState.mode;

    if (*state == 5) {
        *state                 = 0;
        g_SceneEventState.step = 0;
        D_801448E9             = 0;
    }
    return 0;
}
