#ifndef OVERLAY_BOSS_BOSS018_16_H
#define OVERLAY_BOSS_BOSS018_16_H

/* The boss/boss018/16 overlay. */

#include "overlays/boss/boss.h"

#define g_SceneFlags ((void*)g_SceneFlags)

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss018+16.toml. */

extern u8       D_800C2C38[];
extern u8       D_800C2C44[];
extern u8       D_800C2C50[];
extern u8       D_800C2C5C[];
extern u8       D_800C2C68[];
extern u8       D_800C2C74[];
extern u8       D_800C2C80[];
extern u16      D_800C2C8C[];
extern u16      D_800C2C94[];
extern u16      D_800C2C9C[];
extern u16      D_800C2CA4[];
extern Callback D_800C2CE8[];
extern Callback D_800C2D18[];
extern Callback D_800C2D24[];
extern Callback D_800C2D54[];
extern Callback D_800C2D60[];
extern Callback D_800C2D94[];
extern Callback D_800C2DB8[];

/* The stamped block's corner: one map cell per pattern. */
extern Cell2 D_800C2DC4[];
extern u32   D_800C2DC8[];
extern s32   D_801EB664;
extern s32   D_801EB668;
extern s16   D_801EB66E;
extern u16   D_801EB6C4;
extern u16   D_801EB6C6;
extern u16   D_801EB7DC;
extern u16   D_801EB8F4;
extern s32   D_801EBF5C;
extern u16   D_801FD6FC;
extern u16   D_801FD6FE;
/* Frame-state word owned by the main executable; the boss018 step reads bit 0. */
extern u16   D_801FD700;
extern u16   D_801FD702;

/* Kept as a statement macro: the inline form picks a different address form for the first result store. */
#define BOSS_RUN_BATTLE_EVENT_BODY(mode)                          \
    switch ((mode) & BYTE_MASK) {                                 \
        case BOSS_EVENT_RESTART_BEGIN:                            \
            if (g_BattleEnemyBattlers[0].status & STATUS_KO) {    \
                g_Battle.outcome.result |= BATTLE_RESULT_VICTORY; \
            }                                                     \
            if (g_BattleEnemyBattlers[1].status & STATUS_KO) {    \
                g_Battle.boss_flags |= 2;                         \
                g_Battle.outcome.result |= BATTLE_RESULT_VICTORY; \
            }                                                     \
            if (g_BattleEnemyBattlers[2].status & STATUS_KO) {    \
                g_Battle.boss_flags |= 1;                         \
                g_Battle.outcome.result |= BATTLE_RESULT_DEFEAT;  \
            }                                                     \
            if (g_Battle.outcome.result != 0) {                   \
                func_800C2AA4();                                  \
            }                                                     \
            break;                                                \
        case BOSS_EVENT_ACTION_START:                             \
            break;                                                \
        case BOSS_EVENT_TURN_END:                                 \
            break;                                                \
        case BOSS_EVENT_TICK:                                     \
            break;                                                \
        case BOSS_EVENT_EFFECTS_LOADED:                           \
            break;                                                \
        case BOSS_EVENT_RESTART_END:                              \
            func_800C2AA4();                                      \
            break;                                                \
    }                                                             \
    return 0

void Boss_DoNothing(void);
void Boss_DoNothing_800C19E0(void);
void func_800C19B4(void);
void Boss_DoNothing_800C1B74(void);
void Boss_DoNothing_800C1B7C(void);
void func_800C1B50(void);
void Boss_DoNothing_800C1CC8(void);
void Boss_DoNothing_800C1CD0(void);
void func_800C1CA4(void);
void Boss_ClearAction(void);
void Boss_DoNothing_800C2064(void);
void Boss_DoNothing_800C206C(void);
void Boss_DoNothing_800C210C(void);
void func_800C203C(void);
void func_800C20BC(void);

void Battle_EnemyRunHPChange(void);

#endif
