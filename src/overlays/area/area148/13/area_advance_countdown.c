/* The countdown step and area update shared by the area overlays. */
#include "area148_13.h"

#include "overlays/area/shared/Area_AdvanceCountdown.inc.c"

/* Draws the area148 floor quad once per part row, then the extra quad the work
 * record's unk_32 row selects, and queues each part's cell primitive. */
/* func_801F31AC */
#define AREA_FLOOR_PAIR_TOP_Z       SELF(Actor)->screen_x
#define AREA_FLOOR_PAIR_SCALE       D_801F5018_U8
#define AREA_FLOOR_PAIR_TILE_WORD   ((SELF(Actor)->direction << 21) | (SELF(Actor)->gravity + i))
#define AREA_FLOOR_PAIR_EXTRA_TABLE D_801F5018
#include "overlays/area/shared/Area_UpdateFloorPair.inc.c"
