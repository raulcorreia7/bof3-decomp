#include "area117_13.h"

#include "overlays/area/shared/Area_FadingCellStep.h"

/* func_801F36CC */
MATCH void Area_FactoryEntrancePanelRise(void) {
    AREA_FADING_CELL_STEP(D_801F4640, Area_FactoryEntranceDrawPanel, Area_FactoryEntranceDrawPanelLine);
}
