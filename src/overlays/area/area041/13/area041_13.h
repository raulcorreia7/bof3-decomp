#ifndef OVERLAY_WORLD01_AREA041_13_H
#define OVERLAY_WORLD01_AREA041_13_H

/* The world01/area041/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

extern u8 D_80144EA0[];

/* Area_SlideDraw */
/* Area_SlideDraw */
/* func_801F2EFC */
void Area_SlideDraw(void);
/* Area_SlideDrawTop */
/* Area_SlideDrawTop */
/* func_801F3064 */
void Area_SlideDrawTop(void);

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
/* func_801F387C */
void Area_ToppleDrawTilted(s32 angle);

/* The game-overlay state bytes the cancel path resets. */

/* Area_TintUp */
/* Area_TintUp */
/* func_801F4118 */
void Area_TintUp(void);

#endif
