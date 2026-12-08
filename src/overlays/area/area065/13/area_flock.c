#include "area065_13.h"

#include "overlays/area/shared/Area_DrawHUDValue.inc.c"

/* func_801F41B0 */
MATCH static void Area_UpdateMode_801F41B0(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F4604 */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

MATCH static void func_801F4648(void) {
    AREA_START_MAP_POINT_ACTOR(D_801F4DE0)
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"

#include "overlays/area/shared/g_AreaFlockModeHandlers.inc.c"

static u8 s_gap_801F532C[24] = {
    0x00, 0x00, 0x00, 0xE0, 0x00, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20,
    0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x01, 0x01,
};

/* D_801F5344 */
Callback g_AreaMode2ModeHandlers[2] = {func_801F4648, Area_StepStreamSetDrawMode};

static u8 s_gap_801F534C[10] = {
    0x00, 0x50, 0x00, 0x00, 0xA0, 0xC0, 0x00, 0x00, 0x0A, 0x0C,
};
