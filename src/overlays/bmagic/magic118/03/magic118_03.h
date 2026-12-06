#ifndef OVERLAY_BMAGIC_MAGIC118_03_H
#define OVERLAY_BMAGIC_MAGIC118_03_H

/* The bmagic/magic118/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern const StepHandlers5 g_BMagicBurnStepHandlers;
/* D_801EFCD4 */
extern Callback            g_BMagicUpdateBurnSpritesModeHandlers[];

void BMagic_BurnFlameStart(void);
void func_801EF0A4(void);

void BMagic_ApplyBurnDamage(void);
void BMagic_SpawnBurnFlames(void);
void Effect_CountDownTimerNextStep(void);
void Effect_NextStepOnWorkLastTick(void);

#endif
