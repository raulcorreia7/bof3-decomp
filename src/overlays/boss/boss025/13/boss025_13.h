#ifndef OVERLAY_BOSS_BOSS025_13_H
#define OVERLAY_BOSS_BOSS025_13_H

/* The boss/boss025/13 overlay. */

#include "overlays/boss/boss.h"
#include "menu/panel.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8          g_BossBeydTurnCounterFormat[];
extern u8          g_BossBeydEnemyScript[];
extern u8          D_800C3180[];
extern u16         g_BossBeydEnemyActions[];
extern u16         D_800C3194[];
extern Callback    g_BossBeydEnemyScriptModeHandlers[];
/* D_800C3274 */
extern Callback    g_BossEnemy3StepHandlers[];
extern Callback    g_BossBeydStepHandlers[];
/* D_800C32A0 */
extern Callback    g_BossEnemy4ModeHandlers[];
extern u8          D_800C32A8[];
extern u8          D_800C32B4;
extern u8          D_800C32B8;
extern u16         D_80145F18;
/* The word at g_Battle.scroll_dir: its bytes are the scroll direction, g_Battle.boss_flags, D_801462EE and g_Battle.selection_latch. Boss_BeydPickEnemyScript tests the boss flag bits 3 and 5 together through it. */
extern u16         D_801462E8;
extern u32         D_801462EC;
extern volatile u8 D_80146322;
extern u32         D_801463D0;

extern u16          D_801EB6C4;
extern u8           D_801EB724;
extern u8           D_801EB725;
extern u32          D_801EB730;
extern EnemyBattler D_801EB748[];
extern u8           D_801FE4E4;
extern u8           D_801FE4EC[];

void Boss_BeydForceAttack(void);
void Boss_BeydShowActorEntry(void);
void Boss_DoNothing(void);
void Boss_BeydSelectTarget(void);
void Boss_DoNothing_800C1D78(void);
void Boss_DoNothing_800C1D80(void);
void Boss_BeydApplyHit(void);
void Boss_BeydWaitThenPlaySound(void);
void Boss_BeydDrawTurnCounter(void);
void Boss_BeydSelectTargetOrSkip(void);
void Boss_BeydWaitPanel(void);
void Boss_DoNothing_800C217C(void);
void func_800C2160(void);

void Battle_EnemyRunHPChange(void);

#endif
