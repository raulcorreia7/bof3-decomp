#include "engine/slus/slus.h"

/* func_80165280 */
MATCH bool Char_HPRestore(s32 character_index, s32 amount, s32 use_battle_copy) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((use_battle_copy & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->hp;
    if (current == rec->stats.max_hp) {
        return false;
    }
    rec->hp = (u16)(current + amount);
    limit   = rec->stats.max_hp;
    if (((u32)limit < (u32)((current + amount) & HALF_MASK)) || ((amount & HALF_MASK) == 0)) {
        rec->hp = (u16)limit;
    }
    if (rec->hp >= (u32)(rec->stats.max_hp >> 2)) {
        Char_ClearStatus(character_index & BYTE_MASK, STATUS_LOW_HP, use_battle_copy & BYTE_MASK);
    }
    return true;
}

/* Advances the record halfword toward its limit by delta, clamping at the limit. */
/* func_8016534C */
MATCH s32 Char_APRestore(s32 character_index, s32 amount, s32 use_battle_copy) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((use_battle_copy & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->ap;
    if (current == rec->stats.max_ap) {
        return 0;
    }
    rec->ap = (u16)(current + amount);
    limit   = rec->stats.max_ap;
    if (((u32)limit < (u32)((current + amount) & HALF_MASK)) || ((amount & HALF_MASK) == 0)) {
        rec->ap = limit;
    }
    return 1;
}

/* Advances the record byte toward its limit by delta, clamping upward at the limit, and restoring the limit when delta is empty. */
/* func_801653DC */
MATCH s32 Char_RestoreWillpower(s32 character_index, s32 amount, s32 mode) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((mode & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->willpower;
    if (current == rec->stats.willpower) {
        return 0;
    }
    rec->willpower = (u8)(current + amount);
    limit          = rec->stats.willpower;
    if (((u32)limit < (u32)((current + amount) & BYTE_MASK)) || ((amount & BYTE_MASK) == 0)) {
        rec->willpower = limit;
    }
    return 1;
}
