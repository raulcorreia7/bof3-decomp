#ifndef OVERLAY_BMAGIC_MAGIC081_03_H
#define OVERLAY_BMAGIC_MAGIC081_03_H

/* The bmagic/magic081/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern BattleEffect* D_801EC2E0;

/* D_801EEC04 */
extern const StepHandlers4 g_BMagicRottenBreathStepHandlers;
extern const StepHandlers3 D_801EEC14;
/* D_801EEC20 */
extern const StepHandlers4 g_BMagicRottenBreathMoteStepHandlers;
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect        D_801EFA8C[];
#define BMAGIC_EFFECT_SLOTS D_801EFA8C
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT

/* Retail orders the target load after the palette store; the plain member form lets the compiler move it up, so the address goes through its own type. */
static inline PartyMember* Effect_GetTarget(BattleEffect* effect) {
    return *(PartyMember**)&effect->target.party;
}

void BMagic_RottenBreathMoteEnd(void);
void BMagic_RottenBreathMoteFly(void);
void BMagic_RottenBreathMoteStart(void);
void BMagic_RottenBreathMoteSwirl(void);

void BMagic_RottenBreathCloudSpawn(void);
void BMagic_RottenBreathCloudSpawnMotes(void);
void BMagic_RottenBreathCloudStart(void);
void BMagic_RottenBreathEnd(void);
void BMagic_RottenBreathStart(void);
void BMagic_RottenBreathWaitScript(void);
void Effect_TickOnZeroTick(void);

#endif
