#ifndef OVERLAY_WORLD00_AREA016_13_H
#define OVERLAY_WORLD00_AREA016_13_H

/* The area016 world overlay's local declarations: its work record, spawn and
 * marker tables, and the handlers its units share. Only this image includes
 * the file. */

#include "overlays/area/worlds/world00.h"
#include "common/util.h"

#define AREA_SCENE_RECORD    0xF

/* Signed spawn offsets (Actor_StartFlying) as u16 words: 0x2000 and -0x2000. */
#define SPAWN_OFFSET_FORWARD 0x2000u
#define SPAWN_OFFSET_BACK    0xE000u

/* The overlay's data block at 0x801F4DA0..0x801F51E0 is one variable per
 * table, in retail address order, in D_801F4DA0_Data.c. */

/* Data, in address order. */
/* The steppers that must reload the cell after every store select the
 * volatile declaration. */
extern WorldMapKey   D_801F4D7C[9];
extern WorldMapPoint D_801F4DA0[137];
/* Key rows: column 0 is matched against g_GameEntryAreaId; column g_ScenarioState is
 * the value Fishing_ShowLocation passes on. */
extern u16           D_801F4FC4[9][16];
extern u8            D_801F50E4[28];
extern u8            D_801F50E5[]; /* the record-selector byte at +1 */
extern u8            D_801F50F4[]; /* the "Manillo" text at +0x10 */
extern Callback      g_AreaCellCodeStepHandlers[5];
extern Callback      D_801F5114[2];
extern Callback      g_AreaSubStepHandlers[4];
extern u8            D_801F513C[88];
#define AREA_HUD_SPRITE_CELLS D_801F513C
extern WorldMapMarker D_801F5194[6];
#define AREA_HUD_MASK_TABLE D_801F5194
extern Callback g_AreaFlockModeHandlers[3];
extern Callback g_AreaMode2Handlers[2];
extern u8       D_801F51D8[4];
extern u8       D_801F51DC[4];
extern u8       D_801F51E0[2];

void func_801F30EC(void);
void Area_RequestRestartOnEntryChange(void);
void Actor_SlideScreenLeft(void);
void Actor_SlideScreenX(void);
void Area_Update(void);
void Area_SlideHUDBannerLeft(void);
void Actor_SetScreenBottom(void);
void func_801F3828(void);
void func_801F3928(void);
void func_801F40C4(s16 x, s16 y);
void Actor_SpawnFlock(void);
void Actor_StartFlying(void);
void func_801F4610(void);
void Area_StepStreamSetDrawMode(void);
void Area_WidenActor(void);

/* The value of func 801f2eec table in the shared Area_StepByCellCode body. */

/* The value of area update step in the shared Area_Update body. */

#endif
