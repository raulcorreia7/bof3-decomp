#ifndef OVERLAY_BOSS_BOSS033_16_H
#define OVERLAY_BOSS_BOSS033_16_H

/* The boss/boss033/16 overlay. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

extern u8                  D_800C2744[];
extern u16                 D_800C2750[];
/* D_800C2798 */
extern GuestCallback       g_BossRetreatStepHandlers[];
/* D_800C27AC */
extern GuestCallback       g_BossDiveEffectModeHandlers[];
/* D_800C27B4 */
extern GuestCallback       g_BossDiveStepHandlers[];
/* D_800C27D0 */
extern GuestCallback       g_BossAfterimageStepHandlers[];
extern u16                 g_BossEnemyActions[];
extern BossEnemyScriptByte g_BossEnemyScript[];

/* The battle target calls the battle image defines. */

s32 Battle_FindActorByEntry(s32 entry_id);

#endif
