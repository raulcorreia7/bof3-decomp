#ifndef OVERLAY_BMAGIC_MAGIC110_03_H
#define OVERLAY_BMAGIC_MAGIC110_03_H

/* The bmagic/magic110/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The scratch shade the screen fade draws with. */
extern s16                        D_1F800004;
/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

/* Six points. */
extern Offset2 g_BMagicRagnarokSparkOffsets[6];

void func_801F0138(void);

void Effect_CountDownTimerStep(void);
void Effect_StepWhileTickUnderThree(void);
void Effect_TickOnTimerZero(void);

extern Callback g_BMagicRagnarokRingStepHandlers[];

void BMagic_RagnarokStart(void);
void BMagic_RagnarokWaitChildren(void);
void BMagic_RagnarokFadeIn(void);
void BMagic_RagnarokBurst(void);
void BMagic_RagnarokFadeOut(void);
void Effect_StartPlaying(void);

#endif
