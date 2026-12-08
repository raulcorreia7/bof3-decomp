#ifndef OVERLAY_BMAGIC_MAGIC046_03_H
#define OVERLAY_BMAGIC_MAGIC046_03_H

/* The bmagic/magic046/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC10 */
extern const BMagicBreathStepHandlers g_BMagicEffectStepHandlers;

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicFirebreathEffects[];
#define BMAGIC_EFFECT_SLOTS g_BMagicFirebreathEffects
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT

void BMagic_FirebreathPlace(void);
void BMagic_FirebreathSpawnMotes(void);
void Effect_TickOnZeroTick(void);
void BMagic_FirebreathEnemyStart(void);
void Effect_AddActor(void);
void Effect_End(void);

#endif
