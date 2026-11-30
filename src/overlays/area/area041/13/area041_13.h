#ifndef OVERLAY_WORLD01_AREA041_13_H
#define OVERLAY_WORLD01_AREA041_13_H

/* The world01/area041/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

extern u8 D_80144EA0[];

/* Area_SlideDraw */
/* Area_SlideDraw */
/* Area_SlideDrawTop */
/* Area_SlideDrawTop */

extern u8  D_801F42C8[];
extern u8  D_801F42CC[];
extern u8  D_801F42D0[];
extern u32 D_801F42D4[];
extern u8  D_801F42DC[];
/* D_801F42EC */
extern u8  g_AreaStepHandlers[];
extern u8  D_801F4308[];
extern u8  D_801F4334[];
extern u8  D_801F4344[];
extern s8  D_801F4354[];
/* The six-row sprite's cell pairs: row n's x is the byte at 2n and its y the byte one after. */
extern u8  D_801F4364[];
/* The six sprite words' low bytes, one per row. */
extern u8  D_801F4370[];
extern u8  D_801F5651[];
extern u16 D_801F5678[];
/* D_801F567C */
extern u8  g_AreaSubStepHandlers[];

/* Area_ToppleDrawTilted */
/* Area_ToppleDrawTilted */

/* The game-overlay state bytes the cancel path resets. */

/* Area_TintUp */
/* Area_TintUp */

#endif
