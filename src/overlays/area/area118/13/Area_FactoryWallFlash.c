#include "area118_13.h"

#include "overlays/area/shared/Area_FadingCellStep.h"

/* func_801F447C */
MATCH void Area_FactoryWallFlash(void) {
    AREA_FADING_CELL_STEP(D_801F5138, Area_FactoryDrawWall, Area_FactoryDrawWallLine);
}
