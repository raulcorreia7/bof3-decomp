/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area088_13.h"

#include "shared/Area_DrawHUDBanner.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4CD8 */
MATCH void Area_RunMode_801F4CD8(void) {
    SYS_DISPATCH_BYTE(g_AreaMode3Routines, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SpawnFlock.h"

#include "overlays/area/shared/Actor_StartFlying.h"

#include "overlays/area/shared/Actor_Fly.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F512C */
MATCH void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDispatchModeRoutines, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.h"

MATCH void func_801F5170(void) {
    AREA_START_CELL_ACTOR(D_801F591C, D_801F591D);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.h"

#include "overlays/area/shared/WorldMap_UpdateClouds.h"
