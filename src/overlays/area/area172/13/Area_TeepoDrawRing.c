#include "area172_13.h"

#include "overlays/area/shared/Area_DrawRadialLight.h"

/* func_801F36C0 */
MATCH void Area_TeepoDrawRing(void* position, s32 radius, s32 colors) {
    Area_DrawRadialLight(position, radius, colors, 4);
}
