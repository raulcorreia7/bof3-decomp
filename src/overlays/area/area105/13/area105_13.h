#ifndef OVERLAY_WORLD02_AREA105_13_H
#define OVERLAY_WORLD02_AREA105_13_H

/* The world02/area105/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* A cell row func_801F2D9C draws: its first cell and its size, in cells. */
extern AreaCellRect g_Area105CellRows[3]; /* g_AreaStepHandlers + 0x10 */

void func_801F2C94(void);
void func_801F2CDC(void);
void func_801F2D38(void);

void func_801F32B0(void);

extern void* D_801F3424[];

#endif
