#ifndef OVERLAY_BMAGIC_MAGIC078_03_H
#define OVERLAY_BMAGIC_MAGIC078_03_H

/* The bmagic/magic078/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The ring angles the leech bands step through. */
extern s32         D_801F089C[];
extern s32         D_801F08B8[];
extern MagicModule g_BMagicModule;

void func_800AF0F8(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

#endif
