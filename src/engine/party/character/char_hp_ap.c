/* The HP and AP add, loss and spend. */
#include "engine/slus/slus.h"
#include "menu/save_data.h"

/* Clears bit 0x2000 of status in the record indexed by work byte +0x13C and in the work area's +0x80 when its max_hp >> 2 is below current_hp. */
/* func_80167FDC */
MATCH void Char_HPAdd(s32 amount, u8 char_id) {
    Character* record;
    s32        slot;
    u16        hp;

    record = &g_SaveData.characters[g_CharSlot[char_id]];
    hp     = record->hp;
    if (hp < record->stats.max_hp) {
        record->hp = hp + amount;
        if (record->stats.max_hp < (u16)(hp + amount)) {
            record->hp = record->stats.max_hp;
        }
        slot = g_GameState->character_index;
        if ((g_SaveData.characters[slot].stats.max_hp >> 2) < g_SaveData.characters[slot].hp) {
            g_SaveData.characters[slot].status &= ~STATUS_LOW_HP;
            g_GameState->chr.status &= ~STATUS_LOW_HP;
        }
    }
}

/* Advances the count halfword at 0x16 of the g_Characters record by the caller's step, clamping back to the stored limit when it would overshoot. */
/* func_801680CC */
MATCH void Char_APAdd(s32 amount, s32 char_id) {
    Character* rec;
    u16        current;
    u16        limit;
    u16        next;

    rec     = &g_SaveData.characters[g_CharSlot[char_id & BYTE_MASK]];
    current = rec->ap;
    limit   = rec->stats.max_ap;
    if (current < limit) {
        next    = current + amount;
        rec->ap = next;
        if (rec->stats.max_ap < (next & HALF_MASK)) {
            rec->ap = rec->stats.max_ap;
        }
    }
}

/* Clamps `amount` to one below the selected character's HP, debits that amount and, when the limit in quarter units no longer covers the gauge, raises bit 0x2000 on the record's flags and the work area's +0x80. */
/* func_8016813C */
MATCH u16 Char_HPLose(s32 amount, s32 character_id) {
    PartyMember* block;
    u16          count;
    s32          slot;

    slot  = g_CharSlot[(u8)character_id];
    count = g_SaveData.characters[slot].hp;
    if ((u16)amount >= count) {
        amount = count - 1;
    }

    slot                           = g_CharSlot[character_id & BYTE_MASK];
    count                          = g_SaveData.characters[slot].hp;
    g_SaveData.characters[slot].hp = count - amount;

    block = g_GameState;
    slot  = block->character_index;
    if ((g_SaveData.characters[slot].stats.max_hp >> 2) >= g_SaveData.characters[slot].hp) {
        g_SaveData.characters[slot].status |= STATUS_LOW_HP;
        block->chr.status |= STATUS_LOW_HP;
    }
    return amount & HALF_MASK;
}

/* Both the slot map and the gauge are read twice, so the second lookup carries its own mask spelling. */
/* func_80168248 */
MATCH s32 Char_APSpend(s32 requested, s32 character_id) {
    u16 gauge;
    s32 amount;
    s32 slot;

    slot   = g_CharSlot[(u8)character_id];
    gauge  = g_SaveData.characters[slot].ap;
    amount = requested;
    if ((u16)amount >= gauge) {
        amount = gauge - 1;
    }
    slot = g_CharSlot[character_id & BYTE_MASK];
    g_SaveData.characters[slot].ap -= amount;
    return (u16)amount;
}
