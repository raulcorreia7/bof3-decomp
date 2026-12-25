#include "engine/slus/slus.h"

/* Adds character_id to the party order arrays g_PartyFieldOrder and g_PartyBattleOrder: below PARTY_SLOT_COUNT it appends and returns 1, otherwise it replaces the first field-order member with record flag bit 1 clear that is also in the battle order (1), or returns 0. */
/* func_801667A4 */
MATCH s32 Party_MemberAdd(u8 character_id) {
    s32 char_rec;
    s32 field_rec;
    s32 field_slot;
    s32 replace_slot;
    u8  field_id;
    u8  i;
    u8  j;

    char_rec                                    = ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT, character_id & BYTE_MASK, 0u);
    g_SaveData.characters[char_rec].party_flags = g_SaveData.characters[char_rec].party_flags | 0x3;
    i                                           = 0;
    if (g_PartySize < PARTY_SLOT_COUNT) {
        g_SaveData.party.order[PARTY_ORDER_FIELD][g_PartySize]        = character_id;
        g_SaveData.party.order[PARTY_ORDER_BATTLE][g_Game.party_size] = character_id;
        g_PartySize++;
        return 1;
    }
    do {
        field_slot = i & BYTE_MASK;
        field_id   = g_SaveData.party.order[PARTY_ORDER_FIELD][field_slot];
        field_rec  = ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT, field_id, 0u);
        if (!(g_SaveData.characters[field_rec].party_flags & 0x2)) {
            j            = 0;
            /* Copy kept live across the battle-order search. */
            replace_slot = field_slot;
            do {
                if (field_id == g_SaveData.party.order[PARTY_ORDER_BATTLE][j]) {
                    g_SaveData.party.order[PARTY_ORDER_FIELD][replace_slot] = character_id;
                    g_SaveData.party.order[PARTY_ORDER_BATTLE][j]           = character_id;
                    return 1;
                }
                j++;
            } while (j < PARTY_SLOT_COUNT);
        }
        i++;
    } while (i < PARTY_SLOT_COUNT);
    return 0;
}
