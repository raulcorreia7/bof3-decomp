#ifndef OVERLAY_BMAGIC_MAGIC167_03_H
#define OVERLAY_BMAGIC_MAGIC167_03_H

/* The bmagic/magic167/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s32 D_1F800004;

/* The spark trail depth word: the depth its rim points sit at. */
extern s32 D_1F800008;

/* The spark trail angle word; the trail reads its radius and depth words before it. */
extern s32                        D_1F80000C;
/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

extern Callback g_BMagicLastResortBeamStepHandlers[];

void BMagic_LastResortStart(void);
void Effect_PreparePalette(void);
void Effect_BrightenPalette(void);
void Effect_Pause(void);
void BMagic_LastResortFadeDown(void);

#endif
