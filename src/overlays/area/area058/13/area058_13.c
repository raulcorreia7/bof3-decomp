/* area058: one source file; the bytes show no boundary inside this image. */
#include "overlays/area/worlds/world01.h"
#include "overlays/area/area.h"

/* func_801F2C04 */
MATCH static s32 Area_PressSwitch(void) {
    Area_PressSwitchFlag(111);
    return 0;
}

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(58);
