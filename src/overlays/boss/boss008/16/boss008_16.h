#ifndef OVERLAY_BOSS_BOSS008_16_H
#define OVERLAY_BOSS_BOSS008_16_H

/* The boss/boss008/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8       D_800C264C[];
extern u16      D_800C2658[];
extern Callback D_800C26A8[];
extern Callback D_800C26B0[];
/* D_800C2744 */
extern Callback g_BossEnemy4ModeHandlers[];
/* D_800C2774 */
extern Callback g_BossEnemyScriptEnemy4ModeHandlers[];

/* The enemy-work mode dispatch each installer publishes at script_handler. */
/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss008+16.toml. */
/* D_801EB630 */

/* The end-of-battle setup of one enemy slot. */
#define BOSS008_END_BATTLE_BEGIN(slot)          \
    Battle_ShowActorEntry(slot);                \
    g_Self = (PartyMember*)func_800AC754(slot); \
    Area_SceneSelectRecord(0x83)

#define BOSS008_END_BATTLE_END()                                 \
    Script_Select(0);                                            \
    SELF(PartyMember)->unk_58 = g_BattleEnemyBattlers[0].unk_58; \
    SELF(PartyMember)->unk_5A = g_BattleEnemyBattlers[0].unk_5A

/* One enemy type's colour, from type 8 up. */
extern RGBU8    D_800C2640[];
extern Callback g_BossEnemyScriptEnemy2Handlers[];
void            func_801D9DBC(s16 x, s16 y, u8 template_index, u16 packed_color, u8 semi_trans);

void Boss_DoNothing(void);
void Boss_DoNothing_800C1CC8(void);
void Boss_DoNothing_800C1CD0(void);
void Boss_StepScriptAnimation(void);
void func_800C1928(void);
void func_800C196C(void);
void func_800C19C0(void);
void func_800C1AB4(void);
void func_800C1B48(void);
void Boss_DoNothing_800C1DAC(void);
void Boss_DoNothing_800C1DB4(void);
void Boss_DoNothing_800C1DBC(void);
void Boss_DoNothing_800C1E98(void);
void Boss_DoNothing_800C1EA0(void);
void Boss_DoNothing_800C1EA8(void);
void Boss_DoNothing_800C1F84(void);
void Boss_DoNothing_800C1F8C(void);
void Boss_DoNothing_800C1F94(void);

void Battle_EnemyRunHPChange(void);

#endif
