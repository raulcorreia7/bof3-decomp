#include "area117_13.h"

#include "overlays/area/shared/Area_ScreenSlideDownStep.h"

/* func_801F3024 */
MATCH void Area_FactoryEntranceGateRaise(void) {
    AREA_SCREEN_SLIDE_DOWN_STEP(Area_FactoryEntranceGateWait, Area_FactoryEntranceDrawGate);
}
