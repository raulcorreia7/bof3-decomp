#ifndef OVERLAY_BMAGIC_MAGIC118_03_H
#define OVERLAY_BMAGIC_MAGIC118_03_H

/* The bmagic/magic118/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers5 g_BMagicBurnStepHandlers;
extern Callback      g_BMagicUpdateBurnSpritesHandlers[];

void BMagic_BurnFlameStart(void);
void func_801EF0A4(void);

void BMagic_ApplyBurnDamage(void);
void BMagic_SpawnBurnFlames(void);
void Effect_CountDownTimerNextStep(void);
void Effect_NextStepOnWorkLastTick(void);

#endif
