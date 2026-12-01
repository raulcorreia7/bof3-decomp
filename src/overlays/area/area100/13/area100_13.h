#ifndef OVERLAY_WORLD02_AREA100_13_H
#define OVERLAY_WORLD02_AREA100_13_H

/* The world02/area100/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern u8  D_801F407C[];
/* D_801F4084 */
extern u8  g_AreaModeHandlers[];
extern u16 D_801F4F5C[];
extern u8  D_801F4F68[];

/* func_801F31E8 */
void Area_WyndiaBasementBeamDraw(Vec3S32* pos, s32 height);

#endif
