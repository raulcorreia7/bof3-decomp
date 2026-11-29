#include "battle_03.h"

/* picks the auto-target result byte for one enemy slot: dispatches on the global battle mode byte (1 =
 * enemy-state helper, 4 = decide from enemy targeting flags, otherwise read the preset table entry directly).
 */
MATCH u8 Battle_PickEnemyTarget(u8 enemy_index) {
    u16 flags;
    u8  targeting_flags;
    u8  index;
    u8  picked;

    index = enemy_index;
    switch (g_Battle.action_type) {
        case 1:
            if (g_BattleEnemyBattlers[index].event_flags & 1) {
                picked = func_801E30B8(index);
                if (picked == GAME_NONE) {
                    return Battle_PickFormationTarget();
                }
                return picked;
            }
            if (g_BattleEnemyBattlers[index].event_flags & 0x10) {
                return Battle_PickWeakestPartySlot(index);
            }
            return Battle_PickFormationTarget();
        case 4:
            targeting_flags = g_Abilities[g_BattleEnemyBattlers[index].turn.command.id].targeting_flags;
            flags           = g_BattleEnemyBattlers[index].event_flags;
            if (flags & 1) {
                if (targeting_flags & ABILITY_TARGET_FLAG_ALL) {
                    if (targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) {
                        if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                            return 0xC0;
                        }
                    }
                    if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                        return 0x40;
                    }
                    return 0x80;
                }
                if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                    return index + 3;
                }
                if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                    return func_801E2D4C(index);
                }
                if (flags & 0x10) {
                    return Battle_PickWeakestPartySlot(index);
                }
                return Battle_PickFormationTarget();
            }
            if (targeting_flags & ABILITY_TARGET_FLAG_ALL) {
                if (targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) {
                    if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                        return 0xC0;
                    }
                }
                if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                    return 0x80;
                }
                return 0x40;
            }
            if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                return index + 3;
            }
            if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                if (flags & 0x10) {
                    return Battle_PickWeakestPartySlot(index);
                }
                return Battle_PickFormationTarget();
            }
            return Battle_PickLowestHPTarget();
        default:
            return g_BattleEnemyBattlers[enemy_index].slot;
    }
}
