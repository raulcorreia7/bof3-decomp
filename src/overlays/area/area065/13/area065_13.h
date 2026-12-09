#ifndef OVERLAY_WORLD01_AREA065_13_H
#define OVERLAY_WORLD01_AREA065_13_H

/* The world01/area065/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "overlays/area/shared/world_cloud.h"

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey D_801F4DB4[11];
#define AREA_HUD_SPRITE_CELLS D_801F52B0
/* The spawn step handler table indexed by the record's step byte. */
extern GuestCallback  g_AreaCellTypeStepHandlers[5];
/* D_801F5288 */
extern GuestCallback  g_AreaModeHandlers[2];
extern GuestCallback  g_AreaStepHandlers[4];
extern GuestCallback  g_AreaSubStepHandlers[4];
extern u8             D_801F52B0[112];
extern WorldMapMarker D_801F5308[6];
extern GuestCallback  g_AreaFlockModeHandlers[3];

/* The value of area update step in the shared Area_Update body. */

/* The signed spawn focus offsets, one (x, y) pair per spawn row. */
/* D_801F532C */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F533C */
extern GuestCallback g_AreaMode2ModeHandlers[2];
#define AREA_HUD_MASK_TABLE D_801F5308

extern WorldMapPoint      D_801F4DE0[];
extern u16                D_801F50FC[11][16];
extern FishingLocationRow D_801F525C[2];
extern u8                 D_801F5268[]; /* the "Manillo" text at +0x10 */

/* func_801F40FC */
void Area_DrawHUDValue(s16 x, s16 y);
void Area_Update(void);

#endif
