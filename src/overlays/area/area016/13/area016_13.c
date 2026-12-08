/* area016: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area016_13.h"

/* Declared file-locally: this module's shared header omits the byte; sibling
 * overlays' area016_13.h declare it s8. */
#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C38 */
#define AREA_REGION_TABLE  g_AreaRegionMessages
#define AREA_REGION_COUNT  9
#define AREA_MAP_POINTS    g_AreaMapPoints
#define AREA_SPOT_TABLE    g_AreaFishingSpots
#define AREA_SPOT_FISH     g_AreaFishingSpotFish
#define AREA_SPOT_COUNT    3
#define AREA_SPOT_STRIDE   5
#define AREA_SPOT_FISH_MAX 5
#define AREA_MANILLO_NAME  g_AreaManilloName
#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F2EEC */
#include "overlays/area/shared/Area_StepByCellCode.inc.c"
