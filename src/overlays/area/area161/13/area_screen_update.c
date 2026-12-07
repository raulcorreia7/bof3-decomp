/* The screen slide and area update shared by the area overlays. */
#include "area161_13.h"

#include "overlays/area/shared/Actor_SlideScreenUp.inc.c"

#include "overlays/area/shared/Area_FloorQuad.inc.c"

/* func_801F30D4 */
MATCH void Area_Update(void) {
    AREA_DRAW_FLOOR_QUAD((SELF(Actor)->direction << 21) | 0x150010F | (SELF(Actor)->direction == 0 ? 0x10000 : 0));
}
