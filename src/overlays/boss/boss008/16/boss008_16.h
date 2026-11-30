#ifndef OVERLAY_BOSS_BOSS008_16_H
#define OVERLAY_BOSS_BOSS008_16_H

/* The boss/boss008/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8       D_800C264C[];
extern u16      D_800C2658[];
/* D_800C2660 */
extern Callback g_BossModeRoutines[];
/* D_800C2690 */
extern Callback g_BossStepRoutines[];
extern Callback D_800C26A8[];
extern Callback D_800C26B0[];
/* D_800C26C0 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern Callback D_800C2708[];
extern Callback D_800C2738[];
extern Callback D_800C2744[];
extern Callback D_800C2774[];

/* The enemy-work mode dispatch each installer publishes at unk_E4. */
/* func_800C1D74 */
void Boss_EnemyScriptModeEnemy2(s32 mode);
/* func_800C1E60 */
void Boss_EnemyScriptModeEnemy3(s32 mode);
/* func_800C1F4C */
void Boss_EnemyScriptModeEnemy4(s32 mode);
/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss008+16.toml. */
void Boss_ChooseBattleEndingSet4(void);
void Boss_EndBattleSet4(void);
void func_800C236C(u8 phase);
/* D_801EB630 */

/* The end-of-battle setup of one enemy slot. */
#define BOSS008_END_BATTLE_BEGIN(slot)          \
    Battle_ShowActorEntry(slot);                \
    g_Self = (PartyMember*)func_800AC754(slot); \
    Area_SceneSelectRecord(0x83)

#define BOSS008_END_BATTLE_FINISH()                              \
    Script_Select(0);                                            \
    SELF(PartyMember)->unk_58 = g_BattleEnemyBattlers[0].unk_58; \
    SELF(PartyMember)->unk_5A = g_BattleEnemyBattlers[0].unk_5A

/* One enemy kind's colour, from kind 8 up. */
extern RGBU8    D_800C2640[];
extern Callback g_BossModeEnemy2Routines[];
extern Callback g_BossEnemyScriptEnemy2Routines[];
extern Callback g_BossEnemy3ModeRoutines[];
extern u16      g_BossEnemyScriptEnemy3ModeRoutines[];
extern Callback g_BossEnemy4ModeRoutines[];
extern Callback g_BossEnemyScriptEnemy4ModeRoutines[];
void            func_801D9DBC(s16 x, s16 y, u8 template_index, u16 packed_color, u8 semi_trans);

/* func_800C1C88 */
void Boss_EnemyScriptMode(s32 mode);

#endif
