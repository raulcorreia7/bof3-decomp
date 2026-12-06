#ifndef OVERLAY_BMAGIC_MAGIC098_03_H
#define OVERLAY_BMAGIC_MAGIC098_03_H

/* The bmagic/magic098/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The scratch words g_ScratchPad read as halfwords: the bolt radius, angle, flicker and segment count. */
extern s16 g_ScratchPadHalves[];
extern s16 D_1F800002;
extern s16 D_1F800004;
extern s16 D_1F800008;
/* The bolt point g_ScratchPadVectors, also read as halfwords. */

/* func_801EF5D4 */
void BMagic_LightningBoltDrawBand(s16 band_height, u16 radius, u16 jitter_mask);
/* func_801EFE24 */
void BMagic_LightningBoltDrawArcs(void);
/* func_801F00C4 */
void BMagic_LightningBoltDrawFlash(void);

void BMagic_LightningBoltRise(void);
void BMagic_LightningBoltUpdate(void);
void Effect_CountDownAndPickRandom(void);
void Effect_CountDownByTwoAndEnd(void);
void Effect_ReleaseTarget(void);

#endif
