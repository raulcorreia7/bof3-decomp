#ifndef OVERLAY_WORLD00_AREA033_13_H
#define OVERLAY_WORLD00_AREA033_13_H

/* The world00/area033/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world00.h"
#include "sys/scene.h"
#include "gfx/prim.h"

/* The scratchpad quad vertices the map arrow draws through. */
/* The map step: 9 runs the area entry instead of the reset. */
/* The party focus point: the camera-scroll targets, x then y, in 16.16. */
/* The world-map entry keys WORLD_MAP_SELECT_KEY_SCRIPT scans. */
extern WorldMapKey D_801F4CB0[6];
/* The tile map scan: four byte records per work row, the map offset and code. */
extern u8          D_801F4CC8[];

#include "overlays/area/shared/WorldMapMessage.h"

#define WORLD_MAP_MESSAGE_ROWS 6
extern WorldMapMessageRow D_801F4EA4[WORLD_MAP_MESSAGE_ROWS];
/* The work-step handler table indexed by the record's step byte. */
/* Step tables the step bytes select. */
extern void (*g_AreaModeHandlers[])(void);
extern void (*g_AreaSubStepHandlers[])(void);
/* The map arrow sprite's width, height, u and v per sprite id. */
extern u8 D_801F4FA0[];
#define AREA_HUD_SPRITE_CELLS D_801F4FA0
/* The world map marker rows the step handler selects by a controller mask. */
extern WorldMapMarker D_801F4FF8[6];
extern void (*D_801F5010[])(void);
/* D_801F501C */
/* The script id and tile-mode byte tables indexed by twice the spawn row. */
/* D_801F502C */
extern void (*g_AreaMode2Handlers[])(void);
#define AREA_HUD_MASK_TABLE D_801F4FF8

/* func_801F34EC */
void Area_Update(void);
/* The value of area update step in the shared Area_Update body. */

/* func_801F3FF8 */
void Area_WorldMapDrawHud(s16 x, s16 y);

#include "overlays/area/shared/world_cloud.h"

void func_801A4BC0(s32 column, s32 row, s32 code);

void Actor_SetScreenBottom(void);
void Actor_SlideScreenLeft(void);
void Actor_SlideScreenX(void);
void Area_HudBoxHold(void);
void Area_HudBoxSlideIn(void);
void Area_HudBoxSlideOut(void);
void Area_RequestRestartOnEntryChange(void);
void Area_RunStepAndSubStep_801F33D4(void);
void Area_SlideHUDBannerLeft(void);
void Area_WidenActor(void);
void func_801F2F94(void);
void func_801F3020(void);
void Actor_SpawnFlock(void);
void Actor_StartFlying(void);

#endif
