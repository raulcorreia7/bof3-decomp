#include "area/map.h"

/* Payload data: no stack prologue and no `jr $ra` in the block. */
u8       D_801F2C00[4]  = {0xB5, 0x00, 0x00, 0x00};
u8       D_801F2C04[52] = {0xE0, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x02, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0xE0, 0x03, 0x00, 0x10, 0x00, 0x41, 0x00, 0xE0, 0x0F, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0xE0, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0C, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0xE0, 0x1A, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00};
u8*      D_801F2C38[1]  = {(u8*)D_801F2C38};
AreaLoad D_801F2C3C     = {D_801F2C04,
                           NULL,
                           (u8*)&D_801F2C3C,
                           NULL,
                           (u8*)D_801F2C38,
                           NULL,
                           NULL,
                           NULL,
                           D_801F2C04,
                           NULL,
                           NULL,
                           NULL,
                           0,
                           0,
                           AREA_LOAD_FLAG_FISHING,
                           0,
                           NULL,
                           NULL,
                           NULL,
                           NULL};
