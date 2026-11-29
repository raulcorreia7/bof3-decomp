#include "battle_15.h"

/* func_80097778 */
MATCH void Battle_SetCommandId(void) {
    u16 type;

    type = g_BattleActorTurn->command.id;
    if ((g_Abilities[type].targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(3);
        g_Battle.ui_mode                  = 1u;
    } else {
        if (Battle_ReturnTrue_80097EB8() != 0u) {
            g_BattleActorTurn->command.target = 0u;
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(0);
        }
        g_Battle.ui_mode = 2u;
    }
    g_InputRepeatButtons     = 0u;
    g_Battle.selection_latch = 1u;
}
