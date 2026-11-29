#include "area011_13.h"

/* func_801F2C04 */
MATCH s32 Area_StepCameraDistance(void) {
    if (g_AreaCameraOffsetZ >= -0x13FF) {
        g_AreaCameraOffsetZ = g_AreaCameraOffsetZ - 0xA0;
    }
    g_AreaCameraRefreshCount = 2;
}
