/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area121_14.h"
#include "overlays/area/shared/world_cloud.h"

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* func_801F418C */
MATCH static void Area_UpdateMode_801F418C(void) {
    SYS_DISPATCH_BYTE_CELL(D_801F6870, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45E0 */
MATCH static void Area_UpdateMode_801F45E0(void) {
    SYS_DISPATCH_BYTE_CELL(D_801F6894, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

MATCH void func_801F4624(void) {
    AREA_START_CELL_ACTOR(D_801F64E8, D_801F64E9);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateCloudPair.inc.c"

MATCH void func_801F477C(void) {
    AREA_WORLDMAP_UPDATE_CLOUD_PAIR();
}
