#include "area121_14.h"

/* func_801F2CBC */
MATCH void Area_SteelBeachCameraApproach(void) {
    if (g_AreaCameraOffsetZ < 0x5DC) {
        g_AreaCameraOffsetZ += 0x40;
        g_ScriptState->cursor -= 2;
    } else {
        g_AreaCameraOffsetZ = 0x5DC;
        SELF(Actor)->unk_04 = 0;
    }
    g_AreaCameraRefreshCount = 2;
}
