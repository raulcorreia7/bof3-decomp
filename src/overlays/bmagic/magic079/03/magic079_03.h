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

extern s32 D_801F037C[];

void BMagic_DrainOrbAEnd(void);
void BMagic_DrainOrbAPlace(void);
void BMagic_DrainOrbARun(void);
void BMagic_DrainOrbASignal(void);
void BMagic_DrainOrbASink(void);
void BMagic_DrainOrbBDrop(void);
void BMagic_DrainOrbBEnd(void);
void BMagic_DrainOrbBPlace(void);
void BMagic_DrainOrbBRun(void);
void BMagic_DrainOrbBWait(void);
void BMagic_DrainOrbCEnd(void);
void BMagic_DrainOrbCPlace(void);
void BMagic_DrainOrbCWait(void);
void Effect_CountUpAndStep(void);
void BMagic_DrainOrbDiscEnd(void);
void BMagic_DrainOrbDiscPlace(void);
void BMagic_DrainOrbDiscWait(void);
void Effect_CountUpAndStep_801EFF08(void);

#endif
