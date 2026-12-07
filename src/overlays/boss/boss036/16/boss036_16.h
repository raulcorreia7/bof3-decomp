#ifndef OVERLAY_BOSS_BOSS036_16_H
#define OVERLAY_BOSS_BOSS036_16_H

/* The boss/boss036/16 overlay. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern Callback D_800C1804[];
/* D_800C2020 */
extern u8       g_BossLungeScripts[];
/* D_800C202C */
extern u16      g_BossLungeSoundIds[];

u8 Battle_IsEnemyBlocked(void);

void Boss_DoNothing(void);
/* func_800C18FC */
void Boss_StartLungeAttack(void);
/* func_800C1B6C */
void Boss_SpawnCastOverlay(void);

#endif
