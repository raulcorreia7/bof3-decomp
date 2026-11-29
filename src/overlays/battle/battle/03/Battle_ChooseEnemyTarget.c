#include "battle_03.h"

/* func_801E2948 */
MATCH void Battle_ChooseEnemyTarget(s8 enemy_index) {
    if (!((RANDOM_MASK(7) < 3) || (g_Battle.living_enemy_count == 1u))) {
        g_Battle.target_selector = Battle_PickRandomTarget((enemy_index + 3));
    } else {
        g_Battle.target_selector = Battle_PickFormationTarget();
    }
}
