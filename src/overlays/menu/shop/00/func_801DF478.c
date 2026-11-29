#include "shop_00.h"

MATCH s32 func_801DF478(void) {
    u8  field_id;
    u8  standby_id;
    u8  slot;
    s32 record_offset;

    if (D_80148658 == D_8014865A) {
        if (D_80148658 == 0) {
            Menu_SwapBytes_801DF464(&g_PartyFieldOrder[D_80148659], &g_PartyFieldOrder[(s8)D_8014865D]);
        } else {
            Menu_SwapBytes_801DF464(&D_801E6244[D_80148659], &D_801E6244[(s8)D_8014865D]);
        }
        return 0xFF;
    }
    if (D_80148658 == 0) {
        field_id   = g_PartyFieldOrder[D_80148659];
        standby_id = D_801E6244[(s8)D_8014865D];
    } else {
        field_id   = g_PartyFieldOrder[(s8)D_8014865D];
        standby_id = D_801E6244[D_80148659];
    }
    record_offset = g_CharSlot[field_id] * PARTY_RECORD_STRIDE;
    if (((u8*)&g_Characters[0].party_flags)[record_offset] & 0x2) {
        return field_id;
    }
    record_offset = g_CharSlot[standby_id] * PARTY_RECORD_STRIDE;
    if (((u8*)&g_Characters[0].party_flags)[record_offset] & 0x2) {
        return standby_id;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
    for (slot = 0; slot < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK); slot++) {
        if (g_PartyFieldOrder[slot] == field_id) {
            g_PartyFieldOrder[slot] = standby_id;
        }
        if (g_PartyBattleOrder[slot] == field_id) {
            g_PartyBattleOrder[slot] = standby_id;
        }
    }
    for (slot = 0; slot < D_801E6250; slot++) {
        if (D_801E6244[slot] == standby_id) {
            D_801E6244[slot] = field_id;
        }
    }
    return 0xFF;
}
