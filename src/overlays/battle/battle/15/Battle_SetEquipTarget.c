#include "battle_15.h"

/* func_80099FCC */
MATCH void Battle_SetEquipTarget(void) {
    u16 packed;
    u32 flags;

    packed = g_Game.members[g_BattleMessageSlot[5] & BYTE_MASK].u.turn.command.id;
    flags  = Item_GetFlags(packed >> 8, packed & BYTE_MASK);
    if ((flags & ITEM_SHOW_NAME) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(3);
        g_Battle.ui_mode                  = 1;
    } else {
        if (Battle_ReturnTrue() != 0u) {
            g_BattleActorTurn->command.target = 0u;
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(0);
        }
        g_Battle.ui_mode = 2;
    }
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1;
}
