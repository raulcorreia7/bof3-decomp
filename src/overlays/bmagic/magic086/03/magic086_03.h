#ifndef OVERLAY_BMAGIC_MAGIC086_03_H
#define OVERLAY_BMAGIC_MAGIC086_03_H

/* The bmagic/magic086/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;
/* The first scratchpad word: the ring radius BMagic_BarrierDiscDraw stages. */
extern s32                        D_1F800000_WORD[];

void Effect_CountDownTickerAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_NextStepOnLastTick(void);

void BMagic_BarrierStart(void);
void BMagic_BarrierTint(void);
void Effect_BrightenPalette(void);
void BMagic_BarrierWaitRings(void);
void BMagic_BarrierFade(void);
void Effect_PlayOnIdleTick(void);

#endif
