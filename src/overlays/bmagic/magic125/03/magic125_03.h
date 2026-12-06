#ifndef OVERLAY_BMAGIC_MAGIC125_03_H
#define OVERLAY_BMAGIC_MAGIC125_03_H

/* The bmagic/magic125/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Callback     D_801F05EC[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F0604[];
#define BMAGIC_EFFECT_SLOTS D_801F0604
#define BMAGIC_EFFECT_COUNT 64

void BMagic_DivineBreathBeamPlace(void);
void BMagic_DivineBreathBeamUpdate(void);
void BMagic_DivineBreathBeamWallRun(void);
void BMagic_DivineBreathBurstShrink(void);
void BMagic_DivineBreathBurstWait(void);
void BMagic_DivineBreathMoteLaunch(void);
void BMagic_DivineBreathMoteOrbit(void);
void BMagic_DivineBreathMoteUpdate(void);
void Effect_Rise(void);
void Effect_RiseUntilTimerZero(void);
void func_801EFAB0(void);

#endif
