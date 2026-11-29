#include "engine/slus/slus.h"

/* Otherwise it snaps to target and rebuilds D_801481D8 from D_801481E0 + 0x2AA. The two arms spell the comparison with the masked accumulator on the left. */
MATCH u8 Camera_StepX(s16 target, s8 step) {
    s32  value;
    u16* angle;
    s32  coord;

    if (step != 0) {
        angle  = &g_AreaCamera.angle.vx;
        value  = *angle + step;
        *angle = value;
        if (step > 0) {
            if ((value & ANGLE_MASK) < target) {
                return 1;
            }
        } else {
            if ((value & ANGLE_MASK) > target) {
                return 1;
            }
        }
    }
    g_AreaCamera.angle.vx = target;
    coord                 = D_801481E0 + 682;
    D_801481D8.vx         = target + coord;
    return 0;
}
