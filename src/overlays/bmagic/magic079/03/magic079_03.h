#ifndef OVERLAY_BMAGIC_MAGIC079_03_H
#define OVERLAY_BMAGIC_MAGIC079_03_H

/* The bmagic/magic079/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Callback D_801F02B4[];

/* The ring radius of each timer cell, read by the effect's step branches. */
extern s32 D_801F02DC[];
extern s32 D_801F031C[];
extern s32 D_801F037C[];

/* func_801EF458 */
void BMagic_DrainOrbDraw(void);

extern Callback D_801F02C8[];
/* func_801F002C */
void            BMagic_DrainOrbDrawDisc(void);

extern Callback D_801F035C[];

extern Callback    D_801F036C[];
extern MagicModule g_BMagicModule;

#endif
