#include "battle_15.h"

/* allocates a queued battle-action slot, binds it to a battler,
 * records the signed target index, and selects the action mode from the
 * battler's status flags.
 */

/* func_800AAEBC */
MATCH void Battle_QueueActionEffect(s16 target_index, u8 battler_index) {
    u8 action_slot;
    u8 target_flags;

    action_slot                         = Battle_AllocEffect(0, 1);
    g_BattleEffects[action_slot].unk_0B = 1u;

    if (BATTLER_IS_PLAYER(battler_index)) {
        g_BattleEffects[action_slot].target.party = &g_Game.members[battler_index];
        target_flags                              = g_Game.members[battler_index].u.turn.target_flags;
    } else {
        g_BattleEffects[action_slot].target.enemy = (EnemyBattler*)g_BattleEnemies + battler_index;
        target_flags                              = ENEMY_COMBATANT(battler_index).turn.target_flags;
    }

    if (target_index < 0) {
        g_BattleEffects[action_slot].target_index.target_index = ABS(target_index);
        g_BattleEffects[action_slot].unk_27                    = 1u;
    } else {
        g_BattleEffects[action_slot].target_index.target_index = target_index;
        g_BattleEffects[action_slot].unk_27                    = 2u;
    }

    if (!(target_flags & BATTLE_HIT_AP)) {
        g_BattleEffects[action_slot].unk_07 = 4u;
        return;
    }
    if (target_flags & BATTLE_HIT_AP_LANDED) {
        g_BattleEffects[action_slot].unk_07 = 0u;
    } else if (target_flags & BATTLE_HIT_AP_MAX) {
        g_BattleEffects[action_slot].unk_27 = 1u;
        g_BattleEffects[action_slot].unk_07 = 2u;
        return;
    } else {
        g_BattleEffects[action_slot].unk_07 = 0u;
    }
}
