#include "battle_15.h"

/* func_800A4238 */
MATCH u8 Battle_TryAddStatus(s32 status_mask) {
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        Battle_AddStatus(g_Battle.target, status_mask);
        return false;
    }
    return true;
}
