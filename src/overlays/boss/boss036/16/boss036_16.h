#ifndef OVERLAY_BOSS_BOSS036_16_H
#define OVERLAY_BOSS_BOSS036_16_H

/* The boss/boss036/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern GuestCallback D_800C1804[];
/* D_800C2020 */
extern u8            g_BossLungeScripts[];
/* D_800C202C */
extern u16           g_BossLungeSoundIds[];
/* D_800C206C */
extern GuestCallback g_BossLungeRetreatStepHandlers[];
/* D_800C2080 */
extern GuestCallback g_BossSample5ModeHandlers[];
/* D_800C20B0 */
extern GuestCallback g_BossSample5ScriptHandlers[];
/* D_800C20BC */
extern GuestCallback g_BossCastOverlayModeHandlers[];

u8 Battle_IsEnemyBlocked(void);

void Boss_DoNothing(void);
/* func_800C18FC */
void Boss_StartLungeAttack(void);
/* func_800C1B6C */
void Boss_SpawnCastOverlay(void);

void Boss_InitCastOverlay(void);
void Boss_ResetEffect(void);
void Boss_StepCastOverlay(void);

#endif
