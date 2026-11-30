#ifndef OVERLAY_WORLD02_AREA091_13_H
#define OVERLAY_WORLD02_AREA091_13_H

/* The world02/area091/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* D_801F3B44 */
extern Callback g_AreaSubStepHandlers[];

/* The spiral's signed rotation step of each of the three rings. */
extern s8 D_801F3BA4[];

void func_801F2ED4(u16 radius, u16 color);

#endif
