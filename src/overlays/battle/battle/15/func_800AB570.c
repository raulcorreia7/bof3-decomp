#include "battle_15.h"

MATCH void func_800AB570(s32 battler_index) {
    u8 index;
    u8 value;
    u8 result;

    index = battler_index & BYTE_MASK;
    value = g_Game.members[index].charge_counter;
    if ((s8)g_Game.members[index].charge_counter >= 6) {
        value = 5;
    }
    if ((RANDOM_MOD(20)) < (s8)value && g_Battle.living_party_count != 1) {
        result = Battle_PickRandomPartySlot(index);
    } else {
        result = Battle_TargetNext(RANDOM_MASK(7) + 3);
    }
    g_Battle.target_selector                  = result;
    g_Game.members[index].u.turn.command.type = BATTLE_COMMAND_ATTACK;
    g_Battle.action_type                      = BATTLE_ACTION_ATTACK;
}
