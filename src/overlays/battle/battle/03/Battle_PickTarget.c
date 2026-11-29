#include "battle_03.h"

/* func_801D3844 */
MATCH u8 Battle_PickTarget(void) {
    u16* state;
    u8   type;
    u8   targeting_flags;
    u16  selected_type;

    state = (u16*)&g_Battle.action_id;

    if (*state == ABILITY_RECALL) {
        type = g_BattleRecallAbilities[RANDOM_MASK(0x1Fu)];
    } else {
        type = 0u;
    }

    if ((*state == ABILITY_MAGIC_SHUFFLE) || (*state == ABILITY_TRUMP)) {
        type = g_BattleMagicShuffleAbilities[RANDOM_MASK(0x1Fu)];
    }

    targeting_flags                                   = g_Abilities[type].targeting_flags;
    selected_type                                     = type;
    g_Battle.action_id                                = selected_type;
    *(u16*)(((*(volatile u8**)&g_Battle.action) + 2)) = selected_type;

    if (targeting_flags & ABILITY_TARGET_FLAG_ALL) {
        if (targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) {
            if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                return 0xC0u;
            }
        }

        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                return 0x40u;
            }
            return 0x80u;
        }

        if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
            return 0x80u;
        }
        return 0x40u;
    }

    if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
        return g_Battle.active_battler;
    }

    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
            return Battle_PickRandomEnemySlot();
        }
    } else if (!(targeting_flags & ABILITY_TARGET_FLAG_OPPONENT)) {
        return Battle_PickRandomEnemySlot();
    }

    return func_800A94A8();
}
