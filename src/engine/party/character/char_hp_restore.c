#include "engine/slus/slus.h"
#include "menu/save_data.h"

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
