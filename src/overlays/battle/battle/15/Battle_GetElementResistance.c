#include "battle_15.h"

/* Battler element rows: the resistance byte at +0x00 (Battle_CalcHeal) is
 * followed by the element-slot bytes the 0x1C0 element mask selects. */

/* func_800A2D70 */
MATCH s16 Battle_GetElementResistance(u8 battler_index, u16 element_mask) {
    s32 value = 0;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (element_mask & ELEM_PSIONIC) {
            value = D_800B494C[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = D_800B494C[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_PSIONIC + 1]];
        }
        if (element_mask & ELEM_DEATH) {
            value = D_800B494C[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_PSIONIC + 2]];
        }
    } else {
        if (element_mask & ELEM_PSIONIC) {
            value = D_800B494C[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = D_800B494C[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_PSIONIC + 1]];
        }
        if (element_mask & ELEM_DEATH) {
            value = D_800B494C[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_PSIONIC + 2]];
        }
    }

    if ((element_mask & (ELEM_PSIONIC | ELEM_STATUS | ELEM_DEATH)) == 0) {
        value = 0xFFFF; /* no element selected: -1 once truncated to s16. */
    }
    return value;
}
