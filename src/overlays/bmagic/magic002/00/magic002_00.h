#ifndef OVERLAY_BMAGIC_MAGIC002_00_H
#define OVERLAY_BMAGIC_MAGIC002_00_H

/* The bmagic/magic002/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern BattleEffect* D_801EC2E0;

/* The direction the magic002 sphere's two shades are measured against. */
extern SVECTOR     D_801EEC10;
extern MagicModule g_BMagicModule;

void func_801EF030(s32 x, s32 y, u16 radius, s32 phase);
void func_801EF1FC(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2);

#endif
