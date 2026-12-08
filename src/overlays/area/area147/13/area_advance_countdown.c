/* The countdown step and area update shared by the area overlays. */
#include "area147_13.h"

#include "overlays/area/shared/Area_AdvanceCountdown.inc.c"

/* Draws the area147 floor quad once per part row, then the extra quad the work
 * record's unk_32 row selects, and queues each cell primitive. */
/* func_801F313C */
#define AREA_FLOOR_PAIR_TOP_Z       0x180
#define AREA_FLOOR_PAIR_SCALE       ((u8*)D_801F35D8)
#define AREA_FLOOR_PAIR_TILE_WORD   ((SELF(Actor)->direction << 21) | AREA147_FLOOR_PART_WORD | ((s16)SELF(Actor)->screen_x + i))
#define AREA_FLOOR_PAIR_EXTRA_Z     0x140
#define AREA_FLOOR_PAIR_EXTRA_TABLE D_801F35D8
#include "overlays/area/shared/Area_UpdateFloorPair.inc.c"
