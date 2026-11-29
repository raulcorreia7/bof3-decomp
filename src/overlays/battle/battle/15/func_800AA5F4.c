#include "battle_15.h"

MATCH bool func_800AA5F4(s32 slot) {
    slot &= BYTE_MASK;
    if (Battle_SlotIsBlocked(slot) & BYTE_MASK) {
        return 0;
    }
    if (!(g_Game.members[slot].u.turn.damage_flags.volatile_value & BATTLER_DAMAGE_COMMAND_ENTERED)) {
        return 0;
    }
    if (g_Game.members[slot].u.turn.command.target != LOBU(g_Battle.active_battler)) {
        return 0;
    }
    if (Battle_HasLearnedAbility(*(u8*)&g_Battle.action->unk_02) & BYTE_MASK) {
        return 0;
    }
    if (func_800AA8A4(slot) & BYTE_MASK) {
        return 0;
    }
    if (g_CharSlot[g_Game.members[slot].chr.character_id] != 6) {
        slot = D_800B50DC[g_Abilities[g_Battle.action->unk_02].type >> 4];
    } else {
        slot = D_800B50E4[g_Abilities[g_Battle.action->unk_02].type >> 4];
    }
    return ((RANDOM_MOD(slot)) & BYTE_MASK) == 0;
}
