#ifndef OVERLAY_WORLD03_AREA115_13_H
#define OVERLAY_WORLD03_AREA115_13_H

/* The world03/area115/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "common/geometry.h"
#include "sys/actor.h"
#include "overlays/area/worlds/world03.h"
#include <rand.h>

/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey        D_801F4D7C[5];
extern WorldMapPoint      D_801F4D90[];
extern u16                D_801F4E90[5][16];
extern FishingLocationRow D_801F4F30[2];
extern u8                 D_801F4F3C[]; /* the "Manillo" text at +0x10 */
extern Callback           D_801F4F48[];
/* D_801F4F5C */
extern Callback           g_AreaModeRoutines[];
/* D_801F4F74 */
extern Callback           g_AreaSubStepRoutines[];
extern u8                 D_801F4F84[]; /* one four-byte sprite cell per id: w, h, u0, v0 */
#define AREA_HUD_SPRITE_CELLS D_801F4F84
extern WorldMapMarker D_801F4FDC[6];
#define AREA_HUD_MASK_TABLE D_801F4FDC
/* D_801F4FF4 */
extern Callback g_AreaMode2Routines[];
/* D_801F5018 */
extern Callback g_AreaMode3Routines[];

/* func_801F34CC */
void Area_RunStep(void);
/* func_801F35BC */
void Area_Update(void);

/* The value of area update step in the shared Area_Update body. */

#include "overlays/area/shared/world_cloud.h"

/* D_801F4F64 */
extern Callback g_AreaStepRoutines[];

#endif
