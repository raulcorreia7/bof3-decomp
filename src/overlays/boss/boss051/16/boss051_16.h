#ifndef OVERLAY_BOSS_BOSS051_16_H
#define OVERLAY_BOSS_BOSS051_16_H

/* The boss/boss051/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern Callback D_800C1804[];
/* D_800C1DB0 */
extern u8       g_BossEnemyScript[];
/* D_800C1DBC */
extern u16      g_BossEnemyActions[];

void Boss_EndStrikeEffect(void);
void Boss_InitStrikeEffect(void);
void Boss_StepStrikeEffect(void);
void Effect_StartPlaying(void);

#endif
