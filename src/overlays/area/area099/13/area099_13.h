#ifndef OVERLAY_WORLD02_AREA099_13_H
#define OVERLAY_WORLD02_AREA099_13_H

/* The world02/area099/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern u8       D_80144EA0[];
extern Callback g_AreaRiseHandlers[];

extern s8 D_801F4990[];

extern Callback g_AreaHopHandlers[];

void Area_RiseStart(void);
void Area_RiseStep(void);
void Area_HopStart(void);
void Area_HopStep(void);

#endif
