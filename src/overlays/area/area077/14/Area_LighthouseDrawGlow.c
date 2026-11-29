#include "area077_14.h"

/* func_801F4550 */
MATCH void Area_LighthouseDrawGlow(s32* pos, s16 radius) {
    MATRIX matrix;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    Area_LighthouseDrawFan(pos, radius >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, (radius * 2) >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, (radius * 3) >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, radius, 0x20, 0);
}
