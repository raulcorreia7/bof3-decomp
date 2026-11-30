#ifndef OVERLAY_BMAGIC_MAGIC012_00_H
#define OVERLAY_BMAGIC_MAGIC012_00_H

/* The bmagic/magic012/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);
void func_801EEEAC(void);
/* func_801EF79C */
void BMagic_BlitzBoltDraw(u8 unused, s32 semi);

extern MagicModule g_BMagicModule;

#endif
