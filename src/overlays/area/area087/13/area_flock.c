/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area087_13.h"

#include "overlays/area/shared/Area_DrawHUDBanner.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41A8 */
MATCH static void Area_RunMode_801F41A8(void) {
    SYS_DISPATCH_BYTE(D_801F57E0, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SpawnFlock.h"

#include "overlays/area/shared/Actor_StartFlying.h"

#include "overlays/area/shared/Actor_Fly.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F45FC */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(D_801F5804, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.h"

MATCH static void func_801F4640(void) {
    AREA_START_CELL_ACTOR(D_801F4DD4, D_801F4DD5);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.h"

#include "overlays/area/shared/WorldMap_UpdateClouds.h"
