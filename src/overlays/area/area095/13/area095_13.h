#ifndef OVERLAY_WORLD02_AREA095_13_H
#define OVERLAY_WORLD02_AREA095_13_H

/* The world02/area095/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* The cell each of the payload's fifteen quads is drawn at. */
/* D_801F3694 */
extern AreaQuadCell g_AreaFloorTileCells[];

/* The quad part word: the tag in the high half, the tile in the low half. */
#define AREA_QUAD_PART_WORD     ((0xB600u << 16) | 0xB102u)

/* The payload's fifteen quad cells, three bytes each. */
#define AREA_PAYLOAD_QUAD_COUNT 15

/* func_801F2C48 */
void Area_FloorTilesStart(void);

void Area_FloorTilesCountdown(void);
void Area_FloorTilesWait(void);
void Area_SweepDepthStep(void);

#endif
