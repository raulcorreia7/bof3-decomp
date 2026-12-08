/* area016: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area016_13.h"

/* Declared file-locally: this module's shared header omits the byte; sibling
 * overlays' area016_13.h declare it s8. */
#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F2C38 */
MATCH void Fishing_ShowLocation(void) {
    AREA_SHOW_WORLDMAP_SPOT_STRIDED(g_AreaRegionMessages, 9, g_AreaMapPoints, g_AreaFishingSpots, g_AreaFishingSpotFish,
                                    3, 5, 5, g_AreaManilloName);
}

/* func_801F2EEC */
#include "overlays/area/shared/Area_StepByCellCode.inc.c"
