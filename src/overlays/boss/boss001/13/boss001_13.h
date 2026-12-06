#ifndef OVERLAY_BOSS_BOSS001_13_H
#define OVERLAY_BOSS_BOSS001_13_H

/* The boss/boss001/13 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8           D_800C217C[];
extern u8           D_800C2188[];
extern u8           D_800C2194[];
extern u8           D_800C21A0[];
extern u16          D_800C21AC[];
extern u16          D_800C21B4[];
extern Callback     D_800C2204[];
extern Callback     D_800C2210[];
extern Callback     D_800C221C[];
/* D_800C2264 */
extern Callback     g_BossStep3StepHandlers[];
/* Battle RAM cell cleared by the mode start; the block around it belongs to include/battle/records.h, which does not name this halfword yet. */
extern volatile u16 D_801463BE;
/* D_801EB630 */

/* The three battle hooks the image installs; the addresses are in config/symbols/emi+boss+boss001+13.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Boss_DoNothing(void);
void Boss_DoNothing_800C1B30(void);
void Boss_DoNothing_800C1B38(void);
void Boss_StepScriptAnimation(void);
void func_800C19C4(void);
void func_800C1A08(void);
void Boss_DoNothing_800C1E38(void);
void Boss_DoNothing_800C1E40(void);
void Boss_DoNothing_800C1E48(void);
void func_800C1CE4(void);
void func_800C1D24(void);
void func_800C1DE0(void);

void Battle_EnemyRunHPChange(void);

#endif
