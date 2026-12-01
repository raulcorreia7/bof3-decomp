#ifndef OVERLAY_WORLD02_AREA105_13_H
#define OVERLAY_WORLD02_AREA105_13_H

/* The world02/area105/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* A cell row func_801F2D9C draws: its first cell and its size, in cells. */
typedef struct Area105CellRow {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
} Area105CellRow;

ASSERT_SIZE(Area105CellRow, 0x4);

extern Area105CellRow g_Area105CellRows[3]; /* g_AreaStepHandlers + 0x10 */

void func_801F2C94(void);
void func_801F2CDC(void);
void func_801F2D38(void);

#endif
