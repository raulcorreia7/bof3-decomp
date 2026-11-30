/* area058: one source file; the bytes show no boundary inside this image. */
#include "area058_13.h"

/* func_801F2C04 */
MATCH static s32 Area_PressSwitch(void) {
    s32 bit;

    SYS_SetFlag(g_SceneEventFlags, 111);
    for (bit = 109; bit < 113; bit++) {
        if (SYS_TestFlag(g_SceneEventFlags, bit) == 0) {
            return 0;
        }
    }
    SYS_SetFlag(g_SceneEventFlags, 113);
    return 0;
}
