#include "common.h"
#include "area/map.h"

/* Payload data: no stack prologue and no `jr $ra` in the block. */
u8       D_801F2C00[4]  = {0xF2, 0x00, 0x00, 0x00};
u8       D_801F2C04[12] = {0x09, 0x08, 0x17, 0x00, 0x00, 0x4A, 0x80, 0x41, 0x00, 0x01, 0x07, 0x00};
u8       D_801F2C10[4]  = {0xFF, 0x00, 0x00, 0x00};
u8*      D_801F2C14[1]  = {(u8*)D_801F2C14};
AreaLoad D_801F2C18     = {D_801F2C10, NULL, (u8*)&D_801F2C18, NULL, (u8*)D_801F2C14, NULL, NULL, NULL, D_801F2C04, NULL, NULL, NULL, 0, 0, 0, 0, NULL, NULL, NULL, NULL};
