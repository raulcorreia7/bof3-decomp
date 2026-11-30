#ifndef OVERLAY_BOSS_BOSS004_13_H
#define OVERLAY_BOSS_BOSS004_13_H

/* The boss/boss004/13 overlay: one unit per object of the retail link (docs/units.md). */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern u8       D_800C2720[];
extern u8       D_800C272C;
extern u16      D_800C2738[];
/* D_800C2740 */
extern Callback g_BossModeRoutines[];
extern Callback D_800C2770[];
/* D_800C2788 */
extern Callback g_BossStepRoutines[];
/* D_800C2794 */
extern Callback g_BossEnemyScriptModeRoutines[];
extern u16      g_BossEnemyActions[];
extern u8       g_BossEnemyScript[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss004+13.toml. */

/* The enemy-work mode dispatch each installer publishes at unk_E4. */
/* func_800C1BBC */
void Boss_EnemyScriptMode(s32 mode);

/* Every change must verify every member. */
#define BOSS_RUN_BATTLE_EVENT_BODY(mode)                                                               \
    switch ((mode) & BYTE_MASK) {                                                                      \
        case BOSS_EVENT_ACTION_START:                                                                  \
            if (g_Battle.active_battler != 0) {                                                        \
                break;                                                                                 \
            }                                                                                          \
            if (g_Battle.action_type != BATTLE_ACTION_ABILITY) {                                       \
                break;                                                                                 \
            }                                                                                          \
            if (g_Battle.action->unk_02 != ABILITY_WHELP_BREATH) {                                     \
                break;                                                                                 \
            }                                                                                          \
            g_BattleEnemyBattlers[0].hp           = 1;                                                 \
            g_BattleEnemyBattlers[0].stats.max_hp = 1;                                                 \
            g_BattleEnemyBattlers[1].hp           = 1;                                                 \
            g_BattleEnemyBattlers[1].stats.max_hp = 1;                                                 \
            g_Game.members[0].u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM;                \
            break;                                                                                     \
        case BOSS_EVENT_RESTART_BEGIN:                                                                 \
            if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) && (g_Battle.target_selector == 0)) { \
                g_BattleBossFlags |= 1;                                                                \
            }                                                                                          \
            break;                                                                                     \
        case BOSS_EVENT_TURN_END:                                                                      \
        case BOSS_EVENT_EFFECTS_LOADED:                                                                \
            break;                                                                                     \
        case BOSS_EVENT_RESTART_END:                                                                   \
            if (g_Battle.boss_flags & 1) {                                                             \
                g_Game.members[0].u.turn.command.type   = BATTLE_COMMAND_ABILITY;                      \
                g_Battle.action_type                    = BATTLE_ACTION_ABILITY;                       \
                g_Game.members[0].u.turn.command.target = BATTLE_TARGET_ENEMY_SIDE;                    \
                g_Battle.target_selector                = BATTLE_TARGET_ENEMY_SIDE;                    \
                g_Game.members[0].u.turn.command.id     = ABILITY_WHELP_BREATH;                        \
            }                                                                                          \
            break;                                                                                     \
        case BOSS_EVENT_BATTLE_RESET:                                                                  \
            g_Game.members[0].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM;                 \
            break;                                                                                     \
        case BOSS_EVENT_TICK:                                                                          \
            if (g_Game.members[0].chr.hp == 0) {                                                       \
                g_Game.members[0].u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM;            \
            }                                                                                          \
            break;                                                                                     \
    }                                                                                                  \
    return 0

#endif
