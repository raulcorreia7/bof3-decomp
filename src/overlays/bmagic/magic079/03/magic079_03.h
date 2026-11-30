#ifndef OVERLAY_BMAGIC_MAGIC079_03_H
#define OVERLAY_BMAGIC_MAGIC079_03_H

/* The bmagic/magic079/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Callback D_801F02B4[];
extern Callback D_801F02C8[];

/* The ring radius of each timer cell, read by the effect's step branches. */
extern s32 D_801F02DC[];
extern s32 D_801F031C[];

extern Callback D_801F035C[];

extern Callback D_801F036C[];

extern s32         D_801F037C[];
extern MagicModule g_BMagicModule;

#endif
