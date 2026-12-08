/* The screen slide and area update shared by the area overlays. */
#include "area168_13.h"

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area168 floor quad twice, once per sprite row: the corners start level with the
 * work record's ground, then each pass lifts them to the terrain and queues its cell primitive. */
/* func_801F3914 */
#define AREA_TERRAIN_PAIR_SCALE  (D_801F4B2C + AREA_ROW_SCALE_OFFSET)
#define AREA_TERRAIN_PAIR_INIT_Z 1
#include "overlays/area/shared/Area_UpdateTerrainPair.inc.c"
