#ifndef OVERLAY_WORLDMAP_H
#define OVERLAY_WORLDMAP_H

#include "types.h"
#include "area/map.h"

/* func_8019A194 */
u8 WorldMap_FindRegion(void);

/* func_8019A1D4 */
WorldMapPoint* WorldMap_GetPoints(void);
/* func_801A839C */
void           WorldMap_UpdateLocationGuide(void);
/* func_801A852C */
void           WorldMap_RunFairyEntry(void);

#endif
