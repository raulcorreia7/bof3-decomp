#include "battle_03.h"

/* func_801DD59C */
MATCH s32 Battle_GivePartyExp(s32 exp_gain) {
    u32 i;
    u32 index;

    i = 0;
    if (g_Battle.party_count != 0u) {
        do {
            index = i & BYTE_MASK;
            if (func_801DD704(index) != 0u) {
                if ((g_Characters[Battle_GetCharacterSlot(g_Game.members[index].chr.character_id)].exp + exp_gain) <= 0x98967Eu) {
                    g_Characters[Battle_GetCharacterSlot(g_Game.members[index].chr.character_id)].exp += exp_gain;
                } else {
                    g_Characters[Battle_GetCharacterSlot(g_Game.members[index].chr.character_id)].exp = 9999999;
                }
            }
            i += 1u;
        } while ((i & BYTE_MASK) < g_Battle.party_count);
    }
    return exp_gain;
}
