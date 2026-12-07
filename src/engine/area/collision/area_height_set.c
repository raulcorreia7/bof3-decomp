#include "engine/slus/slus.h"

/* Stores value in the height-byte table of the map bundle at the scaled (s16) index. */
/* func_80155038 */
MATCH void Area_HeightSet(s32 x, s32 y, u8 value) {
    u8* base;

    base                                                                                      = (u8*)MAP_BUNDLE_BASE;
    base[g_AreaMapBundle.height_offset * 4 + (s16)x + (s16)y * ((AreaMapBundle*)base)->width] = value;
}
