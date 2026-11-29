#include "area119_13.h"

/* func_801F3298 */
MATCH void Area_HugeSlugSlideWaitFlag(void) {
    if (SYS_TestFlag(g_SceneFlagRows[9], 15) != 0) {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 0x3E + 0x41] = 0xA1;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 0x3F + 0x41] = 0xA1;
        SELF(Actor)->header.step                              = 1;
    }
    Area_HugeSlugDrawSlide();
}
