#include "area119_13.h"

#include "overlays/area/shared/Area_ScreenSlideDownStep.h"

/* func_801F3210 */
MATCH void Area_HugeSlugSlideIn(void) {
    AREA_SCREEN_SLIDE_DOWN_STEP(Area_HugeSlugSlideWait, Area_HugeSlugDrawSlide);
}
