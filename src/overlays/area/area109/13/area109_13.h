#ifndef OVERLAY_WORLD02_AREA109_13_H
#define OVERLAY_WORLD02_AREA109_13_H

/* The world02/area109/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern u8 D_801F2E90[];

/* The ground height and scene mode of each of the eight variants the three
 * scene flags select, after the flag ids. */
#define g_AreaStepHeights ((u16*)(D_801F2E90 + 2))
#define g_AreaStepModes   (D_801F2E90 + 0xF)

s32 Area_SwitchHook(s32 cell_x, s32 cell_y);

#endif
