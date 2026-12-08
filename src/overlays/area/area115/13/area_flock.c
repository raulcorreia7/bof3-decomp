/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area115_13.h"

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* func_801F4178 */
MATCH static void Area_UpdateMode_801F4178(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45CC */
MATCH static void Area_UpdateMode_801F45CC(void) {
    SYS_DISPATCH_BYTE(g_AreaMode2ModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Area_StartCellActor.inc.c"

MATCH static void func_801F4610(void) {
    AREA_START_MAP_POINT_ACTOR(D_801F4D90)
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"

#include "overlays/area/shared/g_AreaFlockModeHandlers.inc.c"

static u8 s_gap_801F5000[24] = {
    0x00, 0x00, 0x00, 0xE0, 0x00, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20,
    0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x01, 0x01,
};

/* D_801F5018 */
Callback g_AreaMode2ModeHandlers[2] = {func_801F4610, Area_StepStreamSetDrawMode};

static u8 s_gap_801F5020[10] = {
    0x00, 0x50, 0x00, 0x00, 0xA0, 0xC0, 0x00, 0x00, 0x0A, 0x0C,
};
